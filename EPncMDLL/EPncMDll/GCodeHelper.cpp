#include "StdAfx.h"
#include "GCodeHelper.h"

//////////////////////////////////////////////////////////////////////////

int	 pa::CGCodeHelper::nNumReplaceCommand = 0;			// 교환 명령 개수 
char pa::CGCodeHelper::szSourceCommand[32][32];			// 원본 명령 
char pa::CGCodeHelper::szReplaceCommand[32][32];		// 교환 명령 

int	pa::CGCodeHelper::nNumCheckCommand = 0;
char pa::CGCodeHelper::szCheckCommands[32];				// 검사할 명령 코드 
double pa::CGCodeHelper::fCheckCommandData[2][32];		// 검사할 명령의 데이터 상/하한 

BOOL pa::CGCodeHelper::bIsBetweenG01andG00 = FALSE;		// 
double pa::CGCodeHelper::A_Position = 0.0;
double pa::CGCodeHelper::B_Position = 0.0;
BOOL pa::CGCodeHelper::bIsSubCoord = FALSE;

/** 
 *
 */
void pa::CGCodeHelper::ResetBetweenG01andG00()
{
	bIsBetweenG01andG00 = FALSE;
	A_Position = 45.0;
	B_Position = 45.0;
	bIsSubCoord = FALSE;
}


/** 
* Replace 명령을 파일에서 읽는다 
*/
BOOL pa::CGCodeHelper::LoadReplaceCommand( CString strConfigFilePath, CString& strErrMsg )
{
	CCEIniFile	hIniFile;
	CString		strKeyName, strDataName, strTemp1, strTemp2;

	nNumReplaceCommand = 0;
	memset((void*)szSourceCommand, 0, sizeof(char)*32*32);
	memset((void*)szReplaceCommand, 0, sizeof(char)*32*32);

	//////////////////////////////////////////////////////////////////////////
	// 파일이 없으면 리턴한다 
	if( hcutil::IsExistFile( strConfigFilePath ) == FALSE ) {
		return TRUE;
	}
	//////////////////////////////////////////////////////////////////////////

	hIniFile.Open( (LPCTSTR)strConfigFilePath );

	strKeyName.Format( _T("Common") );
	hIniFile.GetValue( strKeyName, _T("Num"), (int*)&nNumReplaceCommand );

	for( int i = 0; i<nNumReplaceCommand; i++ ) 
	{
		strKeyName.Format( _T("Data_%d"), i+1 );
		hIniFile.GetValue( strKeyName, _T("Source"), &strTemp1 );
		hIniFile.GetValue( strKeyName, _T("Replace"), &strTemp2 );

		hcutil::CSTRING_TO_ASCII( strTemp1, szSourceCommand[i], 31 );
		hcutil::CSTRING_TO_ASCII( strTemp2, szReplaceCommand[i], 31 );
	}

	hIniFile.Close();

	return TRUE;
}

/** 
* Check Command 명령을 파일에서 읽는다 
*/
BOOL pa::CGCodeHelper::LoadCheckCommand( CString strConfigFilePath, CString& strErrMsg )
{
	CCEIniFile	hIniFile;
	CString		strKeyName, strValueName;
	CString		strCommand;

	nNumCheckCommand = 0;

	//////////////////////////////////////////////////////////////////////////
	// 파일이 없으면 리턴 한다 
	if( hcutil::IsExistFile( strConfigFilePath ) == FALSE ) {
		return TRUE;
	}
	//////////////////////////////////////////////////////////////////////////

	hIniFile.Open( (LPCTSTR)strConfigFilePath );

	strKeyName.Format( _T("Common") );

	hIniFile.GetValue( strKeyName, _T("Num"), (int*)&nNumCheckCommand );

	for( int i = 0; i<nNumCheckCommand; i++ )
	{
		strKeyName.Format( _T("Command_%03d"), i );

		hIniFile.GetValue( strKeyName, _T("Command"), (CString*)&strCommand );
		szCheckCommands[i] = strCommand.GetAt(0);
		hIniFile.GetValue( strKeyName, _T("Min"), (double*)&(fCheckCommandData[0][i]) );
		hIniFile.GetValue( strKeyName, _T("Max"), (double*)&(fCheckCommandData[1][i]) );

		// 		CString strDebug;
		// 		strDebug.Format( _T("%c : %.3f - %.3f\n"), szCheckCommands[i], fCheckCommandData[0][i], fCheckCommandData[1][i] );
		// 		TRACE( strDebug );
	}

	return TRUE;
}

