//////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////
#include "stdafx.h"
#include "EPACommonHeader.h"

namespace pa 
{
//////////////////////////////////////////////////////////////////////////

EN_USER_MODE	USER_MODE = USER_MODE_USR;
CString	STR_USER_MODE[USER_MODE_NUM] =
{
	_T("User"),
	_T("Manager"),
	_T("RND")
};

CString GET_RND_PASSWORD()
{
	CString strRndPassword;

	int month = pa::PPAStatus->GetThreadState()->nPAMonth;
	int day = pa::PPAStatus->GetThreadState()->nPADay;

	int mTenth = month / 10 + 1;
	int mOneth = (month % 10 + 1) % 10;

	int dTenth = day / 10;
	int dOneth = day % 10;

	// Password is a four digit passcode: (M+1)(M+1)DD
	//strRndPassword.Format(_T("%d%d%d%d"), mTenth, mOneth, dTenth, dOneth);
	strRndPassword.Format(_T("%d%d%d%d"), mTenth, mOneth, mTenth, mOneth);

	return strRndPassword;
}

CString	STR_USER_MODE_PW[USER_MODE_NUM] =
{
	_T(""),
	_T("100321"),
	_T("Noused")
};

void SET_CURRENT_USERMODE(EN_USER_MODE user_mode)
{
	pa::PPAStatus->GetThreadState()->hUserMode = user_mode;
}

EN_USER_MODE GET_CURRENT_USERMODE()
{
	return pa::PPAStatus->GetThreadState()->hUserMode;
}

//////////////////////////////////////////////////////////////////////////

CString STR_PA_RUN_STATUS[] = 
{
	_T("Idle"),
	_T("Run"),
	_T("Unknown"),
	_T("Error"),
	_T("Pause")
};

CString STR_COORDINATE[COORD_NUM] = 
{
	_T("G53"),
	_T("G54"),
	_T("G55"),
	_T("G56"),
	_T("G57"),
	_T("G58"),
	_T("G59")
};

CString STR_TEACHING_POINT[TEACHING_POINT_NUM] =
{
	_T("Tool No.1"),	// 1
	_T("Tool No.2"),	// 2
	_T("Tool No.3"),	// 3
	_T("Tool No.4"),	// 4
	_T("Tool No.5"),	// 5
	_T("Tool No.6"),	// 6
	_T("Tool No.7"),	// 7
	_T("Tool No.8"),	// 8
	_T("Tool No.9"),	// 29
	_T("Tool No.10"),	// 30
	_T("Tool No.11"),	// 31
	_T("Tool No.12"),	// 32
	_T("Tool No.13"),	// 33
	_T("Tool No.14"),	// 34
	_T("Tool No.15"),	// 35
	_T("Tool No.16"),	// 36
	_T("Tool No.17"),	// 37
	_T("Tool No.18"),	// 38
	_T("Tool No.19"),	// 39

	_T("Ready Position"),		// 9
	_T("Ready Position #2"),	// 18
	_T("Ready Position #3"),	// 21 (? TBD)
	_T("Ready Position #4"),	// 22 (? TBD)

	_T("Block Loading"),		// 10
	_T("Block Unloading"),		// 11 // 2017.06.28 추가
	_T("Block Working"),		// 12

	_T("Tool Sensing Up"),		// 19
	_T("Tool Sensing Down")		// 20
};

int N_TEACHING_POINT_NO[TEACHING_POINT_NUM] =
{
	1,	// Tool 1
	2,	// Tool 2
	3,	// Tool 3
	4,	// Tool 4
	5,	// Tool 5
	6,	// Tool 6
	7,	// Tool 7
	8,	// Tool 8
	29,	// Tool 9
	30,	// Tool 10
	31,	// Tool 11
	32,	// Tool 12
	33,	// Tool 13
	34,	// Tool 14
	35,	// Tool 15
	36,	// Tool 16
	37,	// Tool 17
	38,	// Tool 18
	39,	// Tool 19

	9,	// Ready 1
	18,	// Ready 2
	21,	// Ready 3 (? TBD)
	22,	// Ready 4 (? TBD)

	10, // Block Load
	11,	// Block Unload
	12,	// Block Work 

	19,	// Sensing Up 
	20	// Sensing Down 
};

CString STR_OPTION[OPTION_NUM] =
{
	_T("ZAxis Origin Offset"),
	_T("Tool Sensing High Speed"),
	_T("Tool Sensing Low Speed"),
	_T("Tool Sensing Margin"),
	// 2017.01.11
	_T("Tool Pocket Put Offset")
};

CString STR_NC_FILESTATE[MAX_NCFILE_NUM] = 
{
	_T("Before"),
	_T("Run"),
	_T("Complete"),
	_T("Stop"),
	_T("Error")
};

#ifdef _TOOL_POCKET_8_
CString STR_TOOL[TOOL_NUM] =
{
	_T("Tool 1"),
	_T("Tool 2"),
	_T("Tool 3"),
	_T("Tool 4"),
	_T("Tool 5"),
	_T("Tool 6"),
	_T("Tool 7"),
	_T("Tool 8")
};
#endif

#ifdef _TOOL_POCKET_12_
CString STR_TOOL[TOOL_NUM] = 
{
	_T("Tool 1"),
	_T("Tool 2"),
	_T("Tool 3"),
	_T("Tool 4"),
	_T("Tool 5"),
	_T("Tool 6"),
	_T("Tool 7"),
	_T("Tool 8"),
	_T("Tool 9"),
	_T("Tool 10"),
	_T("Tool 11"),
	_T("Tool 12")
};
#endif

COLORREF CLR_NC_FILESTATE[NCFILE_STATE_NUM] =
{
	RGB( 200, 120,  80 ),	// Before
	RGB( 120, 200, 120 ),	// Run
	RGB( 120, 120, 200 ),	// Complete
	RGB( 200, 120, 200 ),	// Stop
	RGB( 255, 100, 100 )	// Error
};

CString STR_RUNMODE[RUNMODE_NUM] = 
{
	_T("Stop"),
	_T("ToStop"),
	_T("ToRun"),
	_T("Run"),
	_T("Init."),
	_T("Error"),
	_T("Pause")
};

//////////////////////////////////////////////////////////////////////////

CString STR_AUTOLOADER_TEACHING_POINT_NAME[AUTOLOADER_TP_NUM] =
{
	_T("First_Block_Position"),
	_T("Block_Exchanging_Position"),	//_T("Rotation_Position"),
	_T("Block_Pitch"),
	_T("GetPut_Down_Stroke"),	
	_T("GetPut_Up_Stroke"),
	_T("GetPut_Sensing_Offset"),
	_T("GetPut_BarcodeSensing_Offset"),
	_T("Gripper_Put_Offset"),
	_T("GetPut_Fast_Speed"),
	_T("GetPut_Slow_Speed"),
	_T("Slot_Jump_Number"),
	_T("Slot_Jump_Dist"),
	_T("Gripper_Get_Offset"),
	_T("Block_Load_Unload_A_Pos"),
	_T("Block_Load_Ubload_B_Pos"),
	_T("Number_Of_Block")
};

CString STR_BLOCK_STATE[BLOCK_STATE_NUM] = {
	_T("Empty"),
	_T("Ready"),
	_T("Running"),
	_T("Complete"),
	_T("Error"),
	_T("Lost")
};

//////////////////////////////////////////////////////////////////////////
// input bit 번호 저장 
int SPAStatus::INPUT_BIT_NO[IN_NUM] = 
{
	10001, 10002, 10003, 10004, 10005, 10006, 10007, 10008,
	20001, 20002, 20003, 20004, 20005,
	20006, 20007, 20008, 20009, 20010,
	20011, 20012, 20013, 20014, 20015, 
	20016, 20017, 20018, 20019, 20020,
	20021, 20022, 20023, 20024, 20025, 
	20026, 20027, 20028, 20029, 20030,
	20031, 20032
};

// output bit 번호 저장 
int SPAStatus::OUTPUT_BIT_NO[OUT_NUM] = 
{
	13, 14, 15, 16, 17, 18, 19, 20,
	20033, 20034, 20035, 20036, 20037,
	20038, 20039, 20040, 20041, 20042,
	20043, 20044, 20045, 20046, 20047, 
	20048, 20049, 20050, 20051, 20052,  
	20053, 20054, 20055, 20056, 20057,  
	20058, 20059, 20060, 20061, 20062,  
	20063, 20064
};
//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////

// TCHAR*	P_NCFILE_PATH		= _T("\\SD Card\\ncfiles");			// 프로그램에서 사용하는 NC 파일 경로 ( \\SD Card\\ncfiles )
// 
// TCHAR*	P_LOG_FILE_PATH		= _T("\\SD Card\\Log");				// 

// TODO: figure this out
TCHAR* P_USB_NCFILE_PATH = NCFILE_PATH;				// USB 메모리의 NC 파일 경로 ( \\하드 디스크 )

void GET_NCFILE_FULL_PATH( CString& strNCFileName )
{
	strNCFileName = CString( NCFILE_PATH ) + CString( _T("\\") ) + strNCFileName;
}

//////////////////////////////////////////////////////////////////////////
// FileMgr 화면 컬러 정의
// COLORREF CLR_FILEMGR_MAIN		= RGB( 96, 96, 216 );
// COLORREF CLR_FILEMGR_REGISTER	= RGB( 96, 96, 216 ); //RGB( 198, 255, 255 );
// COLORREF CLR_FILEMGR_COPY		= RGB( 96, 96, 216 );
COLORREF CLR_FILEMGR_MAIN		= RGB( 96, 96, 216 );
COLORREF CLR_FILEMGR_REGISTER	= RGB( 198, 255, 255 ); //RGB( 198, 255, 255 );
COLORREF CLR_FILEMGR_COPY		= RGB( 250, 224, 212 );

//////////////////////////////////////////////////////////////////////////
// Setup 화면 컬러 정의 
COLORREF CLR_SETUP_MAIN			= RGB( 220, 220, 220 );
COLORREF CLR_SETUP_TEACHING		= RGB( 198, 255, 255 );
COLORREF CLR_SETUP_TOOL			= RGB( 209, 255, 202 );
COLORREF CLR_SETUP_AUTOLOADER	= RGB( 250, 224, 212 );
COLORREF CLR_SETUP_OPTION		= RGB( 255, 198, 255 );
COLORREF CLR_BUTTON_EMO_RESET	= RGB( 255, 64, 64 );
COLORREF CLR_BUTTON_BACK		= RGB( 128, 128, 220 );
COLORREF CLR_SETUP_IO			= RGB( 198, 255, 255 );
COLORREF CLR_SETUP_LOG			= RGB( 250, 244, 192 );
COLORREF CLR_SETUP_BKGND		= RGB( 190, 190, 190 );

COLORREF CLR_SETUP_MAIN_USER		= RGB(250, 250, 250);
COLORREF CLR_SETUP_AUTO_TEACHING	= RGB(120, 160, 255);
COLORREF CLR_SETUP_AUTO_CALIBRATION	= RGB(255, 153, 120);

//////////////////////////////////////////////////////////////////////////
// Multi-Origin Data
//////////////////////////////////////////////////////////////////////////

SMultiOriginHolderInfo::SMultiOriginHolderInfo()
{
	nNumOfHolder = 0;
	for (int i = 0; i<50; i++) { nHolderNumber[i] = 0; }
	nSelectedIndex = -1;
	pRefMOD_ = NULL;
	pRefATMOP_ = NULL;
}

void SMultiOriginHolderInfo::SetRefMultiOriginData(SMultiOriginData* pMOD)
{
	pRefMOD_ = pMOD;
}

void SMultiOriginHolderInfo::SetRefAutoTeachMultiOrgParam(SAutoTeachMultiOrgParam* pATMOP)
{
	pRefATMOP_ = pATMOP;
}

SMultiOriginData* SMultiOriginHolderInfo::GetRefMultiOriginData()
{
	return pRefMOD_;
}

BOOL SMultiOriginHolderInfo::Load(TCHAR* pFilepath, CString& strErrMsg)
{
	CCEIniFile iniFile;
	CString strKeyname, strValuename;
	int		iTemp;
	TCHAR	szTemp[64];
	DWORD	dw;

	strErrMsg.Format(_T(""));

	if (hcutil::IsExistFile(pFilepath) == FALSE) 
	{
		nNumOfHolder = 0;
		for (int i = 0; i<20; i++) 
		{
			nHolderNumber[i] = 0;
			memset((void*)szHolderFileName[i], 0, sizeof(TCHAR)*64);
		}
		nSelectedIndex = -1;
		return TRUE;
	}

	iniFile.Open(pFilepath);
	strKeyname.Format(_T("Holder"));
	iniFile.GetValue(strKeyname, _T("Num"), (int*)&iTemp); nNumOfHolder = iTemp;
	iniFile.GetValue(strKeyname, _T("SelectedIndex"), (int*)&iTemp); nSelectedIndex = iTemp;

	for (int i = 0; i<nNumOfHolder; i++)
	{
		strKeyname.Format(_T("Holder%d"), i);
		
		strValuename.Format(_T("ID"));
		iniFile.GetValue(strKeyname, strValuename, (int*)&iTemp); 
		nHolderNumber[i] = iTemp;

		strValuename.Format(_T("Filename"));
		memset((void*)szTemp, 0, sizeof(TCHAR)*64);
		iniFile.GetValue(strKeyname, strValuename, (LPTSTR)szTemp, 63);
		memcpy((void*)szHolderFileName[i], (const void*)szTemp, sizeof(TCHAR)*63);
	}

	iniFile.Close();

	return TRUE;
}

int SMultiOriginHolderInfo::HolderIndex(int holder_number)
{
	for (int i = 0; i<nNumOfHolder; i++)
	{
		if (nHolderNumber[i] == holder_number)
		{
			return i; 
		}
	}
	return -1;
}

int SMultiOriginHolderInfo::HolderNumber(int holder_index)
{
	if (holder_index < 0 || holder_index > nNumOfHolder)
		return -1;
	return nHolderNumber[holder_index];
}

int SMultiOriginHolderInfo::GetNumOfHolder()
{
	return nNumOfHolder;
}

int SMultiOriginHolderInfo::GetSelectedIndex()
{
	return nSelectedIndex;	
}

int SMultiOriginHolderInfo::GetSelectedHolderNumber()
{
	if (nSelectedIndex < 0) return -1;
	return nHolderNumber[nSelectedIndex];
}

TCHAR* SMultiOriginHolderInfo::GetSelectedHolderFileName()
{
	if (nSelectedIndex < 0) return NULL;
	return szHolderFileName[nSelectedIndex];
}

BOOL SMultiOriginHolderInfo::SetSelectIndex(int nIndex)
{
	if (hcutil::IsExistFile(INI_MULTI_ORIGIN_HOLDERINFO_PATH) == FALSE) 
		return FALSE;

	if (nIndex < 0 || nIndex > nNumOfHolder)
		return FALSE;

	nSelectedIndex = nIndex; 

	// ini 파일에 저장 
	CCEIniFile iniFile;
	iniFile.Open(INI_MULTI_ORIGIN_HOLDERINFO_PATH);
	iniFile.SetValue(_T("Holder"), _T("SelectedIndex"), (int)nSelectedIndex);

	return TRUE;
}

BOOL SMultiOriginHolderInfo::SetSelectHolderNumber(int holder_number)
{
	if (hcutil::IsExistFile(INI_MULTI_ORIGIN_HOLDERINFO_PATH) == FALSE) 
		return FALSE;

	int selected_index = HolderIndex(holder_number);

	if (selected_index == -1) 
		return FALSE;

	nSelectedIndex = selected_index;

	// ini 파일에 저장 
	CCEIniFile iniFile;
	iniFile.Open(INI_MULTI_ORIGIN_HOLDERINFO_PATH);
	iniFile.SetValue(_T("Holder"), _T("SelectedIndex"), (int)nSelectedIndex);

	return TRUE;
}

// 선택된 Holder의 정보를 파일에서 읽어 저장한다 
BOOL SMultiOriginHolderInfo::LoadSelectedHolderData(CString& strErrMsg)
{
	CString strFileapth; 
	BOOL b;

	if (pRefMOD_ == NULL || pRefATMOP_ == NULL) 
	{
		strErrMsg.Format(_T("not init Ref Object"));
		return FALSE; 
	}

	strFileapth.Format(_T("C:\\PNC\\Data\\Epnc\\Config\\%s"), szHolderFileName[nSelectedIndex]);

	b = pRefMOD_->load((TCHAR*)(LPCTSTR)strFileapth, strErrMsg, 0);

	if (b)
	{
		strFileapth.Format(_T("C:\\PNC\\Data\\Epnc\\Config\\%s"), pRefMOD_->GetFilenameForAutoTeachParam());
		b = pRefATMOP_->Load((TCHAR*)(LPCTSTR)strFileapth, strErrMsg);
		if (b)
		{
			;
		}
		else 
		{
			return FALSE;
		}
	}
	else 
	{
		pRefATMOP_->ResetData();
		return FALSE;
	}

	return TRUE;
}

void SMultiOriginHolderInfo::SaveSelectedHolderData()
{
	CString strFilepath; 

	if (pRefMOD_ == NULL) return ; 

	strFilepath.Format(_T("C:\\PNC\\Data\\Epnc\\Config\\%s"), szHolderFileName[nSelectedIndex]);

	pRefMOD_->save((TCHAR*)(LPCTSTR)strFilepath, 0);
}

//////////////////////////////////////////////////////////////////////////
// 파일이 없을 경우, False를 리턴한다 
BOOL SMultiOriginData::load( TCHAR* pFilePath, CString& strErrMsg, int holder_number )
{
	CCEIniFile	hIniFile;
	CString		strKeyName, strValueName;

	//////////////////////////////////////////////////////////////////////////
	// 파일이 없을 경우, 모두 0으로 초기화 한다 
	CString strFilePath;
	strFilePath.Format( _T("%s"), pFilePath );
	if( hcutil::IsExistFile( strFilePath ) == FALSE )
	{
		memset((void*)this, 0, sizeof(SMultiOriginData) );
		return FALSE;
	}
	//////////////////////////////////////////////////////////////////////////

	strErrMsg.Format( _T("") );

	hIniFile.Open( pFilePath );

	if (holder_number == -1) 
	{
		strKeyName.Format(_T("multi_origin_gcode"));
	}
	else 
	{
		strKeyName.Format(_T("multi_origin_gcode.%d"), holder_number);
	}

	hIniFile.GetValue(strKeyName, _T("num_gcode"), (int*)&nNumGCode);
	hIniFile.GetValue(strKeyName, _T("num_abutment"), (int*)&nNumAbutment);

	// 범위를 비교하기 위해, 범위 데이터를 먼저 읽는다 
	hIniFile.GetValue( _T("Offset"), _T("Min"), (double*)&fOffset_Min_ );
	hIniFile.GetValue( _T("Offset"), _T("Max"), (double*)&fOffset_Max_ );

	// AutoTeach Config Filename 8
	memset((void*)szFilanameForAutoTeachParam, 0, sizeof(TCHAR)*512);
	hIniFile.GetValue( _T("teaching_param"), _T("filename"), szFilanameForAutoTeachParam, 511);

	for( int i = 0; i<nNumGCode; i++ )
	{
		int gcode_no = 0;

		strValueName.Format( _T("gcode_%d"), i+1 );
		hIniFile.GetValue( strKeyName, strValueName, (int*)&gcode_no );

		load_gcode_offset( &hIniFile, i, gcode_no, holder_number );

		// 이미지 파일 경로와 
		memset((void*)hMultiOrigin[i].szImageFilename, 0, sizeof(TCHAR)*64);
		strValueName.Format(_T("image_filename_%d"), gcode_no);
		hIniFile.GetValue(strKeyName, strValueName, hMultiOrigin[i].szImageFilename, 63);

		// Abutmenut표시위치 좌표를 읽는다 
		CString strTemp, strX1, strY1, strX2, strY2;
		for (int j = 0; j<nNumAbutment; j++)
		{
			strValueName.Format(_T("abutment_area_%d_%d"), gcode_no, j);
			hIniFile.GetValue(strKeyName, strValueName, &strTemp);

			AfxExtractSubString(strX1, strTemp, 0, ',');
			AfxExtractSubString(strY1, strTemp, 1, ',');
			AfxExtractSubString(strX2, strTemp, 2, ',');
			AfxExtractSubString(strY2, strTemp, 3, ',');

			hMultiOrigin[i].nAbutmentArea[j][0] = _ttoi((LPCTSTR)strX1);
			hMultiOrigin[i].nAbutmentArea[j][1] = _ttoi((LPCTSTR)strY1);
			hMultiOrigin[i].nAbutmentArea[j][2] = _ttoi((LPCTSTR)strX2);
			hMultiOrigin[i].nAbutmentArea[j][3] = _ttoi((LPCTSTR)strY2);
		}
	}

	hIniFile.Close();

	return TRUE;
}

BOOL SMultiOriginData::CheckDataRange()
{
	for (int i = 0; i<nNumGCode; i++)
	{
		int gcode_no = 0;

		for (int j = 0; j<nNumAbutment; j++)
		{
			for (int k = 0; k<3; k++)
			{
				double val = hMultiOrigin[i].fOffset[j][k];
				if (val >= fOffset_Min_ && val <= fOffset_Max_) 
				{
					;
				}
				else 
				{
					return FALSE;
				}
			}
		}
	}
	return TRUE;
}

// start_no:1, stop_no=10
void SMultiOriginData::load_gcode_offset( CCEIniFile* pIniFile, int index, int gcode_no, int holder_number )
{
	CString strKeyName, strValueName;
	double	fTemp;
	int		nTemp;

	hMultiOrigin[index].nGcode	= gcode_no;

	for( int i = 0; i<nNumAbutment; i++ )
	{
		if (holder_number == -1)
		{
			strKeyName.Format( _T("G%d.%d"), gcode_no, i+1 );
		}
		else
		{
			strKeyName.Format( _T("G%d.%d.%d"), gcode_no, i+1, holder_number );
		}

		pIniFile->GetValue( strKeyName, _T("x_dist"), (double*)&fTemp ); 
		hMultiOrigin[index].fOffset[i][0] = fTemp;
		pIniFile->GetValue( strKeyName, _T("y_dist"), (double*)&fTemp ); 
		hMultiOrigin[index].fOffset[i][1] = fTemp;
		pIniFile->GetValue( strKeyName, _T("z_dist"), (double*)&fTemp ); 
		hMultiOrigin[index].fOffset[i][2] = fTemp;
		pIniFile->GetValue( strKeyName, _T("x_offset"), (double*)&fTemp ); 
		hMultiOrigin[index].fOffset[i][3] = fTemp;
		pIniFile->GetValue( strKeyName, _T("y_offset"), (double*)&fTemp ); 
		hMultiOrigin[index].fOffset[i][4] = fTemp;
		pIniFile->GetValue( strKeyName, _T("z_offset"), (double*)&fTemp ); 
		hMultiOrigin[index].fOffset[i][5] = fTemp;

		pIniFile->GetValue( strKeyName, _T("reverse_xyoffset"), (int*)&nTemp );
		hMultiOrigin[index].bReverseXY[i] = ( nTemp == 0 ) ? FALSE : TRUE;
	}
}

void SMultiOriginData::save( TCHAR* pFilePath, int holder_number )
{
	CCEIniFile	hIniFile;
	CString		strKeyName, strValueName;

	hIniFile.Open( pFilePath );

	if (holder_number == -1)
	{
		strKeyName.Format( _T("multi_origin_gcode") );
	}
	else 
	{
		strKeyName.Format( _T("multi_origin_gcode.%d"), holder_number );
	}

	hIniFile.SetValue( strKeyName, _T("num"), nNumGCode );

	for( int i = 0; i<nNumGCode; i++ )
	{
		int	gcode_no = hMultiOrigin[i].nGcode;
		save_gcode_offset( &hIniFile, i, gcode_no, holder_number );
	}

	hIniFile.Close();
}

// G57.1-G57.10까지 저장 
void SMultiOriginData::save_gcode_offset( CCEIniFile* pIniFile, int index, int gcode_no, int holder_number )
{
	CString strKeyName;

	for (int i = 0; i<nNumAbutment; i++)
	{
		if (holder_number == -1)
		{
			strKeyName.Format( _T("G%d.%d"), gcode_no, i+1 );
		}
		else 
		{		
			strKeyName.Format( _T("G%d.%d.%d"), gcode_no, i+1, holder_number );
		}

		pIniFile->SetValue( strKeyName, _T("x_dist"), (double)(hMultiOrigin[index].fOffset[i][0]) );
		pIniFile->SetValue( strKeyName, _T("y_dist"), (double)(hMultiOrigin[index].fOffset[i][1]) );
		pIniFile->SetValue( strKeyName, _T("z_dist"), (double)(hMultiOrigin[index].fOffset[i][2]) );
		pIniFile->SetValue( strKeyName, _T("x_offset"), (double)(hMultiOrigin[index].fOffset[i][3]) );
		pIniFile->SetValue( strKeyName, _T("y_offset"), (double)(hMultiOrigin[index].fOffset[i][4]) );
		pIniFile->SetValue( strKeyName, _T("z_offset"), (double)(hMultiOrigin[index].fOffset[i][5]) );

		pIniFile->SetValue( strKeyName, _T("reverse_xyoffset"), (int)(hMultiOrigin[index].bReverseXY[i] == FALSE ? 0 : 1) );
	}
}

//////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////
// 2016.11.18 수정 
/*
CString SAutoCalCoordinateOffsetParam::STR_PARAM_NAME[PARAM_NUM] =
{
	CString( _T("DummyPosX") ),
	CString( _T("DummyPosY") ),
	CString( _T("MeasurePosX") ),
	CString( _T("MeasurePosY") ),
	CString( _T("MeasurePosA") ),
	CString( _T("MeasurePosB") ),
	CString( _T("MeasurePosZ_AB0") ),
	CString( _T("MeasurePosZ_An") ),
	CString( _T("MeasurePosZ_Bn") ),
	CString( _T("Tool_Number") ),
	CString( _T("Tool_Diameter") ),
	CString( _T("Measure_Count") ),
	CString( _T("Disc_Thickness") ),
	CString( _T("Z_Axis_1st_MaxDistance") ),
	CString( _T("Z_Axis_2nd_MeasureOffset") ),
	CString( _T("XY_MeasureOffset") ),
	CString( _T("MoveSpeed_For_MeasurePosition") ),
	CString( _T("MoveSpeed_For_MeasureForword") ),
	CString( _T("MoveSpeed_For_MeasureBackword") )
};
*/

// enum EN_PARAM
// {
// 	PARAM_DUMMY_POS_X = 0,			// P6041
// 	PARAM_DUMMY_POS_Y,				// P6042
// 	// 		PARAM_MEASURE_POS_X,			// P6043: A,X축 측정시 X축 위치 
// 	// 		PARAM_MEASURE_POS_Y,			// P6044: B,Y축 측정시 Y축 위치 
// 	// 		PARAM_MEASURE_POS_A,			// P6045: X축 측정시 A축 위치
// 	// 		PARAM_MEASURE_POS_B,			// P6046: Y축 측정시 B축 위치 
// 
// 	// 2016.11.18 수정 (추가)
// 	PARAM_XPOS_FOR_AAXIS_MEAS,		// P6043: A축 측정을 위한 X축 위치
// 	PARAM_YPOS_FOR_BAXIS_MEAS,		// P6044: B축 측정을 위한 Y축 위치 
// 	PARAM_XPOS_FOR_XAXIS_MEAS,		// P6056: X축 측정을 위한 X축 위치
// 	PARAM_YPOS_FOR_YAXIS_MEAS,		// P6057: Y축 측정을 위한 Y축 위치 
// 
// 	PARAM_APOS_FOR_XAXIS_MEAS,		// P6045: X축 측정을 위한 A축 위치 
// 	PARAM_BPOS_FOR_YAXIS_MEAS,		// P6046: Y축 측정을 위한 B축 위치 
// 
// 	PARAM_MEASURE_POS_Z_AB0,		// P6047
// 	PARAM_MEASURE_POS_Z_An,			// P6048
// 	PARAM_MEASURE_POS_Z_Bn,			// P6049
// 
// 	PARAM_TOOL_NO,					// P6050
// 	PARAM_TOOL_DIAMETER,			// P6058 
// 	PARAM_MEASURE_COUNT,			// P6051
// 	PARAM_DISK_THICK,				// P6052
// 	PARAM_ZAXIS_1ST_MAX_DISTANCE,	// P6053: 첫번째 측정시 최대 측정 거리 
// 	PARAM_ZAXIS_2ST_MEASURE_OFFSET,	// P6054: 두번째 측정시 측정 옵셋 거리 
// 	PARAM_XY_MEASURE_OFFSET,		// P6055: 측정 위치 옵셋 (x, y)
// 	PARAM_MOVESPEED_FOR_MEAS_POS,	// P597 : 측정 위치로 이동 속도 
// 	PARAM_MOVESPEED_MEAS_FORWORD,	// P602 : 측정 이동 속도 (전진)
// 	PARAM_MOVESPEED_MEAS_BACKWORD,	// P603 : 측정 이동 속도 (후진)
// 	PARAM_NUM
// };
#ifdef _STANDARD_COORD_
CString SAutoCalCoordinateOffsetParam::STR_PARAM_NAME[PARAM_NUM] =
{
	CString( _T("DummyPosX") ),
	CString( _T("DummyPosY") ),

	CString( _T("XPosForBAxisMeasure") ),
	CString( _T("YPosForAAxisMeasure") ),
	CString( _T("XPosForXAxisMeasure") ),
	CString( _T("YPosForYAxisMeasure") ),

	CString( _T("APosForYAxisMeasure") ),
	CString( _T("BPosForXAxisMeasure") ),

	CString( _T("MeasurePosZ_AB0") ),
	CString( _T("MeasurePosZ_An") ),
	CString( _T("MeasurePosZ_Bn") ),
	CString( _T("Tool_Number") ),
	CString( _T("Tool_Diameter") ),
	CString( _T("Measure_Count") ),
	CString( _T("Disc_Thickness") ),
	CString( _T("Z_Axis_1st_MaxDistance") ),
	CString( _T("Z_Axis_2nd_MeasureOffset") ),
	CString( _T("XY_MeasureOffset") ),
	CString( _T("MoveSpeed_For_MeasurePosition") ),
	CString( _T("MoveSpeed_For_MeasureForword") ),
	CString( _T("MoveSpeed_For_MeasureBackword") )
};

#else 

CString SAutoCalCoordinateOffsetParam::STR_PARAM_NAME[PARAM_NUM] =
{
	CString( _T("DummyPosX") ),
	CString( _T("DummyPosY") ),

	CString( _T("XPosForAAxisMeasure") ),
	CString( _T("YPosForBAxisMeasure") ),
	CString( _T("XPosForXAxisMeasure") ),
	CString( _T("YPosForYAxisMeasure") ),

	CString( _T("APosForXAxisMeasure") ),
	CString( _T("BPosForYAxisMeasure") ),

	CString( _T("MeasurePosZ_AB0") ),
	CString( _T("MeasurePosZ_An") ),
	CString( _T("MeasurePosZ_Bn") ),
	CString( _T("Tool_Number") ),
	CString( _T("Tool_Diameter") ),
	CString( _T("Measure_Count") ),
	CString( _T("Disc_Thickness") ),
	CString( _T("Z_Axis_1st_MaxDistance") ),
	CString( _T("Z_Axis_2nd_MeasureOffset") ),
	CString( _T("XY_MeasureOffset") ),
	CString( _T("MoveSpeed_For_MeasurePosition") ),
	CString( _T("MoveSpeed_For_MeasureForword") ),
	CString( _T("MoveSpeed_For_MeasureBackword") )
};
#endif 

BOOL SAutoCalCoordinateOffsetParam::Load( TCHAR* pFilePath, CString& strErrMsg )
{
	CCEIniFile	hIniFile;
	CString		strKeyName;

	if( !hcutil::IsExistDir( CString(pFilePath) ) ) {
		strErrMsg.Format( _T("file not found !") );
		return FALSE;
	}

	hIniFile.Open( pFilePath );

	strKeyName.Format( _T("AutoCal") );

	for( int i = 0; i<(int)PARAM_NUM; i++ ) 
	{
		hIniFile.GetValue( strKeyName, STR_PARAM_NAME[i], (double*)&fParam[i] );
	}

	hIniFile.Close();

	return TRUE;
}

BOOL SAutoCalCoordinateOffsetParam::Save( TCHAR* pFilePath, CString& strErrMsg )
{
	CCEIniFile	hIniFile;
	CString		strKeyName;

	hIniFile.Open( pFilePath );

	strKeyName.Format( _T("AutoCal") );

	for( int i = 0; i<(int)PARAM_NUM; i++ ) 
	{
		hIniFile.SetValue( strKeyName, STR_PARAM_NAME[i], (double)fParam[i] );
	}

	hIniFile.Close();

	return TRUE;
}


//////////////////////////////////////////////////////////////////////////
// PARAM_MEASURE_P1_XPOS = 0,		// P6081 : P1. X축 위치
// PARAM_MEASURE_P1_YPOS,			// P6082 : P1. Y축 위치
// PARAM_MEASURE_P1_ZPOS,			// P     : P1. Z축 위치
// PARAM_MEASURE_P2_XPOS,			// P6083 : P2. X축 위치
// PARAM_MEASURE_P2_YPOS,			// P6084 : P2. Y축 위치 
// PARAM_MEASURE_P2_ZPOS,			// P     : P2. Z축 위치
// PARAM_MEASURE_P3_XPOS,			// P6085 : P3. X축 위치
// PARAM_MEASURE_P3_YPOS,			// P6086 : P3. Y축 위치 
// PARAM_MEASURE_P3_ZPOS,			// P     : P3. Z축 위치
// PARAM_TOOL_NO,					// P6088 : 측정에 사용할 툴 번호 
// PARAM_MEASURE_COUNT,				// P6089 : 측정 회수 
// PARAM_1ST_POCKET_X_DIST,			// P6090 : 1번 Pocket X축 위치
// PARAM_1ST_POCKET_Y_DIST,			// P6091 : 1번 Pocket Y축 위치
// PARAM_POCKET_X_DIST,				// P6092 : Pocket간 X축 거리 
// PARAM_POCKET_Y_DIST,				// P6093 : Pocket간 Y축 거리 
// PARAM_SENSOR_X_DIST,				// P6094 : Probe sensor 까지 x축 거리 
// PARAM_SENSOR_Y_DIST,				// P6095 : Probe sensor 까지 y축 거리 
// PARAM_1ST_MAX_DISTANCE,			// P6096 : 첫번째 측정시, 최대 측정 거리 
// PARAM_2ST_MEASURE_OFFSET,		// P6097 : 두번쨰 측정시, 최대 측정 거리 
// PARAM_MOVESPEED_FOR_MEAS_POS,	// P597 : 측정 위치로 이동 속도 
// PARAM_MOVESPEED_MEAS_FORWORD,	// P602 : 측정 이동 속도 (전진)
// PARAM_MOVESPEED_MEAS_BACKWORD,	// P603 : 측정 이동 속도 (후진)

CString SAutoTeachToolPocketParam::STR_PARAM_NAME[PARAM_NUM] = 
{
	CString( _T("MeausrePosX1") ),
	CString( _T("MeausrePosY1") ),
	CString( _T("MeausrePosZ1") ),
	CString( _T("MeausrePosX2") ),
	CString( _T("MeausrePosY2") ),
	CString( _T("MeausrePosZ2") ),
	CString( _T("MeausrePosX3") ),
	CString( _T("MeausrePosY3") ),
	CString( _T("MeausrePosZ3") ),
	CString( _T("Tool_No") ),
	CString( _T("Tool_Diameter") ),
	CString( _T("Measure_Count") ),
	CString( _T("1stPocketPosX") ),
	CString( _T("1stPocketPosY") ),
	CString( _T("PocketXDist") ),
	CString( _T("PocketYDist") ),
	CString( _T("SensorXDist") ),
	CString( _T("SensorYDist") ),
	CString( _T("1st_MaxDistance") ),
	CString( _T("2nd_MeasureOffset") ),
	CString( _T("MoveSpeed_For_MeasurePosition") ),
	CString( _T("MoveSpeed_For_MeasureForword") ),
	CString( _T("MoveSpeed_For_MeasureBackword") )
};

BOOL SAutoTeachToolPocketParam::Load( TCHAR* pFilePath, CString& strErrMsg )
{
	CCEIniFile	hIniFile;
	CString		strKeyName;
	CString		strFilePath;

	strFilePath.Format( _T("%s"), pFilePath );

	if( !hcutil::IsExistFile( strFilePath ) ) {
		strErrMsg.Format( _T("file not found !") );
		return FALSE;
	}

	hIniFile.Open( pFilePath );

	strKeyName.Format( _T("AT_ToolPocket") );

	for( int i = 0; i<(int)PARAM_NUM; i++ ) 
	{
		hIniFile.GetValue( strKeyName, STR_PARAM_NAME[i], (double*)&fParam[i] );
	}

	hIniFile.Close();

	return TRUE;
}

BOOL SAutoTeachToolPocketParam::Save( TCHAR* pFilePath, CString& strErrMsg )
{
	CCEIniFile	hIniFile;
	CString		strKeyName;

	hIniFile.Open( pFilePath );

	strKeyName.Format( _T("AT_ToolPocket") );

	for( int i = 0; i<(int)PARAM_NUM; i++ ) 
	{
		hIniFile.SetValue( strKeyName, STR_PARAM_NAME[i], (double)fParam[i] );
	}

	hIniFile.Close();

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////

BOOL SCoordinateOffsetDataRange::Load( TCHAR* pFilePath, CString& strErrMsg )
{
	TCHAR*	P_AXIS_NAME[pa::AXIS_NUM] = {_T("X_AXIS"), _T("Y_AXIS"), _T("Z_AXIS"), _T("A_AXIS"), _T("B_AXIS") };
	CCEIniFile	hIniFile;
	CString strKeyname;

	hIniFile.Open( pFilePath );

	// 각 축별로 default, min, max값을 읽어 저장한다 
	for( int i = 0; i<pa::AXIS_NUM; i++ )
	{
		strKeyname.Format( _T("%s"), P_AXIS_NAME[i] );

		hIniFile.GetValue( strKeyname, _T("default"), (double*)&fDefault[i] );
		hIniFile.GetValue( strKeyname, _T("min"), (double*)&fMin[i] );
		hIniFile.GetValue( strKeyname, _T("max"), (double*)&fMax[i] );
	}

	hIniFile.Close();

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////

BOOL SMeasureParamEtc::Load( TCHAR* pFilePath, CString& strErrMsg )
{
	CCEIniFile	hIniFile;
	CString strKeyname, strValuename;

	hIniFile.Open( pFilePath );

	// [Tool]
	strKeyname.Format( _T("Tool") );
	for( int i = 0; i<16; i++ )
	{
		strValuename.Format( _T("No%d"), i );
		hIniFile.GetValue( strKeyname, strValuename, (int*)&nUsingTool[i] );
	}
	hIniFile.GetValue( strKeyname, _T("DefaultDiameter"), (double*)&fDefaultToolDiameter );
	hIniFile.GetValue( strKeyname, _T("MinDiameter"), (double*)&fMinToolDiameter );
	hIniFile.GetValue( strKeyname, _T("MaxDiameter"), (double*)&fMaxToolDiameter );

	// [Disk]
	strKeyname.Format( _T("Disk") );
	hIniFile.GetValue( strKeyname, _T("DefaultThickness"), (double*)&fDefaultDiskThickness );
	hIniFile.GetValue( strKeyname, _T("MinThickness"), (double*)&fMinDiskThickness );
	hIniFile.GetValue( strKeyname, _T("MaxThickmess"), (double*)&fMaxDiskThickness );

	hIniFile.Close();

	return TRUE;
}

BOOL SMeasureParamEtc::CheckToolNo( int nToolNo, CString& strErrMsg )
{
	BOOL bRet = TRUE; 
	
	int numTools = pa::MODEL_INFO.GetNumTool();

	if (nToolNo >= 1 && nToolNo <= numTools)
	{
		if( pa::PPAStatus->GetMeasureParamEtc()->nUsingTool[nToolNo-1] == 0 ) 
		{
			// 사용할 수 없는 툴 번호 
			bRet = FALSE;
			strErrMsg.Format( _T("Tool number input error") );
		}
	}
	else 
	{
		bRet = FALSE;
		strErrMsg.Format( _T("Tool number input error") );
	}

	return bRet;
}

BOOL SMeasureParamEtc::CheckToolDiameter( double fTD, CString& strErrMsg )
{
	BOOL bRet = TRUE;
	double fMin = fMinToolDiameter;
	double fMax = fMaxToolDiameter;
	
	if( fTD < fMin || fTD > fMax ) 
	{
		// 툴 두께 입력 에러 
		bRet = FALSE;
		strErrMsg.Format( _T("Tool diameter input error (%.3f ~ %.3f)"), fMin, fMax );
	}

	return bRet;
}

BOOL SMeasureParamEtc::CheckDiskThickness( double fThick, CString& strErrMsg )
{
	BOOL bRet = TRUE;
	double fMin = fMinDiskThickness;
	double fMax = fMaxDiskThickness;

	if( fThick < fMin || fThick > fMax ) 
	{
		// 툴 두께 입력 에러 
		bRet = FALSE;
		strErrMsg.Format( _T("Disk thickness input error (%.3f ~ %.3f)"), fMin, fMax );
	}

	return bRet;
}

//////////////////////////////////////////////////////////////////////////
// enum EN_PARAM
// {
// 	PARAM_MEASURE_OFFSET_XAXIS = 0,		// P6061: X축 측정 시작 위치 옵셋 
// 	PARAM_MEASURE_OFFSET_YAXIS,			// P6062: Y축 측정 시작 위치 옵셋 
// 	PARAM_ZPOS_FOR_XAXIS,				// P6063: X축 측정시, Z축 위치
// 	PARAM_ZPOS_FOR_YAXIS,				// P6064: Y축 측정시, Z축 위치
// 	PARAM_ZPOS_FOR_ZAXIS,				// P6065: Z축 측정시, Z축 위치 
// 	PARAM_YPOS_FOR_XZAXIS,				// P6066: XZ축 측정시, Y축 위치 
// 	PARAM_TOOL_NO,						// P6067: 툴 번호 
// 	PARAM_TOOL_DIAMETER,				// P6068: 툴 직경 
// 	PARAM_ROUNDBAR_DIAMETER,			// P6069: 환봉 직경 
// 	PARAM_MEASURE_COUNT,				// P6070: 측정 회수 
// 	PARAM_ZAXIS_1ST_MAX_DISTANCE,		// P6071: 첫번째 측정시, 최대 측정 거리 
// 	PARAM_ZAXIS_2ST_MEASURE_OFFSET,		// P6072: 두번째 측정시, 측정 옵셋 거리 
// 	PARAM_MOVESPEED_FOR_MEAS_POS,		// P597
// 	PARAM_MOVESPEED_MEAS_FORWORD,		// P602
// 	PARAM_MOVESPEED_MEAS_BACKWORD,		// P603 
// 	PARAM_NUM
// }

CString SAutoTeachMultiOrgParam::STR_PARAM_NAME[PARAM_NUM] = 
{
	CString( _T("H_MeasureOffset_X_Axis [Offset]") ),		// Offset (환봉 끝에서 떨어진 거리. 측정시작 위치) 
	CString( _T("H_MeasureBase_Y_Axis [G54]") ),			// Y축 측정 기준 위치
	CString( _T("H_MeasureOffset_Y_Axis [Offset]") ),		// Offset (지그 부터 떨어진 거리)
	CString( _T("H_ZPos_For_XAxis [G54]") ),				// G54
	CString( _T("H_ZPos_For_YAxis [G54]") ),				// G54
	CString( _T("H_ZPos_For_ZAxis [G54]") ),				// G54
	CString( _T("H_YPos1_For_XZAxis_G57 [Offset]") ),		// Y축 측정 기준위치에서 떨어진 거리 
	CString( _T("H_YPos2_For_XZAxis_G57 [Offset]") ),		// Y축 측정 기준위치에서 떨어진 거리 
	CString( _T("H_YPos1_For_XZAxis_G56 [Offset]") ),		// Y축 측정 기준위치에서 떨어진 거리 
	CString( _T("H_YPos2_For_XZAxis_G56 [Offset]") ),		// Y축 측정 기준위치에서 떨어진 거리 
//	CString( _T("H_YPos_For_XZAxis_G55 [Offset]") ),		// Y축 측정 기준위치에서 떨어진 거리. Single abutment 기능 추가 
	CString( _T("H_YPos1_For_XZAxis_G61 [Offset]") ),		// Y축 측정 기준위치에서 떨어진 거리 
	CString( _T("H_YPos2_For_XZAxis_G61 [Offset]") ),		// Y축 측정 기준위치에서 떨어진 거리 	
	CString( _T("H_YPos1_For_XZAxis_G60 [Offset]") ),		// Y축 측정 기준위치에서 떨어진 거리 
	CString( _T("H_YPos2_For_XZAxis_G60 [Offset]") ),		// Y축 측정 기준위치에서 떨어진 거리 	
	CString( _T("H_XOffset_For_YAxis")),
	CString( _T("H_XOffset_Sign_For_Reserve")),

	CString( _T("V_MeasureOffset_Y_Axis [Offset]") ),		// Offset (환봉 끝에서 떨어진 거리. 측정시작 위치) 
	CString( _T("V_MeasureBase_X_Axis [G54]") ),			// X축 측정 기준 위치
	CString( _T("V_MeasureOffset_X_Axis [Offset]") ),		// Offset (지그 부터 떨어진 거리)
	CString( _T("V_ZPos_For_XAxis [G54]") ),				// G54
	CString( _T("V_ZPos_For_YAxis [G54]") ),				// G54
	CString( _T("V_ZPos_For_ZAxis [G54]") ),				// G54
	CString( _T("V_ZPos_For_XAxis_Reserve [G54]") ),		// G54
	CString( _T("V_ZPos_For_YAxis_Reserve [G54]") ),		// G54
	CString( _T("V_ZPos_For_ZAxis_Reserve [G54]") ),		// G54
	CString( _T("V_XPos1_For_YZAxis_G59 [Offset]") ),		// Y축 측정 기준위치에서 떨어진 거리 
	CString( _T("V_XPos2_For_YZAxis_G59 [Offset]") ),		// Y축 측정 기준위치에서 떨어진 거리 
	CString( _T("V_XPos1_For_YZAxis_G58 [Offset]") ),		// Y축 측정 기준위치에서 떨어진 거리 
	CString( _T("V_XPos2_For_YZAxis_G58 [Offset]") ),		// Y축 측정 기준위치에서 떨어진 거리 
	CString( _T("V_YOffset_For_XAxis")),					// X축 측정시 Y축 Offset 
	CString( _T("V_YOffset_Sign_For_Reserve")),				// X축 측정시 Y축 Offset 부호(반대쪽). 1이면 동일 -1이면 반대 

	CString( _T("Tool_No") ),
	CString( _T("Tool_Diameter") ),
	CString( _T("RoundBar_Diameter") ),
	CString( _T("Measure_Count") ),
	CString( _T("1st_MaxDistance") ),
	CString( _T("2nd_MeasureOffset") ),
	CString( _T("MoveSpeed_For_MeasurePosition") ),
	CString( _T("MoveSpeed_For_MeasureForword") ),
	CString( _T("MoveSpeed_For_MeasureBackword") )
};

BOOL SAutoTeachMultiOrgParam::Load( TCHAR* pFilePath, CString& strErrMsg )
{
	CCEIniFile	hIniFile;
	CString		strKeyName;
	CString		strFilePath;

	strFilePath.Format( _T("%s"), pFilePath );

	if( !hcutil::IsExistFile( strFilePath ) ) {
		strErrMsg.Format( _T("file not found !") );
		memset((void*)this, 0, sizeof(SAutoTeachMultiOrgParam) );
		return FALSE;
	}

	hIniFile.Open( pFilePath );

	strKeyName.Format( _T("AT_MultiOrg") );

	for( int i = 0; i<(int)PARAM_NUM; i++ ) 
	{
		hIniFile.GetValue( strKeyName, STR_PARAM_NAME[i], (double*)&fParam[i] );
		double fval = fParam[i];
		fval = fval;
	}

	hIniFile.Close();

	return TRUE;
} 

BOOL SAutoTeachMultiOrgParam::Save( TCHAR* pFilePath, CString& strErrMsg )
{
	CCEIniFile	hIniFile;
	CString		strKeyName;

	hIniFile.Open( pFilePath );

	strKeyName.Format( _T("AT_MultiOrg") );

	for( int i = 0; i<(int)PARAM_NUM; i++ ) 
	{
		hIniFile.SetValue( strKeyName, STR_PARAM_NAME[i], (double)fParam[i] );
	}

	hIniFile.Close();

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////

/*
CString SAutoTeachMultiOrgParam::STR_PARAM_H_TYPE_NAME[PARAM_H_TYPE_NUM] = 
{
	CString( _T("MeasureOffset_X_Axis [Offset]") ),		// Offset (환봉 끝에서 떨어진 거리) 
	CString( _T("MeasureBase_Y_Axis [G54]") ),			// Y축 측정 기준 위치
	CString( _T("MeasureOffset_Y_Axis [Offset]") ),		// Offset (지그 부터 떨어진 거리)
	CString( _T("ZPos_For_XAxis [G54]") ),				// G54
	CString( _T("ZPos_For_YAxis [G54]") ),				// G54
	CString( _T("ZPos_For_ZAxis [G54]") ),				// G54
	CString( _T("YPos_For_XZAxis_G57 [Offset]") ),		// Y축 측정 기준위치에서 떨어진 거리 
	CString( _T("YPos_For_XZAxis_G56 [Offset]") ),		// Y축 측정 기준위치에서 떨어진 거리 
	CString( _T("YPos_For_XZAxis_G55 [Offset]") ),		// Y축 측정 기준위치에서 떨어진 거리. Single abutment 기능 추가 

	CString( _T("Tool_No") ),
	CString( _T("Tool_Diameter") ),
	CString( _T("RoundBar_Diameter") ),
	CString( _T("Measure_Count") ),
	CString( _T("1st_MaxDistance") ),
	CString( _T("2nd_MeasureOffset") ),
	CString( _T("MoveSpeed_For_MeasurePosition") ),
	CString( _T("MoveSpeed_For_MeasureForword") ),
	CString( _T("MoveSpeed_For_MeasureBackword") )
};

CString SAutoTeachMultiOrgParam::STR_PARAM_V_TYPE_NAME[PARAM_V_TYPE_NUM] = 
{
	CString( _T("MeasureOffset_Y_Axis [Offset]") ),		// Offset (환봉 끝에서 떨어진 거리) 
	CString( _T("MeasureBase_X_Axis [G54]") ),			// X축 측정 기준 위치
	CString( _T("MeasureOffset_X_Axis [Offset]") ),		// Offset (지그 부터 떨어진 거리)
	CString( _T("ZPos_For_XAxis [G54]") ),				// G54
	CString( _T("ZPos_For_YAxis [G54]") ),				// G54
	CString( _T("ZPos_For_ZAxis [G54]") ),				// G54
	CString( _T("XPos_For_YZAxis_G59 [Offset]") ),		// Y축 측정 기준위치에서 떨어진 거리 
	CString( _T("XPos_For_YZAxis_G58 [Offset]") ),		// Y축 측정 기준위치에서 떨어진 거리 

	CString( _T("Tool_No") ),
	CString( _T("Tool_Diameter") ),
	CString( _T("RoundBar_Diameter") ),
	CString( _T("Measure_Count") ),
	CString( _T("1st_MaxDistance") ),
	CString( _T("2nd_MeasureOffset") ),
	CString( _T("MoveSpeed_For_MeasurePosition") ),
	CString( _T("MoveSpeed_For_MeasureForword") ),
	CString( _T("MoveSpeed_For_MeasureBackword") )
};

BOOL SAutoTeachMultiOrgParam::Load( TCHAR* pFilePath, CString& strErrMsg )
{
	CCEIniFile	hIniFile;
	CString		strKeyName;
	CString		strFilePath;

	strFilePath.Format( _T("%s"), pFilePath );

	if( !hcutil::IsExistFile( strFilePath ) ) {
		strErrMsg.Format( _T("file not found !") );
		return FALSE;
	}

	hIniFile.Open( pFilePath );

	strKeyName.Format( _T("MultiOrg_H_Type") );
	for( int i = 0; i<(int)PARAM_H_TYPE_NUM; i++ )
	{
		hIniFile.GetValue( strKeyName, STR_PARAM_H_TYPE_NAME[i], (double*)&fParamHType[i] );
		double fval = fParamHType[i];
		fval = fval;
	}

	strKeyName.Format( _T("MultiOrg_V_Type") );
	for( int i = 0; i<(int)PARAM_V_TYPE_NUM; i++ )
	{
		hIniFile.GetValue( strKeyName, STR_PARAM_V_TYPE_NAME[i], (double*)&fParamVType[i] );
		double fval = fParamVType[i];
		fval = fval;
	}

	hIniFile.Close();

	return TRUE;
}

BOOL SAutoTeachMultiOrgParam::Save( TCHAR* pFilePath, CString& strErrMsg )
{
	CCEIniFile	hIniFile;
	CString		strKeyName;

	hIniFile.Open( pFilePath );

	strKeyName.Format( _T("MultiOrg_H_Type") );
	for( int i = 0; i<(int)PARAM_H_TYPE_NUM; i++ ) 
	{
		hIniFile.SetValue( strKeyName, STR_PARAM_H_TYPE_NAME[i], (double)fParamHType[i] );
	}

	strKeyName.Format( _T("MultiOrg_V_Type") );
	for( int i = 0; i<(int)PARAM_V_TYPE_NUM; i++ ) 
	{
		hIniFile.SetValue( strKeyName, STR_PARAM_V_TYPE_NAME[i], (double)fParamVType[i] );
	}

	hIniFile.Close();

	return TRUE;
}
*/
//////////////////////////////////////////////////////////////////////////

//
void DELETE_OLD_FILE( int nKeepingDays, TCHAR* extension, TCHAR* path )
{
	HANDLE			hr;
	WIN32_FIND_DATA	hWFD;
	TCHAR			szPath[512];

	memset((void*)szPath, 0, sizeof(TCHAR)*512);
	//	_stprintf( szPath, _T("%s\\*.log"), LOG_PATH );
	_stprintf( szPath, _T("%s\\*.%s"), path, extension );

	hr = FindFirstFile( szPath, &hWFD );

	while( hr != INVALID_HANDLE_VALUE ) 
	{
		{
			CTime tmBase;
			CTime tmFile;

			tmBase = CTime::GetCurrentTime() - CTimeSpan( nKeepingDays, 0, 0, 0 );
			tmFile = CTime( hWFD.ftLastWriteTime );

			if( tmBase > tmFile ) 
			{
				TCHAR szTemp[512];
				memset((void*)szTemp, 0, sizeof(TCHAR)*512);
				//_stprintf( szTemp, _T("%s\\%s"), LOG_PATH, hWFD.cFileName );
				_stprintf( szTemp, _T("%s\\%s"), path, hWFD.cFileName );

				::DeleteFile( szTemp );
			}
		}

		if( FindNextFile( hr, &hWFD ) == FALSE )
		{
			break;
		}
	}

	FindClose( hr );
}

//////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////

void SPowerOnTestConfig::Load( TCHAR* pFileName )
{
	CCEIniFile	hIniFile;
	CString		strKeyName;

	if( pFileName != NULL && hcutil::IsExistFile( pFileName ) == TRUE ) {
		IsLoaded = 1;
	} else {
		IsLoaded = 0;
		return;
	}

	hIniFile.Open( pFileName );

	strKeyName.Format( _T("Tool") );
	
	hIniFile.GetValue( strKeyName, _T("tp_x_min"), (double*)&toolpocket_x_min );
	hIniFile.GetValue( strKeyName, _T("tp_x_max"), (double*)&toolpocket_x_max );
	hIniFile.GetValue( strKeyName, _T("tp_y_min"), (double*)&toolpocket_y_min );
	hIniFile.GetValue( strKeyName, _T("tp_y_max"), (double*)&toolpocket_y_max );

	hIniFile.Close();
}

//////////////////////////////////////////////////////////////////////////

SModelInfo2 MODEL_INFO;

SModelInfo2::SModelInfo2()
{
	memset((void*)this, 0, sizeof(SModelInfo2));
}

SModelInfo2::~SModelInfo2()
{

}

// 모델정보를 파일에서 읽어 초기화 한다 
void SModelInfo2::Load()
{
	CString		strFilePath(INI_MODEL_INFO_PATH);
	CCEIniFile	hIniFile;
	CString		strKeyName;
	CString		strTemp;
	int			num = 0;
	int			model_no = 0;
	int			ntemp;

	hIniFile.Open( strFilePath );

	hIniFile.GetValue( _T("Common"), _T("Num"), (int*)&num );
	hIniFile.GetValue( _T("Common"), _T("ModelNo"), (int*)&model_no );

	//////////////////////////////////////////////////////////////////////////

	strKeyName.Format( _T("Model%d"), model_no );

	hModelID = (EN_MODEL)model_no;

	hIniFile.GetValue( strKeyName, _T("NumAxis"), (int*)&nNumAxis );
	hIniFile.GetValue( strKeyName, _T("MachineName"), (LPTSTR)szMachineName, 64 );
	hIniFile.GetValue( strKeyName, _T("ModelName"), (LPTSTR)szModelName, 64 );
	hIniFile.GetValue( strKeyName, _T("DisplayModelName"), (LPTSTR)szDisplayModelName, 64 );

	hIniFile.GetValue( strKeyName, _T("bk_image_name"), (LPTSTR)szBkgndImageFileName, 64 );
	hIniFile.GetValue( strKeyName, _T("mn_font_sx"), (int*)&nModelNameFontSX );
	hIniFile.GetValue( strKeyName, _T("mn_font_sy"), (int*)&nModelNameFontSY );
	hIniFile.GetValue( strKeyName, _T("mn_offset_x"), (int*)&nModelNameOffsetX );
	hIniFile.GetValue( strKeyName, _T("mn_offset_y"), (int*)&nModelNameOffsetY );
	hIniFile.GetValue( strKeyName, _T("using_atc_door"), (int*)&nUsingATCDoor );
	hIniFile.GetValue( strKeyName, _T("autoloader_type"), (int*)&ntemp ); hAutoLoaderType = (EN_AL_TYPE)ntemp;
	hIniFile.GetValue( strKeyName, _T("using_multi_origin"), (int*)&nUsingMultiOrigin );

	hIniFile.GetValue( strKeyName, _T("input_filename"), (LPTSTR)szInputFileName, 128 );
	hIniFile.GetValue( strKeyName, _T("output_filename"), (LPTSTR)szOutputFileName, 128 );

 	hM28Option = M28_OPTION_NONE;
	hIniFile.GetValue(strKeyName, _T("m28_option"), &strTemp);

	int index = 0;
	while (TRUE)
	{
		CString str;
		if (AfxExtractSubString(str, strTemp, index, _T(',')) == FALSE) { 
			break;
		}
		index += 1;

		str.TrimLeft();
		str.TrimRight();
		if (str == _T("WET")) { hM28Option = (EN_M28_OPTION)(hM28Option | M28_OPTION_WET); }
		if (str == _T("DRY")) { hM28Option = (EN_M28_OPTION)(hM28Option | M28_OPTION_DRY); }
		if (str == _T("Z_WET")) { hM28Option = (EN_M28_OPTION)(hM28Option | M28_OPTION_Z_WET); }
	}

	hIniFile.GetValue( strKeyName, _T("m28_type"), (int*)&ntemp ); hM28Type = (EN_M28_TYPE)ntemp;
	hIniFile.GetValue( strKeyName, _T("pa_ctrl_type"), (int*)&ntemp ); hPaCtrlType = (EN_PA_CTRL_TYPE)ntemp;
	hIniFile.GetValue( strKeyName, _T("tool_pocket_type"), (int*)&ntemp); hToolPocketType = (EN_TOOL_POCKET_TYPE)ntemp;

	hIniFile.GetValue(strKeyName, _T("splash_image_filename"), (LPTSTR)szSplashDisplayImageFilename, 256);

	hIniFile.GetValue(strKeyName, _T("using_autoloader_hand_extend_sensor"), (int*)&nUsingAutoloaderHandExtendSensor);
	nUsingAutoloaderHandExtendSensor = (nUsingAutoloaderHandExtendSensor == 0) ? 0 : 1; 

	hIniFile.GetValue(strKeyName, _T("using_xystage_gripper_rotate"), (int*)&nUsingXYStageGripperRotate);
	nUsingXYStageGripperRotate = (nUsingXYStageGripperRotate == 0) ? 0 : 1;

	hIniFile.GetValue(strKeyName, _T("block_position_sensor_type"), (int*)&nBlockPositionSensorType);
	nBlockPositionSensorType = (nBlockPositionSensorType == 0) ? 0 : 1;

	//////////////////////////////////////////////////////////////////////////

	hIniFile.Close();
}

//////////////////////////////////////////////////////////////////////////

}

