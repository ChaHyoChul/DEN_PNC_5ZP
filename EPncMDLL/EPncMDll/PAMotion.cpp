#include "StdAfx.h"
#include "PAMotion.h"
#include "EPncMDLL.h"


//////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////
pa::CManualButtonOperationInfo::CManualButtonOperationInfo()
{

}

pa::CManualButtonOperationInfo::~CManualButtonOperationInfo()
{

}

void pa::CManualButtonOperationInfo::Load()
{
	CCEIniFile iniFile;
	CString strKeyName;
	int type; 
	int pointdata_no;
	int macro_no;
	double position[5] = {0.0, 0.0, 0.0, 0.0, 0.0};

	CString strPosition;
	CString strTemp;

	if (iniFile.Open(MANUAL_BUTTON_INFO_FILEPATH))
	{
		iniFile.GetValue(_T("Common"), _T("Num"), (int*)&nNum_);

		if (nNum_ > 6) 
		{
			nNum_ = 6;
		}

		for (int i = 0; i<nNum_; i++)
		{
			strKeyName.Format(_T("Button-%02d"), i+1);

			iniFile.GetValue(strKeyName, _T("Type"), (int*)&type);
			iniFile.GetValue(strKeyName, _T("PointDataNo"), (int*)&pointdata_no);
			iniFile.GetValue(strKeyName, _T("Macro"), (int*)&macro_no);
			iniFile.GetValue(strKeyName, _T("Position"), (CString*)&strPosition);

			// position 문자열을 double 배열로 변환 
			for (int j = 0; j<5; j++)
			{
				if (AfxExtractSubString(strTemp, strPosition, j, ','))
				{
					position[j] = 0.0;
					position[j] = (double)hcutil::ToDouble( (TCHAR*)(LPCTSTR)strTemp, FALSE );
				}
				else 
				{
					position[j] = 0.0;
				}
			}

			// 데이터 저장 
			oper_info_[i].type = type; 
			oper_info_[i].pointdata_no = pointdata_no;
			oper_info_[i].macro_no = macro_no; 
			for (int j = 0; j<5; j++)
			{
				oper_info_[i].position[j] = position[j];
			}
		}
	}
}

//////////////////////////////////////////////////////////////////////////
//
BOOL pa::CPAMotion::NOT_CHECK_STATUS = FALSE;
BOOL pa::CPAMotion::STREAM_MODE_ERROR = FALSE;

//////////////////////////////////////////////////////////////////////////

pa::CPAMotion::CPAMotion(void)
{
	InitializeCriticalSection( &hCS_ );

	hSockStream_	= INVALID_SOCKET;
	dwStreamTimeout_= 2000; //3000;

	barcodeComm.Initialize( BARCODE_PORT_NUM );

	hManualButtonOperInfo_.Load();
}

pa::CPAMotion::~CPAMotion(void)
{
	DeleteCriticalSection( &hCS_ );
}

// 1:RND_HALT
void pa::CPAMotion::HALT()
{
	PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RND_HALT );
	PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RND_HALT );
}

// 0:RND_RST
void pa::CPAMotion::RST()
{
	PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RND_RST );
	PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RND_RST, 30*1000 );
}

// 0:RND_INIT
void pa::CPAMotion::INIT()
{
	PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RND_INIT );
	PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RND_INIT );
}

// 0:RND_MODE
void pa::CPAMotion::MODE( CPAAsyncComm::EN_PA_RUNMODE hRunMode )
{
	char*	P_PA_RUNMODE[] = { "OFF", "AUTO", "STEP", "MDA" };

	PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RND_MODE, P_PA_RUNMODE[hRunMode] );
	PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RND_MODE );
}

// 0:RND_STREAM
void pa::CPAMotion::STREAM()
{
	PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RND_STREAM );
	PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RND_STREAM );
}

void pa::CPAMotion::PAUSE_MCODE_THREAD()
{
	PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RND_MCODE_THREAD_PAUSE );
	PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RND_MCODE_THREAD_PAUSE );
}

void pa::CPAMotion::RESUME_MCODE_THREAD()
{
	PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RND_MCODE_THREAD_RESUME );
	PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RND_MCODE_THREAD_RESUME );
}

// 1:RND_STOP
void pa::CPAMotion::STOP( int is_stream /*=0*/ )
{
	try 
	{
		if( is_stream == 0 ) 
		{
			PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_RND_STOP );
			PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_RND_STOP, 30000 ); //0 );
		}
		else 
		{
			PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_RND_STOP, "1" );
			PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_RND_STOP, 30000 ); //0 );
		}
	}
	catch( CPException& e ) 
	{
		throw e;
	}
}

// 1:RND_PAUSE
void pa::CPAMotion::PAUSE()
{
	try 
	{
		PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_RND_PAUSE );
		PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_RND_PAUSE, 120*1000 );
		TRACE( _T("void pa::CPAMotion::PAUSE()\n") );
	}
	catch( CPException& e ) 
	{
		throw e;
	}
}

// 0:RND_CONTINUE
void pa::CPAMotion::CONTINUE()
{
	try 
	{
		PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RND_CONTINUE );
		PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RND_CONTINUE );
		TRACE( _T("void pa::CPAMotion::CONTINUE()\n") );
	}
	catch( CPException& e ) 
	{
		throw e;
	}
}

// 1:RND_STATUS
void pa::CPAMotion::STATUS()
{
	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_RND_STATUS );
	PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_RND_STATUS, 5000 ); // 0 );	// 2017.05.20. 0으로 했을 경우, 응답이 없으면 무한 대기 한다 
																			// - 5초로 수정했을때 RND_STATUS[8]에서 timeout 에러가 발생해서 10초로 수정해 본다 
																			// - 10초로 수정했을때 RND_STATUS[8]에서 timeout 에러가 발생해서 30초로 수정해 본다 
																			// - 30초로 수정했을때 RND_STATUS[8]에서 timeout 에러가 발생해서 0초로 수정해 본다 
																			// - log 추가 후 다시 10초로 수정 
}

// 0:RND_MDA
pa::CPAAsyncComm::EN_COMMAND pa::CPAMotion::MDA( BOOL blocking, char* pCommand )
{
	PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RND_MDA, pCommand );

	if( blocking ) 
	{
		PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RND_MDA );
	}

	return CPAAsyncComm::CMD_RND_MDA;
}

// 0:RND_ATTACH
void pa::CPAMotion::ATTACH( int mode )
{
	char param[32];
	if( mode == 0 ) 
	{
		sprintf_s( param, 32, "0" );
	}
	else 
	{
		sprintf_s( param, 32, "", mode );
	}

	PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RND_ATTACH, param );
	PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RND_ATTACH );
}

// 0:RND_COMMAND => 사용 안함
pa::CPAAsyncComm::EN_COMMAND pa::CPAMotion::COMMAND( BOOL blocking, char* pcommand )
{
	PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RND_COMMAND, pcommand );

	if( blocking )
	{
		PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RND_COMMAND, 0 );
	}
	
	return CPAAsyncComm::CMD_RND_COMMAND;
}

// 0:RND_HOME
pa::CPAAsyncComm::EN_COMMAND pa::CPAMotion::HOME( BOOL blocking )
{
	PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RND_HOME );
	
	if( blocking ) 
	{
		// 2016.09.21. 
		//	4WA 장비가 INC 모터를 쓰는 관계로 Timeout 이 필요. 
		//	기존에는 INFINITE를 썼지만, 그럴 수 없어 시간을 크게 입력 (3분)
		// PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RND_HOME, 180*1000 );
		//	기존에는 INFINITE를 썼지만, 그럴 수 없어 시간을 크게 입력 (5분)
		PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RND_HOME, 300*1000 );
	}
	
	return CPAAsyncComm::CMD_RND_HOME;
}

// 0:RND_ORG
pa::CPAAsyncComm::EN_COMMAND pa::CPAMotion::ORG( BOOL blocking )
{
	PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RND_ORG );
	
	if( blocking )
	{
		PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RND_ORG );
	}
	
	return CPAAsyncComm::CMD_RND_ORG;
}

// 0:JOG 
//	> jog_mode : step / cont 
void pa::CPAMotion::JOG( EN_AXIS hAxis, BOOL bDir, BOOL bStep, double fStepDist )
{
	char param[64];

	if( !bStep ) 
	{
		// Continuous
		sprintf_s( param, 64, "%d,%d", (int)(hAxis+1), (bDir ? 1 : -1) );
		PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_JOG, param );
		PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_JOG );
	}
	else 
	{
		// Step 
		double fPos[pa::AXIS_NUM+1] = { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0 };	// AutoLoader 축 추가. C축 
		fPos[hAxis] = fStepDist * ( bDir ? 1.0 : -1.0 );
		switch( pa::MODEL_INFO.GetNumAxis() )
		{
		case 3:
			sprintf_s( param, 64, "%.3f,%.3f,%.3f", fPos[0], fPos[1], fPos[2] );
			break;
		case 4:
			sprintf_s( param, 64, "%.3f,%.3f,%.3f,%.3f", fPos[0], fPos[1], fPos[2], fPos[3] );
			break;
		case 5:
			if( PAutoLoader && PAutoLoader->IsUsingAutoLoader() ) {
				sprintf_s( param, 64, "%.3f,%.3f,%.3f,%.3f,%.3f,%.3f", fPos[0], fPos[1], fPos[2], fPos[3], fPos[4], fPos[5] );
			}
			else {
				sprintf_s( param, 64, "%.3f,%.3f,%.3f,%.3f,%.3f", fPos[0], fPos[1], fPos[2], fPos[3], fPos[4] );
			}
			break;
		default:
			return ;
		}
		PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RND_MMI, param );
		PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RND_MMI );
	}
}

void pa::CPAMotion::JSTOP()
{
	PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_JSTOP );
	PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_JSTOP );
}

// 0:Read Jog Speed 
void pa::CPAMotion::RJSS()
{
	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_RJSS );
	PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_RJSS );
}

// 0:Set Jog Speed
void pa::CPAMotion::WJSS( int jog_speed )
{
	char param[64];

	sprintf_s( param, 64, "%d", jog_speed );
	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_WJSS, param );
	PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_WJSS );
	//////////////////////////////////////////////////////////////////////////
	// 변수에 저장 
	PPAStatus->GetThreadState()->nJogSpeed_ = jog_speed;
	//////////////////////////////////////////////////////////////////////////
}

// 0:Get Coordinate Offset 
void pa::CPAMotion::RCFG( EN_COORDINATE hCoordNo )
{
	char param[64];

	sprintf_s( param, 64, "%d", 53+hCoordNo );
	CPAAsyncComm::H_TEMP_COORDINATE_NO = hCoordNo; 
	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_RCFG, param );
	PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_RCFG );
}

// 0:Set Coordinate Offset 
void pa::CPAMotion::WCFG( int coordno, double val[] )
{
	char param[128];

	sprintf_s( param, 128, "1,%d,%.3f,%.3f,%.3f,0.0,0.0,0.0,%.3f,%.3f", 53+coordno, val[0], val[1], val[2], val[3], val[4] );
	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_WCFG, param );
	PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_WCFG );
	//////////////////////////////////////////////////////////////////////////
	// 변수에 저장 
	for( int i = 0; i<pa::MODEL_INFO.GetNumAxis(); i++ ) {
		PConfig->pConfig_->fCoordOffset[coordno][i] = val[i];
	}
	//////////////////////////////////////////////////////////////////////////
}

