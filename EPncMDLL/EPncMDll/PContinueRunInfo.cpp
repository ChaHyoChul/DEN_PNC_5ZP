#include "StdAfx.h"
#include "PContinueRunInfo.h"

pa::CPContinueRunInfo::CPContinueRunInfo(void)
{
	bComplete_ = TRUE;
}

pa::CPContinueRunInfo::~CPContinueRunInfo(void)
{
	Destroy();
}

BOOL pa::CPContinueRunInfo::Initialize( CString& strErrMsg )
{
	if( Create( 100, IThread::ThreadType_OneShot, NULL, 0 ) == false ) {
		strErrMsg.Format( _T("create thread error. CPContinueRunInfo::Initialize()") );
		return FALSE;
	}

	return TRUE;
}

void pa::CPContinueRunInfo::Destroy()
{
	Stop();		// stop thread 
}

void pa::CPContinueRunInfo::init( DWORD dwTargetLineNo )
{
	nPositionCoordinate_[AXIS_X] = 53;
	nPositionCoordinate_[AXIS_Y] = 53;
	nPositionCoordinate_[AXIS_Z] = 53;
	nPositionCoordinate_[AXIS_A] = 53;
	nPositionCoordinate_[AXIS_B] = 53;

	fPosition_[AXIS_X]= 0.0;
	fPosition_[AXIS_Y]= 0.0;
	fPosition_[AXIS_Z]= 0.0;
	fPosition_[AXIS_A]= 0.0;
	fPosition_[AXIS_B]= 0.0;

	nCoordinate_		= 53;			// G53
	nMovingVel_			= 0;			// G00
	nMovingMode_		= 90;			// G90
	nFeedRate_			= 1000;			// F1000
	nSpindle_			= 5;			// M05. Stop
	nSpindleSpeed_		= 5000;			// S5000		
	nDustCollection_	= 29;			// M29. Off 			
	nToolNo_			= 0;			// T0

	dwTargetLineNo_		= dwTargetLineNo;
	bComplete_			= FALSE;
	bTerminate_			= FALSE;
	bIsError_			= FALSE;

	nProfileNo_			= 0;			// 

	for( int i = 0; i<100; i++ ) 
	{
		nSpindleSpeedValues_[i] = 0; 
		nDwellValues_[i] = 0;
	}
	nNumSpindleDwell_ = 0;
}

BOOL pa::CPContinueRunInfo::StartCheckingRunInfo( DWORD dwTargetLineNo, CTransformVPst *pTransform )
{
	if( bComplete_ == FALSE ) {
		return FALSE;
	}

	init( dwTargetLineNo );

	pTransform_ = pTransform;

	Start();

	return TRUE;
}

BOOL pa::CPContinueRunInfo::IsComplete()
{
	return bComplete_;
}

BOOL pa::CPContinueRunInfo::IsTerminate()
{
	return bTerminate_;
}

// 강제 종료 
void pa::CPContinueRunInfo::Terminate()
{
	bTerminate_ = TRUE;
}

BOOL pa::CPContinueRunInfo::IsError()
{
	return bIsError_;
}

void pa::CPContinueRunInfo::Execute()
{
	char	szNCCode[256];

	PNCFile->SetWorkLine( 0 );

	for( DWORD i = 0; i<dwTargetLineNo_; i++ ) 
	{
		if( bTerminate_ == TRUE ) 
		{
			break;
		}

		memset((void*)szNCCode, 0, sizeof(char)*256);
	//	if( PNCFile->GetLine( i, TRUE, szNCCode ) == FALSE )
		if( PNCFile->GetNextLine( szNCCode ) == FALSE )
		{
			// NC 파일의 라인 개수를 넘어 선것!
			// error로 볼수 있고 (Target Line 번호 오류),
			// error로 안볼수도 있다 (이어서 실행할 라인이 없음)
			break;
		}
		else 
		{
			if (strstr(szNCCode, "%") ||
				strstr(szNCCode, ";") ||
				strstr(szNCCode, "("))
			{
				;
			}
			else if( update( szNCCode, i ) == FALSE )
			{
				// 에러 
				bIsError_ = TRUE;
			}
		}
	}

	TRACE(_T("Num Spindle Dell : %d\n"), nNumSpindleDwell_);
	for (int i = 0; i<nNumSpindleDwell_; i++) 
	{
		TRACE(_T("Spindle Value : %d\n"), nSpindleSpeedValues_[i]);
		TRACE(_T("Dwell Value : %d\n"), nDwellValues_[i]);
	}

	bComplete_ = TRUE;
}