/** 
* GCode 에서 주석문을 제거 한다 
*/
// void pmac::CGCodeHelper::RemoveCommentFromGCode( std::string& strGCode )
void pa::CGCodeHelper::RemoveCommentFromGCode( char* pGCode )
{
	char* p = NULL;

	p = strstr( pGCode, "%" );
	if( p ) { *p = NULL; }
	p = strstr( pGCode, ";" );
	if( p ) { *p = NULL; }
	p = strstr(pGCode, "(");
	if (p) { *p = NULL; }
}

void pa::CGCodeHelper::RemoveCommantFromGCode2( char* pGCode, char* char_for_command[], int command_count )
{
	char* p = NULL;

	for( int i = 0; i<command_count; i++ )
	{
		p = strstr( pGCode, char_for_command[i] );
		if( p ) {
			*p = NULL;
		}
	}
}


/** 
* GCode를 space로 Parsing 해서 리턴한다 
*/
// void pmac::CGCodeHelper::ParsingGCode( std::string& strGCode, std::vector<std::string>& vtrstrParsingGCode )
// {
// 	char*	pCommand = (char*)strGCode.c_str();
// 	int		len = strlen( pCommand );
// 
// 	vtrstrParsingGCode.clear();
// 
// 	if( len <= 0 ) {
// 		return ;
// 	}
// 
// 	char sztemp[128];
// 	int index = 0;
// 
// 	memset((void*)sztemp, 0, sizeof(char)*128);
// 	for( int i = 0; i<len; i++ ) 
// 	{
// 		if( pCommand[i]!=' ' && pCommand[i]!=13 && pCommand[i]!=10 ) 
// 		{
// 			sztemp[index++] = pCommand[i];
// 		}
// 		else
// 		{
// 			sztemp[index++] = 0;
// 			std::string strTemp(sztemp);
// 			if( strlen( strTemp.c_str() ) ) {
// 				std::transform( strTemp.begin(), strTemp.end(), strTemp.begin(), ::toupper );
// 				vtrstrParsingGCode.push_back( strTemp );
// 			}
// 
// 			index = 0;
// 			memset((void*)sztemp, 0, sizeof(char)*128);
// 			if( pCommand[i]==13 || pCommand[i]==10 ) {
// 				break;
// 			}
// 		}
// 	}
// }

/** 
* GCode에 M30 명령이 있는지 확인한다 
*/
BOOL pa::CGCodeHelper::CheckM30_Stop( char* pGCode )
{
	char* p1 = strstr( pGCode, "M30" );
	char* p2 = strstr( pGCode, "m30" );
	return (BOOL)( p1 || p2 );
}

/** 
* GCode에 M47 명령이 있는지 확인한다 
*/
BOOL pa::CGCodeHelper::CheckM47_Repeat( char* pGCode )
{
	char* p1 = strstr( pGCode, "M47" );
	char* p2 = strstr( pGCode, "m47" );
	return (BOOL)( p1 || p2 );
}

