#include "StdAfx.h"
#include "PNcFile.h"

pa::CPNCFile::CPNCFile(void)
{
	pShMem_			= NULL;
	pFile_			= NULL;
	nNumTotalLines_ = 0;
	nWorkLine_		= 0;
}

pa::CPNCFile::~CPNCFile(void)
{
	Close();
}

BOOL pa::CPNCFile::Open( CString& strNcFilePath, CString& strErrMsg )
{
	DWORD dwTime = GetTickCount();

	DWORD	dwFileSize = 0;

	nNumTotalLines_ = 0;

	//////////////////////////////////////////////////////////////////////////
	// 일단 닫는다 
	Close();
	//////////////////////////////////////////////////////////////////////////

	// 파일 크기를 알아내고,
	if( hcutil::GetFileSize( strNcFilePath, &dwFileSize, strErrMsg ) == FALSE ) {
		return FALSE;
	}

	// 파일을 공유 메모리에 연결 한다 
	pShMem_ = new hcipc::CSharedMem();
	if( pShMem_ == NULL ) {
		return FALSE;
	}
	pFile_ = (char*)pShMem_->CreateEx( (TCHAR*)(LPCTSTR)strNcFilePath, _T("NC_FILE_OBJ"), (int)(dwFileSize+1), FALSE, 0 );
	if( pFile_ == NULL ) {
		return FALSE;
	}

	// 한 라인씩 카운트 하면서, 포인터를 연결한다 
	char* pTemp = pFile_;

	pLines_[nNumTotalLines_++] = pFile_;
	while( TRUE ) 
	{
		pLines_[nNumTotalLines_] = strstr( pTemp, ETX_STR );
		if( pLines_[nNumTotalLines_] != NULL ) {
			pLines_[nNumTotalLines_] += ETX_STR_LEN;	// "\n" 다음 문자를 가르키도록 포인터 이동 
			pTemp = pLines_[nNumTotalLines_];
			nNumTotalLines_++;
			if( nNumTotalLines_ >= MAX_NCFILE_LINES ) {
				// 에러 메시지
				strErrMsg.Format( _T("NC-File is too large") );
				// 리소스 정리
				Close();
				return FALSE;
			}
		} else {
			break;
			nNumTotalLines_--;
		}
	}

	nWorkLine_ = 0;

// 	dwTime = GetTickCount() - dwTime;
// 	CString strDebug;
// 	strDebug.Format( _T("Open() : %d\n"), dwTime );
// 	TRACE( strDebug );

	return TRUE;
}