// 0:Get Teaching Point 
void pa::CPAMotion::RTCP( EN_TEACHING_POINT hTeachingPoint )
{
	// dont read ready positions
	if( hTeachingPoint == TEACHING_POINT_READYPOS || hTeachingPoint == TEACHING_POINT_READYPOS2 || hTeachingPoint == TEACHING_POINT_READYPOS3 || hTeachingPoint == TEACHING_POINT_READYPOS4 )
	{
		return;
	}

	char param[32];
	int  tp_no = N_TEACHING_POINT_NO[(int)hTeachingPoint];

	sprintf_s( param, 32, "%d", tp_no );

	CPAAsyncComm::H_TEMP_TEACHING_POINT_NO = hTeachingPoint;
	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_RTCP, param );
	PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_RTCP );
}

// 0:Set Teaching Point 
void pa::CPAMotion::WTCP(EN_TEACHING_POINT hTeachingPoint)
{
	if( hTeachingPoint == TEACHING_POINT_READYPOS || hTeachingPoint == TEACHING_POINT_READYPOS2 || hTeachingPoint == TEACHING_POINT_READYPOS3 || hTeachingPoint == TEACHING_POINT_READYPOS4 )
	{
		// 파일에 저장한다 // save to the SD card file
		TCHAR*		pFilePath =  _T("\\SD Card\\EPnc\\Config\\TeachingPoint.ini");
		CString		strAxisName[] = { _T("_X"), _T("_Y"), _T("_Z"), _T("_A"), _T("_B") }; 
		CCEIniFile	hIniFile;
		CString		strValueName;

		if( hIniFile.Open( pFilePath ) ) {
			for( int j = 0; j<pa::AXIS_NUM; j++ ) {
				strValueName = pa::STR_TEACHING_POINT[hTeachingPoint] + strAxisName[j];
				hIniFile.SetValue( _T("TeachingPoint"), strValueName, (double)(pa::PConfig->pConfig_->fTeachingPoint[hTeachingPoint][j]) );
			}
			hIniFile.Close();
		}
	}
	else
	{
		// send the point XYZ to the controller, set AB to 0
		char param[256];
		double * val = PConfig->pConfig_->fTeachingPoint[hTeachingPoint];
		sprintf_s( param, 256, "%d,%.3f,%.3f,%.3f,0.0,0.0", N_TEACHING_POINT_NO[(int)hTeachingPoint], val[0], val[1], val[2] );
		PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_WTCP, param );
		PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_WTCP );		
	}
}

// 0:Get Z-Offset 
void pa::CPAMotion::RZOO()
{
	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_RZOO );
	PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_RZOO );
}

// 0:Set Z-Offset 
void pa::CPAMotion::WZOO( double z_offset )
{
	char param[64];

	sprintf_s( param, 64, "%.3f", z_offset );
	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_WZOO, param );
	PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_WZOO );
	//////////////////////////////////////////////////////////////////////////
	// 변수에 저장 
	PConfig->pConfig_->fOptionData[OPTION_ZAXIS_ORIGIN_OFFSET] = z_offset;
	//////////////////////////////////////////////////////////////////////////
}

// 0:Get Tool Sensing High Speed 
void pa::CPAMotion::RTHS()
{
	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_RTHS );
	PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_RTHS );
}

// 0:Set Tool Sensing High Speed 
void pa::CPAMotion::WTHS( int high_speed )
{
	char param[64];

	sprintf_s( param, 64, "%d", high_speed );
	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_WTHS, param );
	PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_WTHS );
	//////////////////////////////////////////////////////////////////////////
	// 변수에 저장 
	PConfig->pConfig_->fOptionData[OPTION_TOOL_SENSING_HIGHSPEED] = high_speed;
	//////////////////////////////////////////////////////////////////////////
}

// 0:Get Tool Sensing Low Speed
void pa::CPAMotion::RTLS()
{
	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_RTLS );
	PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_RTLS );
}

// 0:Set Tool Sensing Low Speed 
void pa::CPAMotion::WTLS( int low_speed )
{
	char param[64];

	sprintf_s( param, 64, "%d", low_speed );
	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_WTLS, param );
	PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_WTLS );
	//////////////////////////////////////////////////////////////////////////
	// 변수에 저장 
	PConfig->pConfig_->fOptionData[OPTION_TOOL_SENSING_LOWSPEED] = low_speed;
	//////////////////////////////////////////////////////////////////////////
}

// 0:Output Signal 
void pa::CPAMotion::IOT( int bit, int signal )
{
	char param[64];

	bit = pa::SPAStatus::OUTPUT_BIT_NO[bit];

	sprintf_s( param, 64, "%d,%d", bit, signal );
	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_IOT, param );
	PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_IOT, 3000 );
}

// 1:RND_STATE 
void pa::CPAMotion::RND_STATE()
{
	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_RND_STATE );
	PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_RND_STATE, 5000 ); // 0 );		// 2017.05.20. 0으로 했을 경우, 응답이 없으면 무한 대기 한다  0 );
																			// - 5초로 수정했을때 RND_STATUS[8]에서 timeout 에러가 발생해서 10초로 수정해 본다 
																			// - 10초로 수정했을때 RND_STATUS[8]에서 timeout 에러가 발생해서 30초로 수정해 본다 
																			// - 30초로 수정했을때 RND_STATUS[8]에서 timeout 에러가 발생해서 0초로 수정해 본다 
																			// - log 수정 후 10초로 변경 
}

// 1:RND_AES
void pa::CPAMotion::RND_AES()
{
	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_RND_AES );
	PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_RND_AES );
}

// 1:RND_ASS
void pa::CPAMotion::RND_ASS()
{
	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_RND_ASS );
	PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_RND_ASS );
}

// 0:RND_MMA
pa::CPAAsyncComm::EN_COMMAND pa::CPAMotion::RND_MMA( BOOL blocking, double position[] )
{
	char param[128];

	sprintf_s( param, 128, "%.3f,%.3f,%.3f,%.3f,%.3f", position[0], position[1], position[2], position[3], position[4] );
	PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RND_MMA, param );
	if( blocking )
	{
		PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RND_MMA );
	}

	return CPAAsyncComm::CMD_RND_MMA;
}

// 0:RND_MMI
pa::CPAAsyncComm::EN_COMMAND pa::CPAMotion::RND_MMI( BOOL blocking, double position[] )
{
	char param[128];

	sprintf_s( param, 128, "%.3f,%.3f,%.3f,%.3f,%.3f", position[0], position[1], position[2], position[3], position[4] );
	PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RND_MMI, param );
	if( blocking )
	{
		PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RND_MMI );
	}

	return CPAAsyncComm::CMD_RND_MMI;
}

// 0:DO_MEASURE
pa::CPAAsyncComm::EN_COMMAND pa::CPAMotion::DO_MEASURE( 
	BOOL blocking, pa::EN_AXIS hAxis, 
	double in_pitch, double out_pitch, int speed_for_measure_pos, int measure_count, 
	double f1st_max_distance, double f2st_measure_offset )
{
	char	param[256];
	int		no_axis = (int)hAxis + 1;

	sprintf_s( param, 256, "%d,%.3f,%.3f,%d,%d,%.3f,%.3f", no_axis, in_pitch, out_pitch, speed_for_measure_pos, measure_count, f1st_max_distance, f2st_measure_offset );
	PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RND_DO_MEASURE, param );
	if( blocking )
	{
		PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RND_DO_MEASURE );
	}

	CString strDbg;
	strDbg.Format( _T("%d SEND : DO_MEASURE\n"), GetTickCount() );
	TRACE( strDbg );

	CString strLog;
	strLog.Format( _T("do_measure : %d,%.3f,%.3f,%d,%d,%.3f,%.3f"), 
		no_axis, in_pitch, out_pitch, speed_for_measure_pos, measure_count, f1st_max_distance, f2st_measure_offset );
	PThread->writeLog_AutoCal( strLog, TRUE );

	return CPAAsyncComm::CMD_RND_DO_MEASURE;
}

// 0:GET_MEASURE_RESULT
//	> 결과 데이터는 Receive 함수에서 저장한다 
//	> SThreadState::fTempMeasureResult  
void pa::CPAMotion::GET_MEASURE_RESULT()
{
	CPAAsyncComm::F_TEMP_MEASURE_RESULT = 0.0;	// 초기화 

	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_RND_GET_MEASURE_RESULT );
	PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_RND_GET_MEASURE_RESULT );

	CString strLog;
	strLog.Format( _T("measure result : %.5f"), CPAAsyncComm::F_TEMP_MEASURE_RESULT );
	PThread->writeLog_AutoCal( strLog, TRUE );
}

// Get Tool Sensing Margin
void pa::CPAMotion::RTMG()
{
	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_RTMG );
	PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_RTMG );
}

// Set Tool Sensing Margin
void pa::CPAMotion::WTMG( double fval )
{
	char param[64];

	sprintf_s( param, 64, "%.3f", fval );
	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_WTMG, param );
	PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_WTMG );
	//////////////////////////////////////////////////////////////////////////
	// 변수에 저장 
	PConfig->pConfig_->fOptionData[OPTION_TOOL_SENSING_MARGIN] = fval;
	//////////////////////////////////////////////////////////////////////////
}

// Get S/W Limit+ 
void pa::CPAMotion::RMAXL()
{
	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_RMAXL );
	PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_RMAXL );
}

// Set Soft-Limit 
void pa::CPAMotion::WMAXL( int axis, double fmax, double fmin )
{
	char param[256];

	sprintf_s( param, 256, "%d,%.3f,%.3f", axis, fmax, fmin );

	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_WMAXL, param );
	PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_WMAXL, 10000 ); // 0 );
}

// Get S/W Limit-
void pa::CPAMotion::RMINL()
{
	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_RMINL );
	PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_RMINL );
}

void pa::CPAMotion::RENABLE()
{
	PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RENABLE );
	PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RENABLE, 30000 ); //0 );
}

void pa::CPAMotion::RDISABLE()
{
	PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RDISABLE );
	PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RDISABLE, 30000 ); //0 );
}

void pa::CPAMotion::S_INIT()
{
	PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RND_S_INIT );
	PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RND_S_INIT );
}

//
void pa::CPAMotion::M140()
{

}

void pa::CPAMotion::M141()
{

}

void pa::CPAMotion::M142()
{

}

void pa::CPAMotion::M143()
{

}

void pa::CPAMotion::M144()
{

}

void pa::CPAMotion::M145()
{

}

void pa::CPAMotion::M146()
{

}

void pa::CPAMotion::M147()
{

}

void pa::CPAMotion::toolReturn_148()
{
	SendMotionCommand( CPAAsyncComm::CMD_RND_M148, FALSE );
}

// Spindle Stop
void pa::CPAMotion::M05()
{
	PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RND_M05 );
	PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RND_M05 );
}

// 집진기/물펌프 Stop
void pa::CPAMotion::M29()
{
	PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RND_M29 );
	PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RND_M29 );
}

//
void pa::CPAMotion::RND_SUHO()
{
	PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RND_SUHO );
	PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RND_SUHO );
}

//
void pa::CPAMotion::RND_SABHO()
{
	PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RND_SABHO );
	PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RND_SABHO );
}

// 
void pa::CPAMotion::VER()
{
	PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_VER );
	PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_VER );
}