BOOL pa::CPContinueRunInfo::update( char* gcode, int line_no )
{
	static int S_COMMAND_LINE = 0;
	static int G04_COMMAND_LINE = 0;
	char	szTemp[64];
	int		len = 0; //strlen( gcode );
	int		index = 0;

	int		nGCode;
	int		nMCode;
	int		nTCode;
	int		nSCode;
	int		nFCode;
	
	BOOL	isExist_G04 = FALSE;	// 현재 라인에 G04가 있으면 TRUE

	int		num_tools = 16;

	if( line_no == 0 ) {
		S_COMMAND_LINE = 0;
		G04_COMMAND_LINE = 0;
	}

	//////////////////////////////////////////////////////////////////////////
	// 좌표 변환 
// 	hTransform_.TRANSFORM( gcode, 255 );
//	hTransform_.TRANSFORM2( gcode, 255 );
	if( pTransform_->TRANSFORM2( gcode, 255 ) == FALSE ) {
		return FALSE;
	}
	len = strlen( gcode );
	//////////////////////////////////////////////////////////////////////////

	len = strlen( gcode );

	index = 0;
	memset( (void*)szTemp, 0, sizeof(char)*64 );

	for( int i = 0; i<len; i++ ) 
	{
		szTemp[index++] = gcode[i];

		if( gcode[i]==' ' || i>=len-1 ) 
		{
			szTemp[index] = NULL;
			switch( szTemp[0] )
			{
				// 위치 이동 명령 
			case 'x':
			case 'X':
				nPositionCoordinate_[AXIS_X] = nCoordinate_;
				fPosition_[AXIS_X] = (double)atof( szTemp+1 ); 
				break;
			case 'y':
			case 'Y':
				nPositionCoordinate_[AXIS_Y] = nCoordinate_;
				fPosition_[AXIS_Y] = (double)atof( szTemp+1 ); 
				break;
			case 'z':
			case 'Z':
				nPositionCoordinate_[AXIS_Z] = nCoordinate_;
				fPosition_[AXIS_Z] = (double)atof( szTemp+1 ); 
				break;
			case 'a':
			case 'A': 
				nPositionCoordinate_[AXIS_A] = nCoordinate_;
				fPosition_[AXIS_A] = (double)atof( szTemp+1 ); 
				break; 
			case 'b':
			case 'B':
				nPositionCoordinate_[AXIS_B] = nCoordinate_;
				fPosition_[AXIS_B] = (double)atof( szTemp+1 );
				break; 
				
				// G명령. G90/G91, G53-G59,  
			case 'g':
			case 'G':
				nGCode = (int)atoi( szTemp+1 ); 
				switch( nGCode )
				{
					// nSelectMovingVel
				case 0:  nMovingVel_ = 0; break;
				case 1:  nMovingVel_ = 1; break;
					// nSelectMovingMode
				case 90: nMovingMode_ = 90; break;
				case 91: nMovingMode_ = 91; break;
					// nSelectCoordinate
				case 53: nCoordinate_ = 53; break;
				case 54: nCoordinate_ = 54; break;
				case 55: nCoordinate_ = 55; break;
				case 56: nCoordinate_ = 56; break;
				case 57: nCoordinate_ = 57; break;
				case 58: nCoordinate_ = 58; break;
				case 59: nCoordinate_ = 59; break;
					// 2015.04.07 추가
					// G28일 경우, 모터 좌표계 이므로 
				case 28: 
					nCoordinate_ = 53; break;
					// G04
				case 4:
					isExist_G04 = TRUE;
					G04_COMMAND_LINE = line_no;
					break;
				}
				break;
				
				// M명령. M03/M04/M05, M28/M29
			case 'm':
			case 'M':
				nMCode = (int)atoi( szTemp+1 );
				switch( nMCode )
				{
					// Spindle On/Off
				case 3: nSpindle_ = 3; break;
				case 4: nSpindle_ = 4; break;
				case 5: 
					{
						nSpindle_ = 5; 
						for( int i = 0; i<100; i++ ) {
							nSpindleSpeedValues_[i] = nDwellValues_[i] = 0;
						}
						nNumSpindleDwell_ = 0;
					}
					break;
					// DustCollection On/Off
				case 28: nDustCollection_ = 28; break;
				case 29: nDustCollection_ = 29; break;
					// Tool 번호 
				case 140: 
				case 141:
				case 142:
				case 143:
				case 144:
				case 145:
				case 146:
				case 147: nToolNo_ = nMCode-140+1; break;
				case 148: nToolNo_ = 0; break;
				}
				break;

				// T명령
			case 't':
			case 'T':
				nTCode = (int)atoi( szTemp+1 );
				num_tools = pa::MODEL_INFO.GetNumTool();
				switch( nTCode )
				{
				case 1:
				case 2:
				case 3:
				case 4:
				case 5:
				case 6:
				case 7:
				case 8:
				case 9:
				case 10:
				case 11:
				case 13: 
				case 14: 
				case 15: 
				case 16: 					
					nToolNo_ = nTCode; break;
				}
				break;
// 				if (num_tools != -1)
// 				{
// 					if (nTCode <= num_tools)
// 					{
// 						nToolNo_ = nTCode;
// 					}
// 				}
// 				else 
// 				{
// 					// ERROR !
// 				}
// 				break;
				// S명령. S0000(Spindle 속도) 
			case 's':
			case 'S':
				nSCode = (int)atoi( szTemp+1 );
				nSpindleSpeed_ = nSCode;

				nSpindleSpeedValues_[nNumSpindleDwell_] = nSpindleSpeed_;
				nDwellValues_[nNumSpindleDwell_] = 0;
				nNumSpindleDwell_ += 1;
				S_COMMAND_LINE = line_no;
				break;
				
				// F명령. F0000(FeedRate 명령)
			case 'f':
			case 'F':
				nFCode = (int)atoi( szTemp+1 );
				nFeedRate_ = nFCode;
				break;

				//////////////////////////////////////////////////////////////////////////
				// PROFILE 명령
			case 'p':
			case 'P':
				{
					// profile 11
					char* p1 = strstr(szTemp, "PROFILE");
					char* p2 = strstr(szTemp, "profile");
					if( p1 || p2 ) {
					//	nProfileNo_ = (int)atoi( szTemp + 8 );
						nProfileNo_ = (int)atoi( gcode + 8 );
						return TRUE;	// 뒤 내용은 무시 
					}
					else {
						nTemp_P_Data = (int)atoi( szTemp + 1 );
						// TRACE(_T("Temp P Data : %d\n"), nTemp_P_Data);
						//if (isExist_G04 == TRUE) {
						//	isExist_G04 = FALSE;
						//	nDwellValues_[nNumSpindleDwell_-1] = nTemp_P_Data;
						//	nLastDwellValue_ = nTemp_P_Data;
						//}
					}
				}

				//////////////////////////////////////////////////////////////////////////
			}
			memset( (void*)szTemp, 0, sizeof(char)*64 );
			index = 0;
		} 
	}

	// G04 다음에 P명령이 올수 있기 때문에, 지연 처리 한다 
	// S명령 다음 3라인 이내에 G04가 올 경우에만 처리 한다 
	if( nNumSpindleDwell_>=1 && isExist_G04 == TRUE ) {
		isExist_G04 = FALSE;
		int nTemp = G04_COMMAND_LINE - S_COMMAND_LINE;
		if( nTemp > 0 && nTemp <= 3 ) {
			nDwellValues_[nNumSpindleDwell_-1] = nTemp_P_Data;
		}
	}

	return TRUE;
}