/** 
* GCode에 M140-M145까지 툴 체인지 명령이 있으면, Tool의 사용율을 확인한다 
*/
// BOOL pmac::CGCodeHelper::CheckM140_M145_ToolChange( CString& strGCode, int* pErrorToolNo )
// {
// 	static CString STR_NC_COMMAND[] = {
// 		"M140", "M141", "M142", "M143", "M144", "M145", "M146", "M147",
// 		"m140", "m141", "m142", "m143", "m144", "m145", "m146", "m147"
// 	};
// 	int		nToolNo=0, nReplaceToolNo=0;
// 	int		nMCodeIndex = 0;
// 	BOOL	bFind = FALSE;
// 
// 	// 툴의 최대 사용율 기능이 활성화 되어 있어야 하고,
// 	if( strGCode.IsEmpty() == TRUE || Pmac::PTools->GetUseMaxToolUsage() == FALSE ) 
// 	{
// 		return TRUE;
// 	}
// 	
// 	// TRD 기능을 일반 Tool Change 기능에도 적용해야 한다
// 	// 	if( Pmac::PTools->GetUseTRDforToolChangeMacro() == FALSE ) {
// 	// 		return TRUE;
// 	// 	}
// 	// NC-Code에 Tool Change 명령이 포함되어 있는지 확인 한다 
// 	for( nToolNo = 0; nToolNo < 16; nToolNo++ ) 
// 	{
// 		nMCodeIndex = strGCode.Find( STR_NC_COMMAND[nToolNo] );
// 		if( nMCodeIndex != -1 ) 
// 		{
// 			bFind = TRUE;
// 			break;
// 		}
// 	}
// 
// 	// NC-Code에 Tool Change 명령이 없으면 리턴 
// 	if( bFind == FALSE ) 
// 	{
// 		return TRUE;	// strNcCommand중 M14n 명령이 없음 
// 	}
// 	
// 	// Tool 번호를 다시 계산 한다
// 	nToolNo %= 8;				// Tool 번호 계산 
// 	nToolNo += 1;				// Tool 번호를 1-base로 변경한다
// 	*pErrorToolNo = nToolNo;	// Tool 번호를 저장한다 
// 
// 	// 교체할 Tool의 사용율을 확인한다
// 	double fTempToolUsageRate	= Pmac::PTools->GetToolData( nToolNo ).fUsageRate;
// 	double fTempMaxUsageRate	= Pmac::PTools->GetMaxToolUsageRate();
// 
// 	if( fTempToolUsageRate > fTempMaxUsageRate ) 
// 	{
// 		if( Pmac::PTools->GetUseTRDforToolChangeMacro() == TRUE ) 
// 		{
// 			nReplaceToolNo = nToolNo;
// 			while( TRUE ) 
// 			{
// 				nReplaceToolNo = Pmac::PTools->GetNextRelatedToolNo( nReplaceToolNo );
// 				if( nReplaceToolNo == 0 ) 
// 				{
// 					break;
// 				}
// 				fTempToolUsageRate = Pmac::PTools->GetToolData( nReplaceToolNo ).fUsageRate;
// 				if( fTempToolUsageRate > fTempMaxUsageRate ) 
// 				{
// 					continue;
// 				}
// 				else
// 				{
// 					break;
// 				}
// 			}
// 
// 			if( nReplaceToolNo != 0 ) 
// 			{
// 				// Tool 번호 변경. ex> nToolNo==1 -> M140 
// 				strGCode.Replace( STR_NC_COMMAND[nToolNo-1], STR_NC_COMMAND[nReplaceToolNo-1] );		// 대문자 M14x
// 				strGCode.Replace( STR_NC_COMMAND[nToolNo-1+8], STR_NC_COMMAND[nReplaceToolNo-1] );		// 소문자 m14x
// 			}
// 		} 
// 		else 
// 		{
// 			// 툴의 최대 사용율 기능을 사용하고, 툴의 최대 사용율을 넘었지만 
// 			// 연동툴 기능을 사용하지 않아서 사용할 툴이 없음 
// 			return FALSE;	
// 		}
// 	} 
// 	else
// 	{
// 		return TRUE;
// 	}
// 
// 	// Tool을 교체 해야 하는데, nReplaceToolNo가 0이면 교체할 툴이 없는 것 임
// 	return (BOOL)( nReplaceToolNo != 0 );
// }