//
void pa::CPAMotion::RND_STIN( int tool_no, double tool_length, int tool_length_update_flag )
{
	char	param[64];

	sprintf_s( param, 64, "%d,%.5f,%d", tool_no, tool_length, tool_length_update_flag );

	PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RND_STIN, param );
	PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RND_STIN );
}

//
void pa::CPAMotion::WDSSZ( double disk_thiness )
{
	char	param[32];

	sprintf_s( param, 32, "%.3f", disk_thiness );

	PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_WDSSZ, param );
	PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_WDSSZ );
}

//
void pa::CPAMotion::SORZ( BOOL blocking )
{
	PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_SORZ );

	if( blocking )
	{
		PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_SORZ, 30000 );	// 30초 
	}
}

//////////////////////////////////////////////////////////////////////////
// 동작이 완료면 TRUE
BOOL pa::CPAMotion::MotionDone( CPAAsyncComm::EN_COMMAND hCommand, BOOL isMotorStop )
{
	BOOL bRet = TRUE;

	bRet = PPAAsyncComm[0]->IsComplete(hCommand);		// !B_IS_RUNNING_COMPLETE[hCommand]; SEND : TRUE, RECV : FALSE

	return bRet;
}

// 모터 Stop 일 때, TRUE
BOOL pa::CPAMotion::IsMotorStop()
{
	BOOL bRet = (pa::PPAStatus->GetPAStatus()->nMotorMovingFlag == 0) ? TRUE : FALSE;

	return bRet;
}

BOOL pa::CPAMotion::IsMotorStopAutoloader()
{
	BOOL bRet = (pa::PPAStatus->GetPAStatus()->nMotorMovingFlagAutoloader == 0) ? TRUE : FALSE;

	return bRet;
}

//////////////////////////////////////////////////////////////////////////
// 비상 정지 
void pa::CPAMotion::EMO( EN_PNC_ERR hErrCode )
{
	CString strDbg;

	//////////////////////////////////////////////////////////////////////////
	// RST 명령이 실행중이면 리턴 한다 
	if (PPAStatus->GetPAStatus()->B_IS_RUNNING_COMPLETE[CPAAsyncComm::CMD_RND_RST] == TRUE)
	{
		return ;
	}
	//////////////////////////////////////////////////////////////////////////

	if( PPAStatus->GetThreadState()->hRunMode == pa::RUNMODE_RUN ) 
	{
		int nCurrNCFileIndex = PNCFileMgr->GetCurrentWorkNCFileIndex();
		int nTempLineNo = 0;
		if( nCurrNCFileIndex != -1 ) {
			// 현재 라인번호 저장 
			nTempLineNo = PPAStatus->GetThreadState()->nCurrentNCCodeStepNo;
			//			PPAStatus->SetNCFileMachiningLine( PPAStatus->GetThreadState()->nCurrentNCCodeStepNo, FALSE );			
			//			PPAStatus->SetNCFileState( NCFILE_STATE_ERROR, TRUE );
			pa::PThread->SET_ERROR_LINENO( nTempLineNo );
		}
		//////////////////////////////////////////////////////////////////////////
		// 아래 Halt가 들어가면, 가공중 툴-체인지에서 멈추지만,
		// 일반 가공 코드에서는 멈추지 않는다 
		// 		HALT();
		// 		Sleep(10);

		//////////////////////////////////////////////////////////////////////////
		// 2017.08.23 제하고, Flag를 사용한다 
		/*
		StopStreamMode();	// 들어가야 할 듯...
		*/
		pa::PThread->bIsEMOError_ = TRUE;
		//////////////////////////////////////////////////////////////////////////

		STOP( 1 );
		Sleep( 50 );

		STOP( 1 );
		Sleep( 50 );
	}
	else
	{
		STOP();
		Sleep( 50 );

		STOP();
		Sleep( 50 );
	}

	//////////////////////////////////////////////////////////////////////////
	// Servo-Off 
	RDISABLE();	
	//////////////////////////////////////////////////////////////////////////

	throw CPException( pa::ERR_PNC, hErrCode, _T("") );
}

// 제어기 에러 리셋 
void pa::CPAMotion::ErrorReset()
{
	CString strLog;

	ASSERT( PPAAsyncComm[0] );
	ASSERT( PPAAsyncComm[1] );

	int nRetryCount = 0;

	DWORD dwTime = GetTickCount();

	if( PPAAsyncComm[0]->GetConnectState() == pa::CONNECT_STATUS_NOT )
	{
		PPAAsyncComm[0]->Connect( theApp.szIpAddr, theApp.nPortNo1 );
		Sleep( 5000 );
		while( TRUE )
		{
			hcsock::ISocket::EN_CONNECT_STATE conn_status = PPAAsyncComm[0]->GetConnectState();

			//////////////////////////////////////////////////////////////////////////
			// Timeout Checking : 60초 안에 연결되지 않으면, 에러 처리 한다 
			if( (GetTickCount() - dwTime) > 60*1000 )
			{
				// AfxMessageBox( _T("connect fail(1). power off !!!"), MB_OK|MB_ICONERROR );
				return ;
			}
			//////////////////////////////////////////////////////////////////////////

			// 연결 될때까지 대기
			if( conn_status == hcsock::ISocket::CONNECTED ) 
			{
				break;
			}
			else if( conn_status == hcsock::ISocket::PENDING_CONNECT ) 
			{
				;	
			}
			else if( conn_status == hcsock::ISocket::NOT_CONNECT ) 
			{
				// 다시 연결 시도 
				PPAAsyncComm[0]->Connect( theApp.szIpAddr, theApp.nPortNo1 );
				// 5초 대기 
				Sleep( 5000 );	
			}
		}
	}

	dwTime = GetTickCount();
	if( PPAAsyncComm[1]->GetConnectState() == pa::CONNECT_STATUS_NOT )
	{
		PPAAsyncComm[1]->Connect( theApp.szIpAddr, theApp.nPortNo2 );
		Sleep( 5000 );
		while( TRUE )
		{
			hcsock::ISocket::EN_CONNECT_STATE conn_status = PPAAsyncComm[1]->GetConnectState();

			//////////////////////////////////////////////////////////////////////////
			// Timeout Checking : 60초 안에 연결되지 않으면, 에러 처리 한다 
			if( (GetTickCount() - dwTime) > 60*1000 )
			{
				// AfxMessageBox( _T("connect fail(2). power off !!!"), MB_OK|MB_ICONERROR );
				return ;
			}
			//////////////////////////////////////////////////////////////////////////

			// 연결 될때까지 대기
			if( conn_status == hcsock::ISocket::CONNECTED ) 
			{
				break;
			}
			else if( conn_status == hcsock::ISocket::PENDING_CONNECT ) 
			{
				;	
			}
			else if( conn_status == hcsock::ISocket::NOT_CONNECT ) 
			{
				// 다시 연결 시도 
				PPAAsyncComm[1]->Connect( theApp.szIpAddr, theApp.nPortNo2 );
				// 5초 대기 
				Sleep( 5000 );	
			}
		}
	}

	dwTime = GetTickCount();
	if( PPAAsyncComm[2]->GetConnectState() == pa::CONNECT_STATUS_NOT )
	{
		PPAAsyncComm[2]->Connect( theApp.szIpAddr, theApp.nPortNo2 );
		Sleep( 5000 );
		while( TRUE )
		{
			hcsock::ISocket::EN_CONNECT_STATE conn_status = PPAAsyncComm[2]->GetConnectState();

			//////////////////////////////////////////////////////////////////////////
			// Timeout Checking : 60초 안에 연결되지 않으면, 에러 처리 한다 
			if( (GetTickCount() - dwTime) > 60*1000 )
			{
				// AfxMessageBox( _T("connect fail(2). power off !!!"), MB_OK|MB_ICONERROR );
				return ;
			}
			//////////////////////////////////////////////////////////////////////////

			// 연결 될때까지 대기
			if( conn_status == hcsock::ISocket::CONNECTED ) 
			{
				break;
			}
			else if( conn_status == hcsock::ISocket::PENDING_CONNECT ) 
			{
				;	
			}
			else if( conn_status == hcsock::ISocket::NOT_CONNECT ) 
			{
				// 다시 연결 시도 
				PPAAsyncComm[2]->Connect( theApp.szIpAddr, 10200 );
				// 5초 대기 
				Sleep( 5000 );	
			}
		}
	}

	if( pa::IS_SUCCESS_FIRST_CONNECT == FALSE )
	{
		//////////////////////////////////////////////////////////////////////////
		// 처음 연결이 안되었으므로, 초기화를 한다 
		pa::IS_SUCCESS_FIRST_CONNECT = TRUE;
		
		PThread->change_external_button_led( pa::RUNMODE_ERROR ); 
	}
	//////////////////////////////////////////////////////////////////////////

	if( PPAStatus->GetPAStatus()->nSpindle_Board_Status != 1 ) {
		S_INIT();
	}

	if( pa::CPAMotion::STREAM_MODE_ERROR == TRUE )
	{
		pa::CPAMotion::STREAM_MODE_ERROR = FALSE;
		RST();
		Sleep(100);
		STOP(1);
	}

	RST();
	Sleep(100);
	STOP();

	PPAAsyncComm[0]->Reset();
	PPAAsyncComm[1]->Reset();
	PPAAsyncComm[2]->Reset();

	PThread->changeRunMode( RUNMODE_STOP, TRUE );
}

// Tool Clamp/Unclamp
void pa::CPAMotion::ToolClamp( EN_STATE hState )
{
	int	nSignal = 0;

	switch( hState )
	{
	case CLAMP:		nSignal = 0; break;
	case UNCLAMP:	nSignal = 1; break;
	default:
		ASSERT( FALSE );
		return ;
	}
	IOT( pa::OUT20040_ToolClamp, nSignal );
}

// Block Clamp/Unclamp
void pa::CPAMotion::BlockClamp( EN_STATE hState )
{
	switch( hState )
	{
	case CLAMP: 
	default:
		PPAAsyncComm[0]->SendCommand( (CPAAsyncComm::EN_COMMAND)CPAAsyncComm::CMD_M912 );
		PPAAsyncComm[0]->Wait((CPAAsyncComm::EN_COMMAND)CPAAsyncComm::CMD_M912);
		break;
	case UNCLAMP:
		PPAAsyncComm[0]->SendCommand( (CPAAsyncComm::EN_COMMAND)CPAAsyncComm::CMD_M913 );
		PPAAsyncComm[0]->Wait((CPAAsyncComm::EN_COMMAND)CPAAsyncComm::CMD_M913);
		break;
	}
}

// Door Open/Close
void pa::CPAMotion::ATCDoor( EN_STATE hState )
{
	int nSignal = 0;

	switch( hState )
	{
	case OPEN:	nSignal = 1; break;
	case CLOSE:	nSignal = 0; break;
	default: 
		ASSERT( FALSE );
		return ;
	}

	if( pa::MODEL_INFO.IsUsingATCDoor() )
	{
		if( nSignal == 0 ) 
		{
			MDA( TRUE, "M702" );	// Close
		}
		else
		{
			MDA( TRUE, "M701" );	// Open
		}
	}
}