BOOL pa::CPNCFile::Open2( CString& strNcFilePath, CString& strErrMsg )
{
	DWORD dwTime = GetTickCount();

	DWORD	dwFileSize = 0;
	DWORD	dwOpening = 0;
	char	szTemp[256];
	char*	szCharForCommand[] = { ";" };
	BOOL	bFindFirstToolChangeCode = FALSE;
	//	int		nM14X_LineNo = 0;	
	int		nM14X_FirstLineNo = 0;
	int		nM14X_SecondLineNo= 0;
	BOOL	bModelOK;

	nM28Type_ = -1;
	bModelOK = !(pa::PConfig->pConfig_->bCheckMachineID);

	CTransformVPst hTransform;
	hTransform.RESET();

	pa::PPAStatus->GetThreadState()->nNcFileLoadingRate = 0;
	nNumTotalLines_ = 0;

	Close();

	// 파일의 크기를 알아 낸다 
	if( hcutil::GetFileSize( strNcFilePath, &dwFileSize, strErrMsg ) == FALSE ) {
		strErrMsg.Format( _T("get file size error. [open2()]") );
// #ifdef _DEBUG
// 		CString strDbg;
// 		strDbg.Format( _T("%s\n"), strErrMsg );
// 		TRACE( strDbg );
// #endif
		return FALSE;
	}

	// 파일을 담을 공유 메모리를 선언 한다 
	pShMem_ = new hcipc::CSharedMem();
	if( pShMem_ == NULL ) {
		strErrMsg.Format( _T("memory allocate error") );
		return FALSE;
	}

	pFile_ = (char*)pShMem_->CreateEx( NULL, _T("NC_FILE_OBJ"), (int)(dwFileSize + 512), TRUE, 0 );	// 512 byte 만큼만 여유를 둔다 
	if( pFile_ == NULL ) {
		strErrMsg.Format( _T("create shared memory error") );
		return FALSE;
	}

	// 파일에서 한 라인씩 읽어 들이변서, 변환 후 Shared Mem에 저장한다 
	FILE*	pf = _tfopen( (TCHAR*)(LPCTSTR)strNcFilePath, _T("rt") );

	if( pf == NULL ) {
		Close();
		strErrMsg.Format( _T("file open error") );
		return FALSE;
	}

	pLines_[nNumTotalLines_] = pFile_;
	nNumTotalLines_++;

	pa::CGCodeHelper::ResetBetweenG01andG00();

	while( !feof( pf ) )
	{
		memset( (void *)szTemp, 0, sizeof(char)*256 );

		//////////////////////////////////////////////////////////////////////////
		// 파일에서 라인을 읽어 들인다 
		fgets( szTemp, 255, pf );

		int ln = strlen( szTemp );
		dwOpening += ln;

		// Check MACHINE ID in the NC file - has to match ModelName from ModelInfo.ini
		if( !bModelOK && nNumTotalLines_ <= 30 && strstr(szTemp, "MACHINE ID") != NULL )
		{
			CString	strCurrLine;
			CString strModelName;
			CString	strModelCode;
			CString strNCModelName;

			strCurrLine = (LPSTR) szTemp;

			int pStart = strCurrLine.Find( '=' );

			if( strCurrLine[pStart + 1] != ')' )	// if not empty MACHINE ID
			{
				strModelName.Format( _T("%s"), pa::MODEL_INFO.GetModelName());
				int nDash = strModelName.Find( '-' );

				if( nDash >= 0 )
				{
					strModelCode = strModelName.Mid(nDash+1, 2);	// comparing just 2 letters (5Z, 4W, 5A, ...)
				}
				else
				{
					strModelCode = strModelName;
				}

				if( strCurrLine.Find( strModelCode ) >= 0 )
				{
					bModelOK = TRUE;
				}
				else	// did not find the proper name = wrong model name in the NC file
				{
					// message + return
					Close();
					fclose( pf );
					strErrMsg.Format( _T("The MACHINE ID in the selected NC-file '%s' does not match MACHINE ID of this machine '%s'."), strCurrLine, strModelCode );
// #ifdef _DEBUG
// 					CString strDbg;
// 					strDbg.Format( _T("%s\n"), strErrMsg );
// 					TRACE( strDbg );
// #endif
					return FALSE;
				}
			}
		}

		// Check M28 Code (MACHINE ID=5AW:ZW/MW/ZD) 
		if (nM28Type_ == -1 && (nNumTotalLines_ <= 30) && (strstr(szTemp, "MACHINE ID") != NULL))
		{
			CString strTemp;
			strTemp = (LPSTR)szTemp;
			int colnum = strTemp.Find(':');
			strTemp = strTemp.Mid(colnum+1, 2);

			if (strTemp.CompareNoCase(_T("ZW")) == 0) {
				// 지르코니아 WET
				nM28Type_ =	pa::SModelInfo2::M28_TYPE_Z_WET; 
			}
			else if (strTemp.CompareNoCase(_T("MW")) == 0) {
				// 메탈 WET
				nM28Type_ =	pa::SModelInfo2::M28_TYPE_WET; 
			}
			else if (strTemp.CompareNoCase(_T("ZD")) == 0) {
				// DRY 
				nM28Type_ =	pa::SModelInfo2::M28_TYPE_DRY; 
			}
		}

		if( bFindFirstToolChangeCode == FALSE || nM14X_SecondLineNo == 0 ) {
			if( strstr(szTemp, "M14") != NULL ) {
				if( bFindFirstToolChangeCode == FALSE ) {
					bFindFirstToolChangeCode = TRUE;
					nM14X_FirstLineNo = nNumTotalLines_;
				}
				else {
					//	nM14X_LineNo = nNumTotalLines_;
					nM14X_SecondLineNo = nNumTotalLines_;
// #ifdef _DEBUG
// 					CString strDbg;
// 					strDbg.Format( _T("\nM14x line is %d\n\n"), nM14X_SecondLineNo );
// 					TRACE( strDbg );
// #endif
				}
			}
		}

		pa::PPAStatus->GetThreadState()->nNcFileLoadingRate = (int)( ( (double)dwOpening / (double)dwFileSize ) * 100.0 + 0.5 );

		//////////////////////////////////////////////////////////////////////////
		// 0. preprocessing 
		pa::CGCodeHelper::RemoveCommantFromGCode2( szTemp, szCharForCommand, 1 );	// 주석문 제거. %는 남겨 놓는다 

		pa::CGCodeHelper::CheckReplaceCommand( szTemp );		// 

		//////////////////////////////////////////////////////////////////////////
		// 1. NC-FILE checking 
		if( pa::PConfig->pConfig_->bCheckInvalidNcCode == TRUE ) 
		{
			CString strTemp; 
			if( pa::CGCodeHelper::CheckNcFile( szTemp, strTemp ) == FALSE ) 
			{
				strErrMsg.Format( _T("nc code error (line number is %d)\r\n"), nNumTotalLines_ );
				strErrMsg += strTemp;
				Close();
				fclose( pf );
				return FALSE;
			}
		}

		ln = strlen( szTemp );

		memcpy( (void *)pLines_[nNumTotalLines_-1], (const void *)szTemp, ln );

		pLines_[nNumTotalLines_] = pLines_[nNumTotalLines_-1] + ln;

		nNumTotalLines_++;

		if( nNumTotalLines_ >= MAX_NCFILE_LINES  ) {
			strErrMsg.Format( _T("nc-file is too large") );
			Close();
			fclose( pf );
			return FALSE;
		}
	}


	if( !bModelOK )
	{
		Close();
		fclose( pf );
		strErrMsg.Format( _T("The MACHINE ID could not be verified because the (MACHINE ID=<ID>) line was not found in the NC file!") );
// #ifdef _DEBUG
// 		CString strDbg;
// 		strDbg.Format( _T("%s\n"), strErrMsg );
// 		TRACE( strDbg );
// #endif
		return FALSE;  
	}

	memcpy( (void*)pLines_[nNumTotalLines_-1], (const void*)szTemp, 0 );
	pLines_[nNumTotalLines_] = pLines_[nNumTotalLines_-1] + 0;
	nNumTotalLines_++;

	nNumTotalLines_--;

	//////////////////////////////////////////////////////////////////////////
	// 3. NC-FILE Tag 검사 
	// - 첫번째 라인과 마지막 라인에 %가 있는지 확인 
	BOOL bError = FALSE;
	if( pa::PConfig->pConfig_->bCheckNcFileTag == TRUE ) 
	{
		int find_line = 0;

		// 첫번째 라인에서 "%"를 찾는다 
		memset((void*)szTemp, 0, sizeof(char)*256);
		GetLine( 0, FALSE, szTemp );
		if( szTemp[0] != '%' ) 
		{
			// Error
			TRACE(_T("nc file tag error 1\n"));
			bError = TRUE;
			strErrMsg.Format( _T("not found start tag(%%) in nc file") );
		}

		if( !bError ) {
			// 마지막 라인부터 "%"를 찾는다 
			find_line = nNumTotalLines_ - 1;
			while( TRUE )
			{
				memset((void*)szTemp, 0, sizeof(char)*256);
				GetLine( find_line, FALSE, szTemp );
				if( strlen( szTemp ) == 0 ) {
					find_line--;
				} else {
					if( szTemp[0] == '%' ) {
						break;
					} else {
						// Error 
						TRACE(_T("nc file tag error 2\n"));
						bError = TRUE;
						strErrMsg.Format( _T("not found stop tag(%%) in nc file") );
						break;
					}
				}
			}
		}
	}
	if( bError )
	{
		Close();
		fclose( pf );
		return FALSE;
	}
	//////////////////////////////////////////////////////////////////////////

	nWorkLine_ = 0;

	fclose( pf ); 

// #ifdef _DEBUG
// 	dwTime = GetTickCount() - dwTime;
// 	CString strDebug;
// 	strDebug.Format( _T("Open2() : %d\n"), dwTime );
// 	TRACE( strDebug );
// #endif 

	//////////////////////////////////////////////////////////////////////////
	// tool change 라인번호를 저장 
	pa::PPAStatus->GetThreadState()->nNCFileInfo_FirstToolChageLine = nM14X_FirstLineNo;
	pa::PPAStatus->GetThreadState()->nNCFileInfo_SecondToolChageLine= nM14X_SecondLineNo;
	//////////////////////////////////////////////////////////////////////////


	//////////////////////////////////////////////////////////////////////////
	// 2024.04.22 테스트 코드 
// 	CTransformVPst	hTransformVPst;
// 	PContinueRunInfo->StartCheckingRunInfo(130000, &hTransformVPst);
// 	Sleep(500);
// 	while (PContinueRunInfo->IsComplete() == FALSE) {
// 		Sleep(1000);
// 		break;
// 	}
// 
// 	if (PContinueRunInfo->IsError() == TRUE) {
// 		TRACE(_T("ERROR !!!"));
// 	}

// 	for (int i = 0; i<3; i++ ) {
// 		TRACE(_T("DWELL Value [%d] : %d\n"), i,  PContinueRunInfo->nDwellValues_[i]);
// 	}
	//////////////////////////////////////////////////////////////////////////

	return TRUE;
}