void pa::CPContinueRunInfo::update( std::vector<CString>& vtrstrParsingGCode )
{
	std::vector<CString>::iterator itr;
	int		nGCode;
	int		nMCode;
	int		nSCode;
	int		nFCode;

	for( itr = vtrstrParsingGCode.begin(); itr != vtrstrParsingGCode.end(); itr++ )
	{
		CString strGCode = (*itr);
		char *pGcode = (char*)(LPCTSTR)(strGCode);

		switch( pGcode[0] )
		{
			// 위치 이동 명령 
		case 'x':
		case 'X': 
			nPositionCoordinate_[AXIS_X] = nCoordinate_;
			fPosition_[AXIS_X] = (double)atof( pGcode+1 );
			break;
		case 'y':
		case 'Y':
			nPositionCoordinate_[AXIS_Y] = nCoordinate_;
			fPosition_[AXIS_Y] = (double)atof( pGcode+1 ); 
			break;
		case 'z':
		case 'Z':
			nPositionCoordinate_[AXIS_Z] = nCoordinate_;
			fPosition_[AXIS_Z] = (double)atof( pGcode+1 ); 
			break;
		case 'a':
		case 'A':
			nPositionCoordinate_[AXIS_A] = nCoordinate_;
			fPosition_[AXIS_A] = (double)atof( pGcode+1 ); 
			break; 
		case 'b':
		case 'B':
			nPositionCoordinate_[AXIS_B] = nCoordinate_;
			fPosition_[AXIS_B] = (double)atof( pGcode+1 ); 
			break; 

			// G명령. G90/G91, G53-G59,  
		case 'g':
		case 'G':
			nGCode = (int)atoi( pGcode+1 ); 
			switch( nGCode )
			{
				// nSelectMovingVel
			case 0:  nMovingVel_ = 0; break;
			case 1:  nMovingVel_ = 1; break;
				// nSelectMovingMode
			case 90: nMovingMode_ = 90; break;
			case 91: nMovingMode_ = 91; break;
				// nSelectCoordinate
			case 53: nCoordinate_ = 53; break;
			case 54: nCoordinate_ = 54; break;
			case 55: nCoordinate_ = 55; break;
			case 56: nCoordinate_ = 56; break;
			case 57: nCoordinate_ = 57; break;
			case 58: nCoordinate_ = 58; break;
			case 59: nCoordinate_ = 59; break;
				// 2015.04.07 추가
				// G28일 경우, 모터 좌표계 이므로 
			case 28: 
				nCoordinate_ = 53; break;
			}
			break;

			// M명령. M03/M04/M05, M28/M29
		case 'm':
		case 'M':
			nMCode = (int)atoi( pGcode+1 );
			switch( nMCode )
			{
				// Spindle On/Off
			case 3: nSpindle_ = 3; break;
			case 4: nSpindle_ = 4; break;
			case 5: nSpindle_ = 5; break;
				// DustCollection On/Off
			case 28: nDustCollection_ = 28; break;
			case 29: nDustCollection_ = 29; break;
				// Tool 번호 
			case 140: 
			case 141:
			case 142:
			case 143:
			case 144:
			case 145: 
			case 146:
			case 147: nToolNo_ = nMCode-140+1; break;
			}
			break;

			// S명령. S0000(Spindle 속도) 
		case 's':
		case 'S':
			nSCode = (int)atoi( pGcode+1 );
			nSpindleSpeed_ = nSCode;
			break;

			// F명령. F0000(FeedRate 명령)
		case 'f':
		case 'F':
			nFCode = (int)atoi( pGcode+1 );
			nFeedRate_ = nFCode;
			break;

			// PROFILE 명령
		case 'p':
		case 'P':
			{
				char* p1 = strstr(pGcode, "PROFILE");
				char* p2 = strstr(pGcode, "profile");
				if( p1 || p2 ) {
					nProfileNo_ = (int)atoi( pGcode + 8 );
				}
			}
			break;
		}		
	}
}