// 2016.12.19
//	5Z, 4W(A/S)에서도 동작할 수 있도록 
//	M28/M29 매크로 사용으로 수정 한다 
void pa::CPAMotion::ClearRoom( BOOL bOn )
{
	if( bOn )
	{
		if( pa::MODEL_INFO.IsUsingCleanRoomSol() ) 
		{
			// DS200-5Z일 경우,
			IOT(pa::OUT20041_, 1);
		}
		Sleep( 500 );
		// M28
		MDA( TRUE, "MM28"); //	"M28" ); => 2018.07.06. 매뉴얼로 M28명령을 보낼때는 MM28을 사용한다 
	}
	else 
	{
		// M29 
		MDA( TRUE, "M29" );
		Sleep( 500 );
		if( pa::MODEL_INFO.IsUsingCleanRoomSol() ) 
		{
			// DS200-5Z일 경우,
			IOT( pa::OUT20041_, 0 );
		}
	}
}

//////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////

void pa::CPAMotion::SendCommand( char* command, char* response, int len, DWORD dwTimeout  )
{
#ifdef _USE_PA_
	char*	pcmd = NULL;
	char*	pdata= NULL;
	int		command_index = 0;

	for( int i = 0; i<CPAAsyncComm::CMD_NUM; i++ )
	{
		pcmd = strstr( command, CPAAsyncComm::STR_COMMAND[i] );
		if( pcmd ) {
			command_index = i;
			break;
		}
	}
 	if( pcmd == NULL ) {
		sprintf_s( response, len, "command is not exist !" );
		return ;
	}
	else
	{
		pdata = strstr( command, " " );
		if( pdata ) {
			pdata += 1;	// skip white space 
		}
	}

	if( pdata ) {
		PPAAsyncComm[0]->SendCommand( (CPAAsyncComm::EN_COMMAND)command_index, pdata );
	} else {
		PPAAsyncComm[0]->SendCommand( (CPAAsyncComm::EN_COMMAND)command_index );
	}
	PPAAsyncComm[0]->Wait( (CPAAsyncComm::EN_COMMAND)command_index, dwTimeout );
	
	// 응답 데이터 저장 
	if( response )
	{
		char* p = PPAAsyncComm[0]->GetResponse();
		sprintf_s( response, len, "%s", PPAAsyncComm[0]->GetResponse() );	// 연결이 없는 경우, 이곳에서 다운됨 
	}
#endif 
}

void pa::CPAMotion::SendMDACommand( char* mda_command )
{
#ifdef _USE_PA_
	MDA( FALSE, mda_command );
#endif 
}

//////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////

void pa::CPAMotion::UploadSoftLimit()
{
	RMAXL();
	RMINL();
}

void pa::CPAMotion::DownloadSoftLimit()
{
	double	ftemp[20][2];
	int		nNumAxis = 6; //pa::MODEL_INFO.GetNumAxis();

	NOT_CHECK_STATUS = TRUE;

	Sleep( 3000 );

	try 
	{
		RDISABLE();
	}
	catch( CPException& e ) {

	}

	for( int i = 0; i<nNumAxis; i++ ) 
	{
		int		axis = i+1;
		double	fTempMax = PPAStatus->GetThreadState()->fSoftLimit_[i][0];
		double	fTempMin = PPAStatus->GetThreadState()->fSoftLimit_[i][1];
		WMAXL( axis, fTempMax, fTempMin );
		Sleep( 100 );
	}

	Sleep( 1000 );

	RENABLE();

	Sleep( 3000 );

	NOT_CHECK_STATUS = FALSE;
}

//////////////////////////////////////////////////////////////////////////
// Z up
// AB 수평 
// XY 이동 
// AB 이동 
void pa::CPAMotion::MoveReadyPos()
{
	double x = PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_READYPOS][pa::AXIS_X];
	double y = PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_READYPOS][pa::AXIS_Y];
	double z = 0.0;
	double a = PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_READYPOS][pa::AXIS_A];
	double b = PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_READYPOS][pa::AXIS_B];

	doMovePosition(x, y, z, a, b);
}

// 메인 화면의 매뉴얼 버튼 기능 구현 
void pa::CPAMotion::MoveManualButton(int id)
{
	switch (hManualButtonOperInfo_.oper_info_[id].type)
	{
	case 0: 
		// Point Data 
		{
			int pd_no = hManualButtonOperInfo_.oper_info_[id].pointdata_no;
			double x = PConfig->pConfig_->fTeachingPoint[pd_no][pa::AXIS_X];
			double y = PConfig->pConfig_->fTeachingPoint[pd_no][pa::AXIS_Y];
			double z = 0.0;
			double a = PConfig->pConfig_->fTeachingPoint[pd_no][pa::AXIS_A];
			double b = PConfig->pConfig_->fTeachingPoint[pd_no][pa::AXIS_B];
			doMovePosition(x, y, z, a, b);
		}
		break; 

	case 1: 
		// Macro 
		doMoveMacro(hManualButtonOperInfo_.oper_info_[id].macro_no);
		break; 

	case 2:
		// Position
		doMovePosition(
			hManualButtonOperInfo_.oper_info_[id].position[0], 
			hManualButtonOperInfo_.oper_info_[id].position[1], 
			hManualButtonOperInfo_.oper_info_[id].position[2], 
			hManualButtonOperInfo_.oper_info_[id].position[3], 
			hManualButtonOperInfo_.oper_info_[id].position[4]
		);
		break;
	}	
}

void pa::CPAMotion::doMoveMacro(int macro_no)
{
	char szCmd[64];

	memset((void*)szCmd, 0, 64);
	sprintf_s(szCmd, 63, "M%d", macro_no);

	SendMDACommand(szCmd);
}

void pa::CPAMotion::doMovePosition(double x, double y, double z, double a, double b)
{
	char szCommand[256];
	double fAPos;
	double fBPos;
	BOOL bMoveAB  = pa::MODEL_INFO.IsUsingABMoveWhenReadyPosMove() == 0 ? FALSE : TRUE;	// 4WAS만 FALSE
	CString strLog;

	strLog.Format(_T("CPAMotion::doMovePosition(%.3f, %.3f, %.3f, %.3f, %.3f"), x, y, z, a, b);
	P_LOG->WriteLog(CLog::TYPE_OPER, 0, strLog);

	int fTempPosA = (int)(PPAStatus->GetPAStatus()->fPosition[pa::AXIS_A] + 0.5) % 360;
	int fTempPosB = (int)(PPAStatus->GetPAStatus()->fPosition[pa::AXIS_B] + 0.5) % 360;

	if( fTempPosA < 90 && fTempPosA > -90 ) {
		fAPos = 0.0;
	}
	else if( fTempPosA >= 90 ) {
		fAPos = 180.0;
	}
	else {
		// a <= -90 
		fAPos = -180.0;
	}

	strLog.Format(_T("TempA, TempB = %d, %d"), fTempPosA, fTempPosB);
	P_LOG->WriteLog(CLog::TYPE_OPER, 0, strLog);

// 	if( fTempPosB < 90 && fTempPosB > -90 ) {
// 		fBPos = 0.0;
// 	}
// 	else if( fTempPosB >= 90 ) {
// 		fBPos = 180.0;
// 	}
// 	else {
// 		fBPos = -180.0;
// 	}
	fBPos = 0.0;

	//////////////////////////////////////////////////////////////////////////
	// ZUp & AB 수평 
	sprintf_s( szCommand, 256, "G00 G90 G53 X%.3f Y%.3f Z%.3f A%.3f B%.3f",
		PPAStatus->GetPAStatus()->fPosition[pa::AXIS_X],
		PPAStatus->GetPAStatus()->fPosition[pa::AXIS_Y],
		0.0,
		PPAStatus->GetPAStatus()->fPosition[pa::AXIS_A],
		PPAStatus->GetPAStatus()->fPosition[pa::AXIS_B]);

	strLog = hcutil::ASCII_TO_CSTRING(szCommand);
	P_LOG->WriteLog(CLog::TYPE_OPER, 0, strLog);

	MDA( FALSE, szCommand );
	Sleep(500);
	PPAAsyncComm[0]->Wait( pa::CPAAsyncComm::CMD_RND_MDA, 10000 ); //0 );
	Sleep(100);

	//////////////////////////////////////////////////////////////////////////
	// Block Clamp
	strLog.Format(_T("Block Clamp"));
	P_LOG->WriteLog(CLog::TYPE_OPER, 0, strLog);

	PPAAsyncComm[0]->SendCommand( (CPAAsyncComm::EN_COMMAND)CPAAsyncComm::CMD_M912 );
	Sleep(500);
	PPAAsyncComm[0]->Wait((CPAAsyncComm::EN_COMMAND)CPAAsyncComm::CMD_M912);
	Sleep(100);

	//////////////////////////////////////////////////////////////////////////
	// AB 수평 
	sprintf_s( szCommand, 256, "G00 G90 G53 A%.3f B %.3f",
		PPAStatus->GetPAStatus()->fPosition[pa::AXIS_A],
		PPAStatus->GetPAStatus()->fPosition[pa::AXIS_B] );

	strLog = hcutil::ASCII_TO_CSTRING(szCommand);
	P_LOG->WriteLog(CLog::TYPE_OPER, 0, strLog);

	MDA( FALSE, szCommand );
	Sleep(500);
	PPAAsyncComm[0]->Wait( pa::CPAAsyncComm::CMD_RND_MDA, 10000 ); //0 );
	Sleep(100);

	if( bMoveAB == TRUE )
	{
		//////////////////////////////////////////////////////////////////////////
		// A축 수평 
		sprintf_s( szCommand, 256, "G00 G90 G53 X%.3f Y%.3f Z%.3f A%.3f B %.3f",
			PPAStatus->GetPAStatus()->fPosition[pa::AXIS_X],
			PPAStatus->GetPAStatus()->fPosition[pa::AXIS_Y],
			0.0,
			fAPos,
			PPAStatus->GetPAStatus()->fPosition[pa::AXIS_B] );

		strLog = hcutil::ASCII_TO_CSTRING(szCommand);
		P_LOG->WriteLog(CLog::TYPE_OPER, 0, strLog);

		MDA( FALSE, szCommand );
		Sleep(500);
		PPAAsyncComm[0]->Wait( pa::CPAAsyncComm::CMD_RND_MDA, 10000 ); //0 );
		Sleep(100);

		//////////////////////////////////////////////////////////////////////////
		// B축 수평 
		sprintf_s( szCommand, 256, "G00 G90 G53 X%.3f Y%.3f Z%.3f A%.3f B %.3f",
			PPAStatus->GetPAStatus()->fPosition[pa::AXIS_X],
			PPAStatus->GetPAStatus()->fPosition[pa::AXIS_Y],
			0.0,
			fAPos,
			fBPos );

		strLog = hcutil::ASCII_TO_CSTRING(szCommand);
		P_LOG->WriteLog(CLog::TYPE_OPER, 0, strLog);

		MDA( FALSE, szCommand );
		Sleep(500);
		PPAAsyncComm[0]->Wait( pa::CPAAsyncComm::CMD_RND_MDA, 10000 ); //0 );
		Sleep(100);
	}

	//////////////////////////////////////////////////////////////////////////
	// XY 이동 
	sprintf_s( szCommand, 256, "G00 G90 G53 X%.3f Y%.3f Z%.3f",x, y, 0.0);
	strLog = hcutil::ASCII_TO_CSTRING(szCommand);
	P_LOG->WriteLog(CLog::TYPE_OPER, 0, strLog);

	MDA( FALSE, szCommand );
	Sleep(500);
	PPAAsyncComm[0]->Wait( pa::CPAAsyncComm::CMD_RND_MDA, 10000 ); //0 );
	Sleep(100);

	if( bMoveAB == TRUE )
	{
		//////////////////////////////////////////////////////////////////////////
		// AB 이동 
		sprintf_s( szCommand, 256, "G00 G90 G53 A%.3f B%.3f", a, b);
		strLog = hcutil::ASCII_TO_CSTRING(szCommand);
		P_LOG->WriteLog(CLog::TYPE_OPER, 0, strLog);

		MDA( FALSE, szCommand );
		Sleep(500);
		PPAAsyncComm[0]->Wait( pa::CPAAsyncComm::CMD_RND_MDA, 10000 ); //0 );
	}
}