void pa::CPNCFile::Close()
{
	nNumTotalLines_ = 0;
	nWorkLine_ = 0;
	if( pShMem_ ) {
		delete pShMem_;
		pShMem_ = NULL;
		pFile_	= NULL;
		memset((void*)pLines_, 0, sizeof(char*)*MAX_NCFILE_LINES);
	}
}

BOOL pa::CPNCFile::IsOpen()
{
	BOOL b = ( nNumTotalLines_ != 0 ) && ( pFile_ != NULL );

	return b;
}

// 이 함수에 버그 있음. 버그를 수정하고 사용해서야 함 
BOOL pa::CPNCFile::GetLine( int index, BOOL bSetWorkLine, char* pNCCode )
{
	if( index >= nNumTotalLines_ ) {
		return FALSE;
	}

//	char* p = strstr( pLines_[index], ETX_STR );
//	memcpy( (void*)pNCCode, (const void*)pLines_[index], sizeof(char)*(p - pLines_[nWorkLine_]) );

	memcpy( (void*)pNCCode, (const void*)pLines_[index], sizeof(char)*(pLines_[index+1] - pLines_[index]) );

	if( bSetWorkLine ) {
		nWorkLine_ = index;
	}

	return TRUE;
}

// 다음 라인을 리턴한 후 nWorkLine 값을 증가 하기 때문에, 
// 실제 버퍼링된 라인 번호는 nWorkLine - 1 이다 
BOOL pa::CPNCFile::GetNextLine( char* pNCCode )
{
	if( nWorkLine_+1 >= nNumTotalLines_ ) {
		return FALSE;
	}
 
// 	nWorkLine_++;

// 	char* p = strstr( pLines_[nWorkLine_+1], ETX_STR );
// 
// 	memcpy((void*)pNCCode, (const void*)pLines_[nWorkLine_+1], sizeof(char)*(p - pLines_[nWorkLine_+1]));

	memcpy( (void*)pNCCode, (const void*)pLines_[nWorkLine_], sizeof(char)*(pLines_[nWorkLine_+1] - pLines_[nWorkLine_]) );

	nWorkLine_++;

	return TRUE;
}