// 툴 교체 명령이 있을 경우,
//	툴 사용시간 기능을 사용할 경우,
//	 툴 사용시간이 지났을 경우,
/** 
* 최대 사용시간 조건 
*  - 최대 사용시간 조건을 사용하고, 시간이 지났을 경우 에러 처리 
* 연관툴 조건 
*  - 사용할 툴이 에러일 경우, 연관툴 검색 
*  - 있으면 사용
*  - 없으면 에러 
*/
/*
BOOL pa::CGCodeHelper::CheckM140_M147_ToolChange( char* pNCCode, int* pErrorToolNo, int *pnToolNo )
{	
static char*	STR_NC_COMMAND[] = { 
"M140", "M141", "M142", "M143", "M144", "M145", "M146", "M147",
"m140", "m141", "m142", "m143", "m144", "m145", "m146", "m147" };

// 연관툴 기능을 사용하지 않으면 리턴 
if( PTool->GetEnableRelatedTool() == FALSE ) {
return TRUE;
}

// 명령에 Tool Change 명령이 있을 경우, 사용 툴의 사용율을 확인해서 
// 지났을 경우, 연관툴을 찾는다 
BOOL	bFind = FALSE;
int		toolNo = 0;
char*	pToolChangeCmd = NULL;
for( toolNo = 0; toolNo<16; toolNo++ ) {
pToolChangeCmd = strstr( pNCCode, STR_NC_COMMAND[toolNo] );
if( pToolChangeCmd ) {
bFind = TRUE;
break;
}
}
if( bFind == FALSE ) {
return TRUE;
}

// Tool 번호를 다시 계산 한다
toolNo %= 8;
toolNo += 1;
if( pnToolNo ) {
*pnToolNo = toolNo;
}

// 교체할 tool의 사용율 및 에러코드 확인한다 
double	fToolUsingRate = PTool->GetToolData(toolNo)->fUsingRate;
DWORD	dwErrCode = PTool->GetToolData(toolNo)->dwErrCode;
double	fMaxUsingRate = 99.0;
int		nReplaceToolNo = 0;

if( fToolUsingRate > fMaxUsingRate || dwErrCode != 0 ) {
if( PTool->GetEnableRelatedTool() == TRUE ) {
// 연관툴 사용. 다음 사용할 툴을 찾는다 
nReplaceToolNo = PTool->GetNextRelatedToolNo( toolNo );
if( nReplaceToolNo != 0 ) {
// 명령을 변경 한다 
memcpy( (void*)pToolChangeCmd, (const void*)STR_NC_COMMAND[nReplaceToolNo-1], strlen(STR_NC_COMMAND[nReplaceToolNo-1]) );
} else {
// 연관 툴에서도 사용할 툴이 없다 
*pErrorToolNo = toolNo;
return FALSE;
}
} else {
// 연관툴을 사용하지 않음 
// 툴 사용시간 에러 
*pErrorToolNo = toolNo;
return FALSE;
}
} 

return TRUE;
}
*/