//////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////

// stream 모드를 시작하고, stream용 scoket 을 연결한다.  
void pa::CPAMotion::StartStreamMode()
{
	static TCHAR ERROR_CODE[32];
	int retry_count = 0;
	int errcode = 0;

	TRACE( _T("pa::CPAMotion::StartStreamMode()\n") );

	STOP();
	Sleep( 100 );
	MODE( CPAAsyncComm::PA_RUNMODE_AUTO );
	Sleep( 100 );
	STREAM();

#ifdef _USE_PA_
GO_RETRY:

 	try {
 		// 1. socket 생성 
 		hSockStream_ = socket( AF_INET, SOCK_STREAM, IPPROTO_TCP );
 
 		if( hSockStream_ == INVALID_SOCKET ) {
 			errcode = GetLastError();
 			throw errcode;
 		}
 
 		// 2. 연결 
 		SOCKADDR_IN server_addr;
 		server_addr.sin_family		= AF_INET;
 //		server_addr.sin_port		= htons(20000);
		server_addr.sin_port		= htons( theApp.nPortNoForStream );
		server_addr.sin_addr.s_addr = inet_addr( theApp.szIpAddr );
 
 		int conn = connect( hSockStream_, (SOCKADDR*)&server_addr, sizeof(server_addr) );
 		if( conn != 0 ) {
 			errcode = GetLastError();
 			throw errcode;
 		}
 
 		// 3. 소켓을 비동기 소켓으로 만든다 
 		unsigned long ul = 1;
 		if( ioctlsocket( hSockStream_, FIONBIO, (unsigned long *)&ul ) == SOCKET_ERROR ) {
 			errcode = GetLastError();
 			throw errcode;
 		}
 	}
 	catch( int& errcode)
 	{
 		if( hSockStream_ != INVALID_SOCKET ) 
 		{
 			closesocket( hSockStream_ );
 			hSockStream_ = INVALID_SOCKET;
 		}

		if (++retry_count <= 3) 
		{
			CString strLog;
			strLog.Format(_T("Stream socket connect error (%d), RETRY(%d)"), errcode, retry_count);
			P_LOG->WriteLog(CLog::TYPE_OPER, 0, strLog);

			Sleep(1000);

			goto GO_RETRY;
		}

		_stprintf_s(ERROR_CODE, _T("ERR(%d)"), errcode);
		throw CPException( pa::ERR_PNC, pa::PNC_ERR_STREAM_SOCKET_CONNECT_FAIL, ERROR_CODE);
 	}
 
#endif
 
 	PPAStatus->GetPAStatus()->nStreamStatusCode = 0;
 	PPAStatus->GetPAStatus()->nStreamLineNumber = 0;
 	PPAStatus->GetPAStatus()->nStreamBufferCount= 0;
}

// stream 모드를 종료 한다 
void pa::CPAMotion::StopStreamMode()
{
	if( hSockStream_ != INVALID_SOCKET ) {
		closesocket( hSockStream_ );
		hSockStream_ = INVALID_SOCKET;
	}

	PPAStatus->GetThreadState()->nStartingNCCodeStepNo = 0;
	PPAStatus->GetThreadState()->nNumberOfPreparingStep= 0;

	TRACE( _T("pa::CPAMotion::StopStreamMode()\n") );
}

BOOL pa::CPAMotion::IsStopStreamMode()
{
	BOOL bRet = ( hSockStream_ == INVALID_SOCKET ) ? TRUE : FALSE;

	return bRet;
}

// stream 모드로 gcode를 전송 한다. b가 false일 경우, ?를 전송한다		
int  pa::CPAMotion::SendStreamCommand( char* pCommand, BOOL bPrepareCmd )
{
 	int status_code = 0;
 	int line_number = 0;
	int buffer_count = 0;
 
	status_code = 0;
	line_number = 0;
	buffer_count = 0;

	// 2017.08.14. 가공중 EMO 걸렸을 때, 멈추는 현상으로 수정 해 봄
	try 
	{
		// command 전송 
		stream_send_and_receive( pCommand, &status_code, &line_number, &buffer_count );
	}
	catch( CPException& e ) 
	{
		throw e;
	}

	// 응답 저장 
	PPAStatus->GetPAStatus()->nStreamStatusCode = status_code;
	PPAStatus->GetPAStatus()->nStreamLineNumber = line_number;
	PPAStatus->GetPAStatus()->nStreamBufferCount= buffer_count;
		 
	if( bPrepareCmd ) 
	{
		PPAStatus->GetThreadState()->nNumberOfPreparingStep += 1;
	}
		 
	// 에러 처리 
	if( status_code != 0 ) 
	{
		// status 
		throw CPException( ERR_PA_STREAM, status_code, _T("") );
	} 

	return buffer_count;
}

// void pa::CPAMotion::stream_send_and_receive( char* pCommand, int* state_code, int* line_no, int* buffer_count )
// {
//  	static char szReveive[128];
//  	static int  receive_index;
//  	DWORD	dwTime;
//  	int ret = 0;
// 
// 	if( hSockStream_ == INVALID_SOCKET ) {
// 		for( int i = 0; i<20; i++ ) {
// 			PThread->checkState();
// 			PThread->checkLimitSensor();
// 			Sleep(10);
// 		}
//  		throw CPException( ERR_PNC, PNC_ERR_STREAM_SOCKET_DISCONNECT, _T("") );
//  	}
//  
//  	memset( (void*)szReveive, 0, sizeof(char)*128 );
//  	receive_index = 0;
//  
//  	ret = send( hSockStream_, pCommand, strlen(pCommand), 0 );
//  
//  	dwTime = GetTickCount();
//  
//  	// \r\n 까지 읽는고, 결과를 파싱해서 리턴 한다 
//  	while( TRUE )
//  	{
// 		if( PPAStatus->GetPAStatus()->nRunStatus == 0 ) { *state_code=0; *line_no=0; *buffer_count=0; return; }
// 
//  		ret = recv( hSockStream_, (char*)(szReveive + receive_index), 128, 0 );
//  
//  		if( ret <= 0 ) 
//  		{	
//  			DWORD dwErrCode = WSAGetLastError();
//  			if( dwErrCode == 0 || dwErrCode == WSAEWOULDBLOCK )
//  			{
//  				if( GetTickCount() - dwTime > dwStreamTimeout_ ) 
//  				{
// 					TRACE( _T("*****") );
// 
// 					//////////////////////////////////////////////////////////////////////////
// 					// 2016.05.31 
// 					//	- stream timeout일 경우, 제어기 상태를 읽어 본다 
// 					try 
// 					{
// 					//	for( int i = 0; i<20; i++ ) {
// 						for( int i = 0; i<3; i++ ) 
// 						{
// 							// 에러 중 check state
// 							PThread->checkState();
// 							// 리밋 센서 check 
// 							PThread->checkLimitSensor();
// 							//
// 							Sleep(10);
// 							//
// 							CString strTemp;
// 							strTemp.Format( _T("*** %d\n"), i );
// 							TRACE( strTemp );
// 						}
// 					}
// 					catch( CPException& e ) 
// 					{
// 						throw e;
// 					}
// 					//////////////////////////////////////////////////////////////////////////
// 
// 					CString strCmd;
// 					strCmd = hcutil::ASCII_TO_CSTRING( pCommand );
//  					// receive timeout error 
//  					throw CPException( ERR_PNC, PNC_ERR_STREAM_SOCKET_TIMEOUT, _T("") ); //(LPCTSTR)strCmd );
//  				}
//  				else 
//  				{
// 					TRACE( _T("retry !!!\n") );
//  					// 다시 읽는다 
//  					Sleep( 1 );
//  					continue;
//  				}
//  			}
//  			else 
//  			{
// 				for( int i = 0; i<20; i++ ) 
// 				{
// 					PThread->checkState();
// 					PThread->checkLimitSensor();
// 					Sleep(10);
// 				}
//  				// 통신 에러 
//  				// socket 닫고, exception 
//  				closesocket( hSockStream_ );
// 				hSockStream_ = INVALID_SOCKET;
// 
//  				throw CPException( ERR_PNC, PNC_ERR_STREAM_SOCKET_DISCONNECT, _T("") );
//  			}
//  		}
//  
//  		receive_index += ret;
//  
//  		// 응답 완료 확인 
//  		if( szReveive[receive_index-2] == '\r' && szReveive[receive_index-1] == '\n' ) 
//  		{
//  			break;
//  		}
// 	}
// 
// 	CString strDbg;
// 	if( pCommand[0]=='?' )
// 	{
// 		strDbg.Format( _T("? send-receive time %d\n"), GetTickCount() - dwTime );
// 	}
// 	else 
// 	{
// 		strDbg.Format( _T("C send-receive time %d\n"), GetTickCount() - dwTime );
// 	}
// 	TRACE( strDbg );
// 
//  
//  	// 응답 코드에서 "\n\r"  제거 하고, 마지막에 ' '를 추가 한다  
//  	szReveive[receive_index-2] = ' ';
//  	szReveive[receive_index-1] = 0;
//  	receive_index -= 1;
//  
//  	// 응답 코드 분석 : "status_code line_number buffer_count"
//  	int  ret_value[3] = { 0, 0, 0};
//  	int  ret_index = 0;
//  	char sztemp[62]; 
//  	int  temp_index = 0;
//  	for( int i = 0; i<receive_index; i++ )
//  	{
//  		if( szReveive[i] != ' ' ) 
//  		{
//  			sztemp[temp_index++] = szReveive[i];
//  		}
//  		else 
//  		{
//  			sztemp[temp_index++] = 0;
//  			ret_value[ret_index] = atoi( sztemp );
//  			temp_index = 0;
//  			ret_index += 1;
//  		}
//  	}
//  
//  	*state_code		= ret_value[0];
//  	*line_no		= ret_value[1];
//  	*buffer_count	= ret_value[2];
// }

void pa::CPAMotion::stream_send_and_receive( char* pCommand, int* state_code, int* line_no, int* buffer_count )
{
	static char szReveive[128];
	static int  receive_index;
	DWORD	dwTime;
	int ret = 0;
	int retry_count = 0;

HC_RETRY:

	if( hSockStream_ == INVALID_SOCKET ) {
		for( int i = 0; i<20; i++ ) {
			PThread->checkState();
			PThread->checkLimitSensor();
			Sleep(10);
		}
		throw CPException( ERR_PNC, PNC_ERR_STREAM_SOCKET_DISCONNECT, _T("1. [Invalid-socket]") );
	}

	memset( (void*)szReveive, 0, sizeof(char)*128 );
	receive_index = 0;

	ret = send( hSockStream_, pCommand, strlen(pCommand), 0 );

	dwTime = GetTickCount();

	// \r\n 까지 읽는고, 결과를 파싱해서 리턴 한다 
	while( TRUE )
	{
		if( PPAStatus->GetPAStatus()->nRunStatus == 0 ) { *state_code=0; *line_no=0; *buffer_count=0; return; }

		ret = recv( hSockStream_, (char*)(szReveive + receive_index), 128, 0 );

		if( ret <= 0 ) 
		{	
			DWORD dwErrCode = WSAGetLastError();
			if( dwErrCode == 0 || dwErrCode == WSAEWOULDBLOCK )
			{
				if( GetTickCount() - dwTime > dwStreamTimeout_ ) 
				{
					TRACE( _T("*****") );

					//////////////////////////////////////////////////////////////////////////
					// 2016.05.31 
					//	- stream timeout일 경우, 제어기 상태를 읽어 본다 
					try 
					{
						//	for( int i = 0; i<20; i++ ) {
						for( int i = 0; i<3; i++ ) 
						{
							// 에러 중 check state
							PThread->checkState();
							// 리밋 센서 check 
							PThread->checkLimitSensor();
							//
							Sleep(10);
							//
							CString strTemp;
							strTemp.Format( _T("*** %d\n"), i );
							TRACE( strTemp );
						}
					}
					catch( CPException& e ) 
					{
						throw e;
					}
					//////////////////////////////////////////////////////////////////////////

					CString strCmd;
					strCmd = hcutil::ASCII_TO_CSTRING( pCommand );
					// receive timeout error 
					//  				throw CPException( ERR_PNC, PNC_ERR_STREAM_SOCKET_TIMEOUT, _T("") ); //(LPCTSTR)strCmd );

					//////////////////////////////////////////////////////////////////////////
					// 2016.10.12. StreamSocketTimeout 디버깅 테스트 코드 
					if( pCommand[0] == '?' ) 
					{
						retry_count += 1;

						if( retry_count >= 10 )
						{
							CString strErrCode;
							strErrCode.Format( _T("2: SEC[%d]"), dwErrCode );
							throw CPException( ERR_PNC, PNC_ERR_STREAM_SOCKET_TIMEOUT, strErrCode ); //(LPCTSTR)strCmd );
						}

						CString logMsg;
						logMsg.Format( _T(">>>>> STREAM_SOCKET_TIMEOUT and RETRY") );
						P_LOG->WriteLog_EXT( _T(">>>>>>>>>>>>>>>>>>><<<<<<<<<<<<<<<<<<<") );		
						P_LOG->WriteLog_EXT( logMsg );
						goto HC_RETRY;
					}
					else 
					{
						CString strErrCode;
						strErrCode.Format( _T("3: SEC[%d]"), dwErrCode );
						throw CPException( ERR_PNC, PNC_ERR_STREAM_SOCKET_TIMEOUT, strErrCode ); //(LPCTSTR)strCmd );
					}
					//////////////////////////////////////////////////////////////////////////

				}
				else 
				{
// 					TRACE( _T("retry !!!\n") );
					// 다시 읽는다 
					Sleep( 0 );	// 2017.03.14	// 2017.03.15	// 이거 없으면 화면 깜밖임이 심해짐 
					continue;
				}
			}
			else 
			{
				for( int i = 0; i<20; i++ ) 
				{
					PThread->checkState();
					PThread->checkLimitSensor();
					Sleep(10);
				}
				// 통신 에러 
				// socket 닫고, exception 
				closesocket( hSockStream_ );
				hSockStream_ = INVALID_SOCKET;

				CString strErrCode;
				strErrCode.Format( _T("4: SEC[%d]"), dwErrCode );
				throw CPException( ERR_PNC, PNC_ERR_STREAM_SOCKET_DISCONNECT, strErrCode );
			}
		}

		receive_index += ret;

		// 응답 완료 확인 
		if( szReveive[receive_index-2] == '\r' && szReveive[receive_index-1] == '\n' ) 
		{
			break;
		}
	}

// 	CString strDbg;
// 	if( pCommand[0]=='?' )
// 	{
// 		strDbg.Format( _T("? send-receive time %d\n"), GetTickCount() - dwTime );
// 	}
// 	else 
// 	{
// 		strDbg.Format( _T("C send-receive time %d\n"), GetTickCount() - dwTime );
// 	}
// 	TRACE( strDbg );


	// 응답 코드에서 "\n\r"  제거 하고, 마지막에 ' '를 추가 한다  
	szReveive[receive_index-2] = ' ';
	szReveive[receive_index-1] = 0;
	receive_index -= 1;

	// 응답 코드 분석 : "status_code line_number buffer_count"
	int  ret_value[3] = { 0, 0, 0};
// 	int  ret_index = 0;
// 	char sztemp[62]; 
// 	int  temp_index = 0;
// 	for( int i = 0; i<receive_index; i++ )
// 	{
// 		if( szReveive[i] != ' ' ) 
// 		{
// 			sztemp[temp_index++] = szReveive[i];
// 		}
// 		else 
// 		{
// 			sztemp[temp_index++] = 0;
// 			if( ret_index == 2 ) {	// 2017.03.14
// 				ret_value[ret_index] = atoi( sztemp );
// 			}						// 2017.03.14
// 			temp_index = 0;
// 			ret_index += 1;
// 		}
// 	}

	// 2017.03.15
	char* p = strchr( szReveive, ' ' );	// start line_number 
	if( p ) {
		p = strchr( p+1, ' ' );				// start buffer_count 
		if( p ) {
			ret_value[2] = atoi( p+1 );
		}
	} 
	
	*state_code		= 0;	// ret_value[0];	// 2017.03.14
	*line_no		= 0;	// ret_value[1];	// 2017.03.14
	*buffer_count	= ret_value[2];
}

//////////////////////////////////////////////////////////////////////////
// 2017.01.11 추가 
void pa::CPAMotion::RTPPO()
{
	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_RTPPO );
	PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_RTPPO );
}

void pa::CPAMotion::WTPPO( double offset )
{
	char param[64];

	sprintf_s( param, 64, "%.3f", offset );
	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_WTPPO, param );
	PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_WTPPO );
	//////////////////////////////////////////////////////////////////////////
	// 변수에 저장 
	PConfig->pConfig_->fOptionData[OPTION_TOOL_POCKET_PUT_OFFSET] = offset;
	//////////////////////////////////////////////////////////////////////////
}

//////////////////////////////////////////////////////////////////////////
// 2017.01.12 추가 
void pa::CPAMotion::RADR()
{
	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_RADR );
	PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_RADR );
}

void pa::CPAMotion::WADR( char* pNewAddress )
{
	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_WADR, pNewAddress );
	PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_WADR );
}

void pa::CPAMotion::RRIOADR()
{
	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_RRIOADR );
	PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_RRIOADR );
}

void pa::CPAMotion::WRIOADR( char* pNewAddress )
{
	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_WRIOADR, pNewAddress );
	PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_WADR );
}

void pa::CPAMotion::ChangeIPAddress( EN_CHANGE_IP change_ip )
{
	CString strLog;
	strLog.Format( _T("start change ip address - %s"), change_ip == PA_IP ? _T("PA") : _T("IO") );
	PThread->writeLog_AutoCal( strLog, FALSE );

	if( change_ip == PA_IP ) 
	{
		// PA 제어기 
		CString strPAAddr = hcutil::ASCII_TO_CSTRING( pa::PPAStatus->GetThreadState()->szNEW_PA_IP_ADDR );

		///////////////////////////////////////////////////
		CString PAIP1, PAIP2, PAIP3, PAIP4;
		AfxExtractSubString(PAIP1, strPAAddr, 0, '.');
		AfxExtractSubString(PAIP2, strPAAddr, 1, '.');
		AfxExtractSubString(PAIP3, strPAAddr, 2, '.');
		AfxExtractSubString(PAIP4, strPAAddr, 3, '.');

		int m_PAIP1 = _ttoi(PAIP1);
		int m_PAIP2 = _ttoi(PAIP2);
		int m_PAIP3 = _ttoi(PAIP3);
		int m_PAIP4 = _ttoi(PAIP4);

		if (m_PAIP1 < 0 || m_PAIP1 > 255 || m_PAIP2 < 0 || m_PAIP2 > 255 || m_PAIP3 < 0 || m_PAIP3 > 255 || m_PAIP4 < 0 || m_PAIP4 > 255)
		{
			pa::PPAStatus->GetThreadState()->isPAIPChanged = FALSE;
			return;
		}
		////////////////////////////////////////////////////

		pa::PPAStatus->GetThreadState()->isPAIPChanged = TRUE;

		CString strConfigFilePath;
		strConfigFilePath.Format( INI_PA_CONFIG_PATH ); //_T("\\SD Card\\EPnc\\Config\\PAConfig.ini") );

		CCEIniFile hIniFile;
		hIniFile.Open( strConfigFilePath );
		hIniFile.SetValue( _T("PA"), _T("IpAddr"), strPAAddr );
		hIniFile.Close();

		strLog.Format( _T("pa controller %s -> %s"),
			pa::PPAStatus->GetThreadState()->szPA_IP_ARRD,
			strPAAddr );
		PThread->writeLog_AutoCal( strLog, TRUE );
		WADR( pa::PPAStatus->GetThreadState()->szNEW_PA_IP_ADDR );
		Sleep(100);

	}
	else if( change_ip == IO_IP )
	{
		// Cantops I/O 보드 
		CString strIOAddr = hcutil::ASCII_TO_CSTRING( pa::PPAStatus->GetThreadState()->szNEW_CANTOPS_IP_ADDR );

		///////////////////////////////////////////////////
		CString IOIP1, IOIP2, IOIP3, IOIP4;
		AfxExtractSubString(IOIP1, strIOAddr, 0, '.');
		AfxExtractSubString(IOIP2, strIOAddr, 1, '.');
		AfxExtractSubString(IOIP3, strIOAddr, 2, '.');
		AfxExtractSubString(IOIP4, strIOAddr, 3, '.');

		int m_IOIP1 = _ttoi(IOIP1);
		int m_IOIP2 = _ttoi(IOIP2);
		int m_IOIP3 = _ttoi(IOIP3);
		int m_IOIP4 = _ttoi(IOIP4);

		if (m_IOIP1 < 0 || m_IOIP1 > 255 || m_IOIP2 < 0 || m_IOIP2 > 255 || m_IOIP3 < 0 || m_IOIP3 > 255 || m_IOIP4 < 0 || m_IOIP4 > 255)
		{
			pa::PPAStatus->GetThreadState()->isIOIPChanged = FALSE;
			return;
		}
		////////////////////////////////////////////////////

		pa::PPAStatus->GetThreadState()->isIOIPChanged = TRUE;

		strLog.Format( _T("io controller %s -> %s"),
			pa::PPAStatus->GetThreadState()->szCANTOPS_IP_ADDR, 
			strIOAddr );
		PThread->writeLog_AutoCal( strLog, TRUE );
		WRIOADR( pa::PPAStatus->GetThreadState()->szNEW_CANTOPS_IP_ADDR );
		Sleep(100);
	}

	strLog.Format( _T("end change ip address") );
	PThread->writeLog_AutoCal( strLog, FALSE );
}