BOOL pa::CGCodeHelper::Check_ToolChange( char* pNCCode, int* pErrorToolNo, int *pnToolNo )
{
	static char* STR_M_CODE[] = {
		"M140", "M141", "M142", "M143", "M144", "M145", "M146", "M147",
		"m140", "m141", "m142", "m143", "m144", "m145", "m146", "m147" 
	};

	static char* STR_T_CODE[] = {
		"T1", "T2", "T3", "T4", "T5", "T6", "T7", "T8", "T9", "T10", "T11", "T12", "T13", "T14", "T15", "T16",   
		"t1", "t2", "t3", "t4", "t5", "t6", "t7", "t8", "t9", "t10", "t11", "t12", "t13", "t14", "t15", "t16"
	};

	static char* STR_NC_COMMAND[] = {
		"T1", "T2", "T3", "T4", "T5", "T6", "T7", "T8", "T9", "T10", "T11", "T12", "T13", "T14", "T15", "T16",  
		"t1", "t2", "t3", "t4", "t5", "t6", "t7", "t8", "t9", "t10", "t11", "t12", "t13", "t14", "t15", "t16"
	};

	//////////////////////////////////////////////////////////////////////////
	// 명령에 M140-M147이 있는지 확인. 있으면 T명령으로 교체
	BOOL	bFindMcode = FALSE;
	int		toolNo = 0;
	char*	pToolMacroCheck = NULL;
	char*	pToolChangeCmd = NULL;
	for (toolNo = 0; toolNo<pa::MAX_TOOL_NUM; toolNo++) 
	{
		pToolMacroCheck = strstr( pNCCode, STR_M_CODE[toolNo] );
		if( pToolMacroCheck ) {
			pNCCode = STR_T_CODE[toolNo];
			break;
		}
	}

	//////////////////////////////////////////////////////////////////////////
	// 명령에 툴 체인지 명령이 있는지 확인 
	BOOL	bFind = FALSE;
	for (toolNo = 1; toolNo<pa::MAX_TOOL_NUM; toolNo++)\
	{
		CString strTemp;
		strTemp = pNCCode;
		int nTemp1 = strTemp.Find(_T("T"));
		int nTemp2 = strTemp.Find(_T("t"));

		if (nTemp1 == -1 && nTemp2 == -1)
		{
			break;
		}

		strTemp = strTemp.Mid(1);
		int a = _ttoi(strTemp);
		pToolChangeCmd = strstr( pNCCode, STR_NC_COMMAND[toolNo - 1] );

		if( pToolChangeCmd ) {
			if (a == toolNo)
			{
				bFind = TRUE;
				break;
			}
		}
	}
	if( bFind == FALSE ) {
		// 없으면 리턴 
		return TRUE;
	}

	//////////////////////////////////////////////////////////////////////////
	// Tool 번호를 다시 계산 한다
	toolNo %= pa::MAX_TOOL_NUM + 1;
	//toolNo += 1;
	if( pnToolNo ) {
		*pnToolNo = toolNo;
	}

	//////////////////////////////////////////////////////////////////////////
	// 툴 사용시간 기능이나 연관툴 기능을 사용하지 않으면 리턴 
	if( !( PTool->GetEnableToolUsageTime() || PTool->GetEnableRelatedTool() ) ) {
		return TRUE;
	}

	//////////////////////////////////////////////////////////////////////////
	// 사용시간 에러 확인 
	BOOL fOverUsingRate = FALSE;
	if( PTool->GetEnableToolUsageTime() ) {
		double fToolUsingRate = PTool->GetToolData(toolNo)->fUsingRate;
		double fMaxUsingRate = 99.0;
		if( fToolUsingRate > fMaxUsingRate ) {
			fOverUsingRate = TRUE;
		}
	}
	//////////////////////////////////////////////////////////////////////////

	//////////////////////////////////////////////////////////////////////////
	// 툴 에러일 경우, 연관툴 확인 
	DWORD	dwToolErrorCode = PTool->GetToolData(toolNo)->dwErrCode;
	int		nReplaceToolNo = 0;
	if( fOverUsingRate == TRUE || dwToolErrorCode != 0 ) {
		if( PTool->GetEnableRelatedTool() == TRUE ) {
			// 연관툴 사용. 다음 사용할 툴을 찾는다 
			nReplaceToolNo = PTool->GetNextRelatedToolNo( toolNo );
			if( nReplaceToolNo != 0 ) {
				// 명령을 변경 한다 
				memcpy( (void*)pToolChangeCmd, (const void*)STR_NC_COMMAND[nReplaceToolNo-1], strlen(STR_NC_COMMAND[nReplaceToolNo-1]));
			} else {
				// 연관 툴에서도 사용할 툴이 없다 
				*pErrorToolNo = toolNo;
				return FALSE;
			}
		}
		else {
			// 연관툴을 사용하지 않음. 
			*pErrorToolNo = toolNo;
			return FALSE;
		}
	}
	//////////////////////////////////////////////////////////////////////////

	return TRUE;
}

// nToolNo 번호는 1번부터 시작. 리턴하는 tool 번호도 1부터 시작하는 번호 
// 만약 리턴이 0이면 사용할 수 있는 툴이 없는것 임 
/*
int pmac::CGCodeHelper::CheckM140_M145_Restart(int nToolNo )
{
double	fTempToolUasgeRate	= Pmac::PTools->GetToolData( nToolNo ).fUsageRate;
double	fTempMaxUsafeRete	= Pmac::PTools->GetMaxToolUsageRate();
int		nReplaceToolNo = nToolNo;

if( fTempToolUasgeRate > fTempMaxUsafeRete ) 
{
if( Pmac::PTools->GetUseTRDforToolChangeMacro() == TRUE ) 
{
nReplaceToolNo = nToolNo;
while( TRUE ) 
{
nReplaceToolNo = Pmac::PTools->GetNextRelatedToolNo( nReplaceToolNo );
if( nReplaceToolNo == 0 ) {
break;
}
fTempToolUasgeRate = Pmac::PTools->GetToolData( nReplaceToolNo ).fUsageRate;
if( fTempToolUasgeRate > fTempMaxUsafeRete ) {
continue;
} else {
break;
}
}
}
}

return nReplaceToolNo;
}
*/