void pa::CPAMotion::UploadIPAddress()
{
	CString strTemp[3];
	int count = hcsock::GET_IP_ADDRESS( strTemp, 3 );
	memset((void*)(pa::PPAStatus->GetThreadState()->szIpAddress), 0, sizeof(TCHAR)*64);
	_stprintf_s( pa::PPAStatus->GetThreadState()->szIpAddress, 63, _T("%s / %s\n\n"), strTemp[0], strTemp[1] );
	TRACE( pa::PPAStatus->GetThreadState()->szIpAddress );
}

//////////////////////////////////////////////////////////////////////////
// 2017.06.13. Autoloader 

void pa::CPAMotion::AL_ALHOME(BOOL blocking)
{
	SendMotionCommandEx(2, CPAAsyncComm::CMD_ALHOME, blocking);
}

void pa::CPAMotion::AL_MoveBlockSideDooPosition_M792(BOOL blocking)
{
	SendMotionCommandEx(2, CPAAsyncComm::CMD_M792, blocking);
}

// Index 번째 블록의 감지 위치로 이동
void pa::CPAMotion::AL_MoveBlockSensingPosition_M753( BOOL blocking, int nIndex )
{
//	SendMotionCommand( CPAAsyncComm::CMD_M753, blocking, nIndex + 1 );
	SendMotionCommandEx( 2, CPAAsyncComm::CMD_M753, blocking, nIndex + 1 );
}

void pa::CPAMotion::AL_MoveDiskBarcodeReadingPosition_M754( BOOL blocking, int nIndex )
{
//	SendMotionCommand( CPAAsyncComm::CMD_M754, blocking, nIndex + 1 );
	SendMotionCommandEx( 2, CPAAsyncComm::CMD_M754, blocking, nIndex + 1 );
}

BOOL pa::CPAMotion::AL_IsBlockSensing()
{
	BOOL bRet = PPAStatus->GetPAStatus()->bInput[IN20031_AutoLoader_Sensing_Block2];
	return bRet;
}

BOOL pa::CPAMotion::IsItemInWorkSpace()
{
	BOOL bRet = PPAStatus->GetPAStatus()->bInput[IN20017_DetectedBlock];
	return bRet;
}

BOOL pa::CPAMotion::IsItemInItemPasser()
{
// 	BOOL bRet = PPAStatus->GetPAStatus()->bInput[IN20016_];
// 	return bRet;
	return FALSE;
}

BOOL pa::CPAMotion::IsItemInAutoLoaderHand()
{
	// 2024.06.25 
	//	BOOL bRet = !(PPAStatus->GetPAStatus()->bInput[IN20028_AutoLoader_BlockExitCheck]);
	// 2025.03.24
	BOOL bRet = PPAStatus->GetPAStatus()->bInput[IN20028_AutoLoader_BlockExitCheck];
	return bRet;

// 	BOOL bRet = PPAStatus->GetPAStatus()->bInput[IN20026_Autoloader_Hand_GripperGrip];
// 	return bRet;
}

// 2025.03.24 
// BOOL pa::CPAMotion::IsItemInAutoLoaderHand()
// {
// 	BOOL bRet = PPAStatus->GetPAStatus()->bInput[IN20028_AutoLoader_BlockExitCheck];
// 	return bRet;
// }

void pa::CPAMotion::AL_MoveBlockFromCassetteToPNC_M757( BOOL blocking, int nIndex )
{
// 	SendMotionCommand( CPAAsyncComm::CMD_M757, blocking, nIndex + 1 );
	SendMotionCommandEx( 2, CPAAsyncComm::CMD_M757, blocking, nIndex + 1 );
}

void pa::CPAMotion::AL_MoveBlockFromPNCToCassette_M758( BOOL blocking, int nIndex )
{
// 	SendMotionCommand( CPAAsyncComm::CMD_M758, blocking, nIndex + 1 );
	SendMotionCommandEx( 2, CPAAsyncComm::CMD_M758, blocking, nIndex + 1 );
}

BOOL pa::CPAMotion::AL_Init_Loader_ARM( BOOL bResetStep )
{
	static DWORD	dwTIME;
	static int		step;

	step = ( bResetStep == TRUE ) ? 1 : step;

	switch( step )
	{
	case 0: break;
	case 1:
		//	MDA( FALSE, "M773" );
// 		PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_M773 );		
		PPAAsyncComm[2]->SendCommand( CPAAsyncComm::CMD_M773 );		
		Sleep( 500 );
		step = 10;
		break;
	case 10:
		//	if( MotionDone( pa::CPAAsyncComm::CMD_RND_MDA, TRUE ) == TRUE ) {
		//		step = 20;
		//	}
// 		if( PPAAsyncComm[0]->IsComplete( CPAAsyncComm::CMD_M773 ) ) {
		if( PPAAsyncComm[2]->IsComplete( CPAAsyncComm::CMD_M773 ) ) {
			step = 20;
		}
		break;
		// AutoLoader 팔을 카세트 방향으로..
	case 20:
		//	MDA( FALSE, "M775" );
// 		PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_M775 );
		PPAAsyncComm[2]->SendCommand( CPAAsyncComm::CMD_M775 );
		Sleep( 500 );
		step = 30;
		break;
	case 30:
		//	if( MotionDone( pa::CPAAsyncComm::CMD_RND_MDA, TRUE ) == TRUE ) {
// 		if( PPAAsyncComm[0]->IsComplete( CPAAsyncComm::CMD_M775 ) ) {
		if( PPAAsyncComm[2]->IsComplete( CPAAsyncComm::CMD_M775 ) ) {
			step = 40;
		}
		break;
	case 40:
		step = 0;
		break;
	}

	return (BOOL)( step == 0 );
}

BOOL pa::CPAMotion::AL_Init_PNC_ARM( BOOL bResetStep )
{
	static DWORD	dwTIME;
	static int		step;

	step = ( bResetStep == TRUE ) ? 1 : step;

	switch( step )
	{
	case 0: break;
	case 1:
		//	MDA( FALSE, "M779" );
// 		PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_M779 );
		PPAAsyncComm[2]->SendCommand( CPAAsyncComm::CMD_M779 );
		Sleep( 500 );
		step = 10;
		break;
	case 10:
		//	if( MotionDone( pa::CPAAsyncComm::CMD_RND_MDA, TRUE ) == TRUE ) {
// 		if( PPAAsyncComm[0]->IsComplete( CPAAsyncComm::CMD_M779 ) ) {
		if( PPAAsyncComm[2]->IsComplete( CPAAsyncComm::CMD_M779 ) ) {
			step = 0;
		}
		break;
	}

	return (BOOL)( step == 0 );
}

void pa::CPAMotion::AL_GripperGrip_M777( BOOL blocking )
{
// 	SendMotionCommand( CPAAsyncComm::CMD_M777, blocking );
	SendMotionCommandEx( 2, CPAAsyncComm::CMD_M777, blocking );
}

void pa::CPAMotion::AL_GripperUngrip_M778( BOOL blocking )
{
// 	SendMotionCommand( CPAAsyncComm::CMD_M778, blocking );
	SendMotionCommandEx( 2, CPAAsyncComm::CMD_M778, blocking );
}

void pa::CPAMotion::AL_SideDoorOpen_M771(BOOL blocking)
{
	SendMotionCommandEx(2, CPAAsyncComm::CMD_M771, blocking);
}

void pa::CPAMotion::AL_SideDoorClose_M772(BOOL blocking)
{
	SendMotionCommandEx(2, CPAAsyncComm::CMD_M772, blocking);
}

void pa::CPAMotion::AL_HandToWorkSpace_M776(BOOL blocking)
{
	SendMotionCommandEx(2, CPAAsyncComm::CMD_M776, blocking);
}

void pa::CPAMotion::AL_HandToCassette_M751(BOOL blocking)
{
	SendMotionCommandEx(2, CPAAsyncComm::CMD_M751, blocking);
}


// AutoLoader TeachingPoint 데이터를 읽는다 
void pa::CPAMotion::RALP()
{
	PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RALP );
	PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RALP );
}

// AutoLoader TeachingPoint 데이터를 기록한다 
void pa::CPAMotion::WALP()
{
	char param[256];

	sprintf_s( param, 256, "%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f",
		PAutoLoader->GetAutoLoaderConfig()->fTeachingPoint_[0],
		PAutoLoader->GetAutoLoaderConfig()->fTeachingPoint_[1],
		PAutoLoader->GetAutoLoaderConfig()->fTeachingPoint_[2],
		PAutoLoader->GetAutoLoaderConfig()->fTeachingPoint_[3],
		PAutoLoader->GetAutoLoaderConfig()->fTeachingPoint_[4],
		PAutoLoader->GetAutoLoaderConfig()->fTeachingPoint_[5],
		PAutoLoader->GetAutoLoaderConfig()->fTeachingPoint_[6],
		PAutoLoader->GetAutoLoaderConfig()->fTeachingPoint_[7],
		PAutoLoader->GetAutoLoaderConfig()->fTeachingPoint_[8],
		PAutoLoader->GetAutoLoaderConfig()->fTeachingPoint_[9],
		PAutoLoader->GetAutoLoaderConfig()->fTeachingPoint_[10],
		PAutoLoader->GetAutoLoaderConfig()->fTeachingPoint_[11],
		PAutoLoader->GetAutoLoaderConfig()->fTeachingPoint_[12],
		PAutoLoader->GetAutoLoaderConfig()->fTeachingPoint_[13],
		PAutoLoader->GetAutoLoaderConfig()->fTeachingPoint_[14],
		PAutoLoader->GetAutoLoaderConfig()->fTeachingPoint_[15]);

	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_WALP, param );
	PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_WALP );
}

//////////////////////////////////////////////////////////////////////////

void pa::CPAMotion::getItemFromCassette_751( BOOL blocking, int slotIndex )
{
// 	SendMotionCommand( CPAAsyncComm::CMD_M751, blocking, slotIndex + 1 );
	SendMotionCommandEx( 2, CPAAsyncComm::CMD_M751, blocking, slotIndex + 1 );
}

void pa::CPAMotion::AL_M761( BOOL blocking, int param )
{
// 	SendMotionCommand( CPAAsyncComm::CMD_M761, blocking, param );
	SendMotionCommandEx( 2, CPAAsyncComm::CMD_M761, blocking, param );
}

void pa::CPAMotion::AL_M762( BOOL blocking, int param )
{
// 	SendMotionCommand( CPAAsyncComm::CMD_M762, blocking, param );
	SendMotionCommandEx( 2, CPAAsyncComm::CMD_M762, blocking, param );
}

void pa::CPAMotion::putItemToCassette_752( int slotIndex )
{
	SendMotionCommand( CPAAsyncComm::CMD_M752, FALSE, slotIndex + 1 );
}

void pa::CPAMotion::moveItemPasserToExchangePosition_783(int portNo, int isUnload)
{
//	SendMotionCommand( CPAAsyncComm::CMD_M783, FALSE, isUnload );
	SendMotionCommandEx(portNo, CPAAsyncComm::CMD_M783, FALSE, isUnload);
}

void pa::CPAMotion::autoLoaderHandGrip_777( )
{
	SendMotionCommand( CPAAsyncComm::CMD_M777, FALSE );
}

void pa::CPAMotion::autoLoaderHandUngrip_778( )
{
	SendMotionCommand( CPAAsyncComm::CMD_M778, FALSE );
}

void pa::CPAMotion::itemPasserUp_779( )
{
	SendMotionCommand( CPAAsyncComm::CMD_M779, FALSE );
}

void pa::CPAMotion::itemPasserDown_780( )
{
	SendMotionCommand( CPAAsyncComm::CMD_M780, FALSE );
}

void pa::CPAMotion::itemPasserGrip_781( )
{
	SendMotionCommand( CPAAsyncComm::CMD_M781, FALSE );
}

void pa::CPAMotion::itemPasserUngrip_782( )
{
	SendMotionCommand( CPAAsyncComm::CMD_M782, FALSE );
}

void pa::CPAMotion::itemPasserMoveToWorkPosition_784( )
{
	SendMotionCommand( CPAAsyncComm::CMD_M784, FALSE );
}

void pa::CPAMotion::autoLoaderHandToExchangePosition_785(int portNo, int isUnload)
{
// 	SendMotionCommand( CPAAsyncComm::CMD_M785, FALSE, isUnload );
	SendMotionCommandEx(portNo, CPAAsyncComm::CMD_M785, FALSE, isUnload);
}

void pa::CPAMotion::autoLoaderHandToCasettePosition_786( int isUnload )
{
	SendMotionCommand( CPAAsyncComm::CMD_M786, FALSE, isUnload );
}

// `isPostMill` 의 값이 `1` 일 시, 가공 후 클리닝 작업 진행.
void pa::CPAMotion::workSpaceClean_787( int isPostMill )
{
	SendMotionCommand( CPAAsyncComm::CMD_M787, FALSE, isPostMill );
}

void pa::CPAMotion::itemAirBlow_789()
{
	SendMotionCommand(CPAAsyncComm::CMD_M789, FALSE, FALSE);
}

void pa::CPAMotion::workSpaceGrip_912()
{
	SendMotionCommand( CPAAsyncComm::CMD_M912, FALSE );
}

void pa::CPAMotion::workSpaceUngrip_913()
{
	SendMotionCommand( CPAAsyncComm::CMD_M913, FALSE );
}

void pa::CPAMotion::workSpaceDoubleGrip_914()
{
	SendMotionCommand( CPAAsyncComm::CMD_M914, FALSE );
}

//////////////////////////////////////////////////////////////////////////
// Helpers
//////////////////////////////////////////////////////////////////////////

void pa::CPAMotion::SendMotionCommand( pa::CPAAsyncComm::EN_COMMAND cmd, BOOL blocking )
{
	PPAAsyncComm[0]->SendCommand( cmd );

	if( blocking ) 
	{
		PPAAsyncComm[0]->Wait( cmd, 0 );
	}
}

void pa::CPAMotion::SendMotionCommand( pa::CPAAsyncComm::EN_COMMAND cmd, BOOL blocking, int param )
{
	char szParam[64];

	sprintf_s( szParam, 64, "%d", param );

	PPAAsyncComm[0]->SendCommand( cmd, szParam );

	if( blocking ) 
	{
		PPAAsyncComm[0]->Wait( cmd, 0 );
	}
}

void pa::CPAMotion::SendMotionCommandEx(int portno, pa::CPAAsyncComm::EN_COMMAND cmd, BOOL blocking)
{
	PPAAsyncComm[portno]->SendCommand( cmd );

	if( blocking ) 
	{
		PPAAsyncComm[portno]->Wait( cmd, 0 );
	}
}

void pa::CPAMotion::SendMotionCommandEx(int portno, pa::CPAAsyncComm::EN_COMMAND cmd, BOOL blocking, int param)
{
	char szParam[64];

	sprintf_s( szParam, 64, "%d", param );

	PPAAsyncComm[portno]->SendCommand( cmd, szParam );

	if( blocking ) 
	{
		PPAAsyncComm[portno]->Wait( cmd, 0 );
	}
}

//////////////////////////////////////////////////////////////////////////
// Select M28/M29 
//////////////////////////////////////////////////////////////////////////
void pa::CPAMotion::GWVF( BOOL blocking )
{
	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_GWVF );

	if( blocking ) 
	{
		PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_GWVF );
	}
}

void pa::CPAMotion::SWVF( BOOL blocking, int nSelectM28 )
{
	char szParam[64];

	sprintf_s( szParam, 64, "%d", nSelectM28 );

	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_SWVF, szParam );

	if( blocking )
	{
		PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_SWVF );
	}
}

//////////////////////////////////////////////////////////////////////////
// Barcode
//////////////////////////////////////////////////////////////////////////

int pa::CPAMotion::ReadBarcode()
{
	int barcode = -1;

	PAMotion->barcodeComm.BarcodeTriggerOnOff(TRUE);
	Sleep(100);
	barcode = PAMotion->barcodeComm.ReadDigit();
	Sleep(10);
	PAMotion->barcodeComm.BarcodeTriggerOnOff(FALSE);

	//////////////////////////////////////////////////////////////////////////
	// ThreadState 에 저장 한다 
	pa::PPAStatus->GetThreadState()->nBarcode_Data = barcode;
	//////////////////////////////////////////////////////////////////////////

	return barcode;
}

void pa::CPAMotion::RND_MSC()
{
	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_RND_MSC );
	PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_RND_MSC, 3000 );
}

//////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////
void pa::CPAMotion::ResetOrigin( pa::EN_AXIS hAxis, BOOL blocking )
{
	char szParam[32];

	PPAStatus->GetThreadState()->bCompleteResetOrigin_ = FALSE;

	sprintf_s( szParam, 32, "%d", (int)(hAxis)+1 );
	PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_FZS, szParam );

	if( blocking )
	{
		PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_FZS, 300*1000 );	// 5분  
	}
}

//////////////////////////////////////////////////////////////////////////
// 2018.02.27 SALF 명령 추가 
//////////////////////////////////////////////////////////////////////////
void pa::CPAMotion::RND_SALF( BOOL blocking, int using_air, int interval, int sensor_type )
{
	char szParam[64];

	sprintf_s( szParam, 64, "%d,%d,%d", using_air, interval, sensor_type );
	PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_SALF, szParam );

	if( blocking )
	{
		PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_SALF, 3000 );
	}
}

void pa::CPAMotion::RND_CDT()
{
	PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_RND_CDT );
	PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_RND_CDT, 5000 ); // 0 );		// 2017.05.20. 0으로 했을 경우, 응답이 없으면 무한 대기 한다  0 );
	// - 5초로 수정했을때 RND_STATUS[8]에서 timeout 에러가 발생해서 10초로 수정해 본다 
	// - 10초로 수정했을때 RND_STATUS[8]에서 timeout 에러가 발생해서 30초로 수정해 본다 
	// - 30초로 수정했을때 RND_STATUS[8]에서 timeout 에러가 발생해서 0초로 수정해 본다 
	// - log 수정 후 10초로 변경 
}

void pa::CPAMotion::RND_CDT2()
{
	int retry_count = 3;

	while (TRUE)
	{
		try 
		{
			PPAAsyncComm[1]->SendCommand( CPAAsyncComm::CMD_RND_CDT );
			PPAAsyncComm[1]->Wait( CPAAsyncComm::CMD_RND_CDT, 2000 );
			break;
		}
		catch (CPException& e)
		{
			if (e.hErr == pa::ERR_TIMEOUT)
			{
				if (retry_count-- > 0) 
				{
					P_LOG->WriteLog(CLog::TYPE_OPER, 0, _T("Retry >>> RND_CDT2"));
					TRACE(_T("CDT2 : RETRY\n"));
					continue;
				}
				else 
					throw e;
			}
			else
			{
				throw e;
			}
		}
	}
}

void pa::CPAMotion::RND_SFSF( BOOL blocking, int using_waterflow_senor, int startTimeout, int sensingTimeout )
{
	char szParam[64];

	sprintf_s( szParam, 64, "%d,%d,%d", using_waterflow_senor, startTimeout, sensingTimeout );
	PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_SFSF, szParam );

	if( blocking )
	{
		PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_SFSF, 3000 );
	}
}

void pa::CPAMotion::RND_WPAR( BOOL blocking, int purge_air_hold_time )
{
	char szParam[64];

	sprintf_s( szParam, 64, "%d", purge_air_hold_time );
	PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_WPAR, szParam );

	if( blocking )
	{
		PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_WPAR, 3000 );
	}
}

void pa::CPAMotion::RND_SAVEFLASH(BOOL blocking)
{
	if (pa::PConfig->pConfig_->bFlashWrite == TRUE)
	{
		PPAAsyncComm[0]->SendCommand(CPAAsyncComm::CMD_SAVEFLASH);
		if (blocking)
		{
			PPAAsyncComm[0]->Wait(CPAAsyncComm::CMD_SAVEFLASH, 10*1000);
		}
	}
}

void pa::CPAMotion::AL_BlockExchangePosiiton_M892(BOOL blocking)
{
	PPAAsyncComm[0]->SendCommand(CPAAsyncComm::CMD_M892); 
	if (blocking)
	{
		PPAAsyncComm[0]->Wait(CPAAsyncComm::CMD_M892, 10*1000); 	
	}
}

void pa::CPAMotion::AL_Hand_Forward_M774(BOOL blocking)
{
	PPAAsyncComm[0]->SendCommand(CPAAsyncComm::CMD_M774);
	if (blocking) 
	{
		PPAAsyncComm[0]->Wait(CPAAsyncComm::CMD_M774, 10*1000);
	}
}

void pa::CPAMotion::AL_Hand_Retrect_M883(BOOL blocking, char* param) 
{
	// PPAAsyncComm[0]->SendCommand(CPAAsyncComm::CMD_M883);
	PPAAsyncComm[0]->SendCommand(CPAAsyncComm::CMD_M883, param);
	if (blocking)
	{
		PPAAsyncComm[0]->Wait(CPAAsyncComm::CMD_M883, 10*1000);
	}
}

void pa::CPAMotion::AL_Rotate_Cassette_M775(BOOL blocking)
{
	PPAAsyncComm[0]->SendCommand(CPAAsyncComm::CMD_M775);
	if (blocking)
	{
		PPAAsyncComm[0]->Wait(CPAAsyncComm::CMD_M775, 10*1000);
	}
}

void pa::CPAMotion::AL_Hand_Backward_M773(BOOL blocking)
{
	PPAAsyncComm[0]->SendCommand(CPAAsyncComm::CMD_M773);
	if (blocking)
	{
		PPAAsyncComm[0]->Wait(CPAAsyncComm::CMD_M773, 10*1000);
	}
}

// Autoloader Z축을 pos 위치로 이동 한다 
void pa::CPAMotion::AL_Abs_Move_Z(BOOL blocking, double pos)
{
	char params[128];

	sprintf_s(params, 128, ",,,,,%.3f", pos);
	PPAAsyncComm[0]->SendCommand(CPAAsyncComm::CMD_MMA, params);
	
	if (blocking)
	{
		PPAAsyncComm[0]->Wait(CPAAsyncComm::CMD_MMA, 10*1000);
	}
}

// AL 핸드를 초기 위치로 이동한다 
void pa::CPAMotion::RND_InitPosALHand(BOOL blocking)
{
	PPAAsyncComm[0]->SendCommand(CPAAsyncComm::CMD_CLMAL);
	if (blocking)
	{
		PPAAsyncComm[0]->Wait(CPAAsyncComm::CMD_CLMAL, 10000);
	}
}