int pa::CGCodeHelper::CheckM140_M145_Restart(int nToolNo )
{
	double fTempToolUsageRate = pa::PTool->GetToolData( nToolNo )->fUsingRate;
	double fTempMaxUsageRate  = 99.0;
	int nReplaceToolNo = nToolNo;

	if( pa::PTool->GetEnableToolUsageTime() )
	{
		// Tool 사용시간 기능이 Enable일 경우,
		if( fTempToolUsageRate > fTempMaxUsageRate ) 
		{
			// Tool의 사용율이 지났고, 
			if( pa::PTool->GetEnableToolUsageTime() )
			{
				// 연관툴 사용기능이 Enable 일 경우,
				// 사용할 수 있는 다음 툴을 찾는다 
				while( TRUE )
				{
					nReplaceToolNo = pa::PTool->GetNextRelatedToolNo( nReplaceToolNo );
					if( nReplaceToolNo == 0 ) 
					{
						break;
					}
					fTempToolUsageRate = pa::PTool->GetToolData( nReplaceToolNo )->fUsingRate;
					if( fTempToolUsageRate > 99.0 ) {
						continue;
					} 
					else 
					{
						break;
					}
				}
			}
		}
	}

	return nReplaceToolNo;
}

/** 
* GCode에 명령 교환
*/
/*
void pmac::CGCodeHelper::CheckGCodeReplace( CString& strGCode )
{
std::map<CString, CString>::iterator itr;

for( itr = PConfig->mapReplaceCommand.begin(); itr != PConfig->mapReplaceCommand.end(); itr++ ) 
{
CString strKey	= itr->first;
CString strValue= itr->second;
if( strGCode.Replace( strKey.MakeLower(), strValue ) == 0 ) 
{
strGCode.Replace( strKey.MakeUpper(), strValue );
}
}
}
*/

void pa::CGCodeHelper::CheckReplaceCommand( char* pGCode )
{
	char	szBuffer[256];
	char*	pTempGCode = pGCode;
	char*	pTempBuffer= szBuffer;
	char*	p = NULL;

	memset((void*)szBuffer, 0, sizeof(char)*256);

	for( int i = 0; i<nNumReplaceCommand; i++ ) {
		p = strstr( pGCode, szSourceCommand[i] );
		if( p ) {
			// pGCode에서 p까지 복사 
			int len1 = p - pTempGCode;
			memcpy((void*)pTempBuffer, pGCode, sizeof(char)*len1);
			pTempGCode += len1 + strlen(szSourceCommand[i]);			// 대체하는 코드 다음 명령을 가르킨다 
			// Replace 문자열 복사 
			int len2 = strlen(szReplaceCommand[i]);
			memcpy((void*)(pTempBuffer+len1), szReplaceCommand[i], sizeof(char)*len2);
			pTempBuffer += len2 + len1;
			// 나머지 문자열 복사 
			memcpy((void*)(pTempBuffer), (const void*)(pTempGCode), sizeof(char)*strlen(pTempGCode));
			//
			memset( (void*)pGCode, 0, sizeof(char)*256 );
			memcpy( (void*)pGCode, (const void*)szBuffer, sizeof(char)*strlen(szBuffer) );
		}
	}
}

/** 
* Nc File Check 함수
* 라인 단위로 입력되기 때문에 코드 단위로 파싱 해야함 
*/
BOOL pa::CGCodeHelper::CheckNcFile( char* pNCCode, CString& refErrorMsg )
{
	char sztemp[64];
	int tempIndex = 0;
	int len = strlen( pNCCode );

	// 검사할 명령의 개수가 0이면 리턴 한다 
	if( nNumCheckCommand == 0 ) {
		return TRUE;
	}

	//////////////////////////////////////////////////////////////////////////
	// 2016.07.27. profile 명령 예외 추가 
	if( strstr(pNCCode, "profile") || strstr(pNCCode, "PROFILE") )
	{
		return TRUE;
	}
	//////////////////////////////////////////////////////////////////////////
	// 2023.04.28. "("가 있으면 스킵한다 
	if (strstr(pNCCode, "(") || strstr(pNCCode, ")") || strstr(pNCCode, ";"))
	{
		return TRUE;	
	}

	memset( (void*)sztemp, 0, sizeof(char)*64 );
	tempIndex = 0;

	for( int i = 0; i<len; i++ )
	{
		char c = pNCCode[i];		
		if (c == ' ') continue;	// skip space 

		BOOL bIsValue = ( ( c >= '0' && c <= '9' ) || ( c == '.' ) || ( c == '-') || ( c == '+' ) );

		if( !bIsValue ) 
		{
			if( tempIndex > 0 )
			{
				// 데이터 확인 
				char	cCode = sztemp[0];
				double	fData = atof(sztemp+1);
				BOOL	bFind = FALSE;
				int		index_command = 0;

				if (cCode == '%') continue; 
				else if (cCode == 'G' || cCode == 'g') 
				{
// 					int nData = atoi(sztemp + 1);
// 					// bIsBetweenG01andG00 = (nData == 0) ? FALSE : TRUE;	// TRUE일 때만, Z축 범위 검사를 한다 
// 					if (nData == 1) { bIsBetweenG01andG00 = TRUE; }
// 					else if (nData == 0) { bIsBetweenG01andG00 = FALSE; }
// 					SubCoord 검사 기능 추가 필요 

					// G 명령일 경우, 00,01 G54.1 처럼 SubCoord가 있는지 확인 해야 함 
					char* point_ptr = strstr(sztemp+1, ".");
					if (point_ptr != NULL) 
					{
						char szGcode[32]; memset((void*)szGcode, 0, 32);
						char szSubCoord[32]; memset((void*)szSubCoord, 0, 32);
						memcpy((void*)szGcode, (void*)(sztemp+1), (point_ptr - (sztemp + 1)));
						memcpy((void*)szSubCoord, (void*)(point_ptr+1), strlen(point_ptr + 1));

						int nGCode = atoi(szGcode);
						int nSubCoord = atoi(szSubCoord);

						if (nGCode >= 53 && nGCode <= 61) 
						{
							if (nSubCoord >= 0 && nSubCoord <= 10) 
							{
								bIsSubCoord = TRUE;
							}
						}
					}
					else 
					{
						int val = atoi(sztemp+1);
						if (val == 1) { bIsBetweenG01andG00 = TRUE; }
						else if (val == 0) { bIsBetweenG01andG00 = FALSE; }
					}

				}
				else if (cCode == 'A' || cCode == 'a') 
				{
					A_Position = atof(sztemp+1);
				}
				else if (cCode == 'B' || cCode == 'b')
				{
					B_Position = atof(sztemp+1);
				}
				else 
				{
					for( index_command = 0; index_command<nNumCheckCommand; index_command++ )
					{
						if( cCode == szCheckCommands[index_command] ) {
							bFind = TRUE;
							if (cCode == 'Z') 
							{
								// Z축만 G01-G00 사이에 있을때, 
								// 좌표계가 Sub 좌표계를 사용하고 있을 때, 
								// A, B축이 0, 180, -180 일 때, 검사 한다 
								if ((bIsBetweenG01andG00 == TRUE) && 
									(bIsSubCoord == TRUE) && 
									(fabs(A_Position) < 0.01 || fabs(A_Position-180) < 0.01 || fabs(A_Position + 180) < 0.01) && 
									(fabs(B_Position) < 0.01 || fabs(B_Position-180) < 0.01 || fabs(B_Position + 180) < 0.01)) 
								{ 
									bFind = TRUE; 
								}
								else 
								{
									bFind = FALSE; 
									//continue;
								}
							}
							break;
						}
					}

					if( bFind ) {
						if( (fData - fCheckCommandData[0][index_command]) > -0.1 &&
							(fCheckCommandData[1][index_command] - fData) > -0.1 ) {
								// OK
						} 
						else {
							// ERROR. 데이터 범위 넘어섬
							CString strTemp = hcutil::ASCII_TO_CSTRING(sztemp);
							if (cCode == 'X' || cCode == 'Y' || cCode == 'Z' || 
								cCode == 'A' || cCode == 'B' || cCode == 'C') 
							{
								refErrorMsg.Format(_T("Data out of range command \"%s\" : %.3f ~ %.3f"), 
									strTemp, 
									fCheckCommandData[0][index_command], 
									fCheckCommandData[1][index_command]);
							}
							else 
							{
								refErrorMsg.Format(_T("Data out of range command \"%s\" : %d ~ %d"), 
									strTemp, 
									(int)fCheckCommandData[0][index_command], 
									(int)fCheckCommandData[1][index_command]);
							}
							return FALSE;
						}
					}
					else {
						// 등록되지 않은 명령도 에러를 발생한다 
// 						CString strTemp = hcutil::ASCII_TO_CSTRING(sztemp);
// 						refErrorMsg.Format(_T("Unregistered command \"%s\""), strTemp); 
// 						return FALSE;
						// 위 코드에 문제가 있어, 에러를 발생하지 않도록 수정 
						return TRUE;
					}
				}
			}

			// 초기화 
			tempIndex = 0;
			memset((void*)sztemp, 0, sizeof(char)*64);
			sztemp[tempIndex++] = c;
		}
		else 
		{
			sztemp[tempIndex++] = c;
		}
	}

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////

/** 
 * M140-M148을 T명령으로 변환 
 * T명령에 0이 붙었을 경우 제거 (T001 -> T1) 해서 pNCCode를 변경
 * 툴 번호를 리턴 (1-18)
 * 툴 명령이 아니면 툴 번호를 0으로 리턴 한다 
 */
int pa::CGCodeHelper::ConvertToolChangeCommand( char* pNCCode )
{
	int tool_no = 0;

	// M140~M147 을 T1~T8로 변경 
	if ((pNCCode[0] == 'M' || pNCCode[0] == 'm') &&
		(pNCCode[1] == '1' && pNCCode[2] == '4' &&
		 pNCCode[3] >= '0' && pNCCode[3] <= '7'))
	{
		pNCCode[0] = 'T';
		pNCCode[1] = pNCCode[3] + 1;
		pNCCode[2] = pNCCode[3] = NULL;
		tool_no = pNCCode[1] - '0';
	}

	// T01, T001등 을 T1로 변경 
	if ((pNCCode[0] == 'T' || pNCCode[0] == 't') && 
		(pNCCode[1] == '0'))
	{
		char sztemp[32];
		//int toolno = 0;
		memset((void*)sztemp, 0, 32);
		for (int i = 0; i<32; i++)
		{
			sztemp[i] = pNCCode[i+1];
		}
		tool_no = (int)atoi(sztemp);
		sprintf(pNCCode, "T%d", tool_no);
	}
	// 2023.02.02 bychul2 추가 
	else if ((pNCCode[0]=='T' || pNCCode[0]=='t'))
	{
		tool_no = (int)atoi(pNCCode+1);
		sprintf(pNCCode, "T%d", tool_no);
	}

	return tool_no;
}

BOOL pa::CGCodeHelper::CheckM140_M147_ToolChange2( int toolNo, char* pNCCode, int* pErrorToolNo, int *pnToolNo )
{
	//////////////////////////////////////////////////////////////////////////
	// Tool 번호를 저장 
	if( pnToolNo ) {
		*pnToolNo = toolNo;
	}

	//////////////////////////////////////////////////////////////////////////
	// 툴 사용시간 기능이나 연관툴 기능을 사용하지 않으면 리턴 
	if( !( PTool->GetEnableToolUsageTime() || PTool->GetEnableRelatedTool() ) ) {
		return TRUE;
	}

	//////////////////////////////////////////////////////////////////////////
	// 사용시간 에러 확인 
	BOOL fOverUsingRate = FALSE;
	if( PTool->GetEnableToolUsageTime() ) {
		double fToolUsingRate = PTool->GetToolData(toolNo)->fUsingRate;
		double fMaxUsingRate = 99.0;
		if( fToolUsingRate > fMaxUsingRate ) {
			fOverUsingRate = TRUE;
		}
	}
	//////////////////////////////////////////////////////////////////////////

	//////////////////////////////////////////////////////////////////////////
	// 툴 에러일 경우, 연관툴 확인 
	DWORD	dwToolErrorCode = PTool->GetToolData(toolNo)->dwErrCode;
	int		nReplaceToolNo = 0;
	if( fOverUsingRate == TRUE || dwToolErrorCode != 0 ) {
		if( PTool->GetEnableRelatedTool() == TRUE ) {
			// 연관툴 사용. 다음 사용할 툴을 찾는다 
			nReplaceToolNo = PTool->GetNextRelatedToolNo( toolNo );
			if( nReplaceToolNo != 0 ) {
				// 명령을 변경 한다 
				// memcpy( (void*)pToolChangeCmd, (const void*)STR_NC_COMMAND[nReplaceToolNo-1], strlen(STR_NC_COMMAND[nReplaceToolNo-1]) );
				sprintf(pNCCode, "T%d", nReplaceToolNo);
			} else {
				// 연관 툴에서도 사용할 툴이 없다 
				*pErrorToolNo = toolNo;
				return FALSE;
			}
		}
		else {
			// 연관툴을 사용하지 않음. 
			*pErrorToolNo = toolNo;
			return FALSE;
		}
	}
	//////////////////////////////////////////////////////////////////////////

	return TRUE;
}

