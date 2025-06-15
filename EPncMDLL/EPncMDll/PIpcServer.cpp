#include "StdAfx.h"
#include "PIpcServer.h"


//////////////////////////////////////////////////////////////////////////

pa::CPIpcServer::CPIpcServer(void)
{
	pIpcQueue_ = NULL;
}

pa::CPIpcServer::~CPIpcServer(void)
{
	Destroy();
}

BOOL pa::CPIpcServer::Initialize( DWORD dwCycleTime, CString& strErrMsg )
{
	pIpcQueue_ = new hcipc::CIpcQueue();

	ASSERT( pIpcQueue_ );

	BOOL b = pIpcQueue_->Create( IPC_SERVER_NAME, IPC_SERVER_Q_SIZE, sizeof(SIpcCommCommand) );
	if( !b ) {
		strErrMsg.Format( _T("create ipc queue error for pmac::CPIpcServer") );
		return FALSE;
	}

	if( !Create( dwCycleTime, IThread::ThreadType_Continue, NULL, 0 ) ) {
		strErrMsg.Format( _T("create thread error for pmac::CPIpcServer") );
		return FALSE;
	}

	return TRUE;
}

void pa::CPIpcServer::Destroy()
{
	if( pIpcQueue_ ) {
		pIpcQueue_->Destroy();
		delete pIpcQueue_;
		pIpcQueue_ = NULL;
	}
}

//////////////////////////////////////////////////////////////////////////

void pa::CPIpcServer::Execute()
{
	CString			strErrMsg;
	CString			strLog;
	SIpcCommCommand	cmd;
	int				nTemp;

	ASSERT( pIpcQueue_ );

	int len = pIpcQueue_->Read( (void*)&cmd );	// blocking 

	if( len == 0 ) {
		// 데이터 없음 
		return ;
	}

	PPAStatus->SetIpcCommandComplete( FALSE );

	try 
	{
		switch( cmd.m_cmd )
		{
		case IPC_COMMAND_EMG:
			TRACE( _T("pmac::CPIpcServer::Execute(IPC_COMMAND_EMG)\n") );
			writeLog_IPC( _T("IPC_COMMAND_EMG") );
			pa::PAMotion->EMO( PNC_ERR_PRESS_SW_EMO_BUTTON );
			break;

		case IPC_COMMAND_RESET:
			TRACE( _T("pmac::CPIpcServer::Execute(IPC_COMMAND_RESET)\n") );
			writeLog_IPC( _T("IPC_COMMAND_RESET") );
			pa::PAMotion->ErrorReset();
			break;

		case IPC_COMMAND_HOME:
			writeLog_IPC( _T("IPC_COMMAND_HOME") );
			pa::PThread->DoInit();
			break;

		case IPC_COMMAND_OPEN:
			pa::PPAStatus->GetThreadState()->nNcFileLoadingRate = 0;
			nTemp = (int)cmd.param.mp.param[0];
			strLog.Format( _T("IPC_COMMAND_OPEN [%d]"), nTemp );
			writeLog_IPC( strLog );
			if( pa::PThread->OpenNCFile( nTemp, strErrMsg ) == FALSE )
			{
				// 에러.
				throw CPException( ERR_PNC, PNC_ERR_FILE_OPEN, (LPCTSTR)strErrMsg );
			}
			//////////////////////////////////////////////////////////////////////////
			// 2017.01.11 
			// 이어서 실행 정보 수집 테스트 
			{
				CTransformVPst	hTransformVPst;
				PContinueRunInfo->StartCheckingRunInfo( 100, &hTransformVPst );
				while( TRUE )
				{
					if( PContinueRunInfo->IsComplete() == TRUE ) {
						break;
					}
					Sleep(1000);
				}
				CString strTemp;
				strTemp.Format( _T("G%02d\n"), PContinueRunInfo->GetCoordinate() );		// G53
				TRACE( strTemp );

				strTemp.Format( _T("G%02d\n"), PContinueRunInfo->GetMovingMode() );		// G90
				TRACE( strTemp );

				strTemp.Format( _T("M%02d\n"), PContinueRunInfo->GetSpindle() );		// M03
				TRACE( strTemp );

				strTemp.Format( _T("S%d\n"), PContinueRunInfo->GetSpindleSpeed() );		// S1000
				TRACE( strTemp );

				strTemp.Format( _T("F%d\n"), PContinueRunInfo->GetFeedRate() );			// F1000
				TRACE( strTemp );

				strTemp.Format( _T("M%02d\n"), PContinueRunInfo->GetDustCollection() );	// M28
				TRACE( strTemp );
			}
			//////////////////////////////////////////////////////////////////////////
			break;

		case IPC_COMMAND_CLOSE:
			writeLog_IPC( _T("IPC_COMMAND_CLOSE") );
			pa::PThread->CloseNCFile();
			break;

		case IPC_COMMAND_RUN:
			{
				int nLineNo = *((DWORD*)(cmd.param.mp.param));
				strLog.Format( _T("IPC_COMMAND_RUN [line:%d]"), nLineNo );
				writeLog_IPC( strLog );
				pa::PThread->DoRun( nLineNo, TRUE );
			}
			break;

		case IPC_COMMAND_PAUSE:
			writeLog_IPC( _T("IPC_COMMAND_PAUSE") );
			pa::PThread->DoPause();
			break;

		case IPC_COMMAND_STOP:
			writeLog_IPC( _T("IPC_COMMAND_STOP") );
			pa::PThread->DoStop( TRUE );
			break;

		case IPC_COMMAND_MANUAL:
			// Stop 모드에서만 실행. 그렇지 않으면 무시.
			if( pa::PPAStatus->GetRunMode() == pa::RUNMODE_STOP )
			{
				subCommandProc( cmd );
			}
			else
			{
				if( cmd.param.sp.s_cmd == IPC_SUBCMD_JOGSTART ||
					cmd.param.sp.s_cmd == IPC_SUBCMD_JOGSTOP ||
					cmd.param.sp.s_cmd == IPC_SUBCMD_SERVO ||
					cmd.param.sp.s_cmd == IPC_SUBCMD_STOP_AUTOCAL_COORDINATE_OFFSET ||
					cmd.param.sp.s_cmd == IPC_SUBCMD_STOP_SA_AUTOCAL_COORDINATE_OFFSET ||
					cmd.param.sp.s_cmd == IPC_SUBCMD_STOP_SA_AUTOCAL_COORDINATE_OFFSET_A ||
					cmd.param.sp.s_cmd == IPC_SUBCMD_STOP_AUTOTEACH_MULTIORG ||
					cmd.param.sp.s_cmd == IPC_SUBCMD_STOP_AUTOTEACH_TOOLPOCKET ||
					cmd.param.sp.s_cmd == IPC_SUBCMD_MAXXLINK_SEND_DATA ||
					cmd.param.sp.s_cmd == IPC_SUBCMD_UPLOAD_PARAM ||
					cmd.param.sp.s_cmd == IPC_SUBCMD_DOWNLOAD_PARAM ||
					cmd.param.sp.s_cmd == IPC_SUBCMD_UPLOAD_SOFTLIMIT ||
					cmd.param.sp.s_cmd == IPC_SUBCMD_DOWNLOAD_SOFTLIMIT ||
					cmd.param.sp.s_cmd == IPC_SUBCMD_STOP_ATC_TEST ||
					cmd.param.sp.s_cmd == IPC_SUBCMD_SEND_SALF ||
					cmd.param.sp.s_cmd == IPC_SUBCMD_SEND_SFSF ||
					cmd.param.sp.s_cmd == IPC_SUBCMD_SEND_WPAR || 
					cmd.param.sp.s_cmd == IPC_SUBCMD_CHANGE_IP_ADDRESS ||
					cmd.param.sp.s_cmd == IPC_SUBCMD_UPLOAD_IP_ADDRESS ||
					cmd.param.sp.s_cmd == IPC_SUBCMD_MOVE_READYPOS_FOR_AUTOCAL ||
					cmd.param.sp.s_cmd == IPC_SUBCMD_SEND_SAVEFLASH)
				{
					subCommandProc( cmd );
				}
			}
			break;
		}

		pa::PPAStatus->SetIpcCommandComplete( TRUE );
	}
	catch( pa::CPException& e ) 
	{
		pa::PPAStatus->SetIpcCommandComplete( TRUE );
	//	pa::PThread->ErrorProc( e );
		pa::PThread->ERROR_PROC( e );
	}
}

void pa::CPIpcServer::subCommandProc( SIpcCommCommand& cmd )
{
	CString strErrMsg;
	CString strLog;
	char	sztemp[32];
	char	szResponse[128];
	double	ftemp;
	DWORD	dwtemp;
	DWORD	dwTimeout;
	DWORD	dwMacroNo;
	int		index = 0;
	CString strTemp;

	switch( cmd.param.sp.s_cmd )
	{
	case IPC_SUBCMD_SEND_COMMAND:	
		// send command 
		memset((void*)szResponse, 0, sizeof(char)*128);
		memset((void*)(pa::PPAStatus->GetThreadState()->szResponseTerminalCommand_), 0, sizeof(char)*128);

		strTemp = hcutil::ASCII_TO_CSTRING( cmd.param.sp.param + sizeof(DWORD) );
		strLog.Format( _T("IPC_SUBCMD_SEND_COMMAND : SEND. %s"), strTemp );
		writeLog_IPC( strLog );

// 		pa::PAMotion->SendCommand( cmd.param.sp.param, szResponse, 127 );
		// dwTimeout = *((DWORD*)(cmd.param.sp.param));
		memcpy((void*)&dwTimeout, (void*)cmd.param.sp.param, sizeof(DWORD));

		pa::PAMotion->SendCommand( cmd.param.sp.param+sizeof(DWORD), szResponse, 127, dwTimeout );

		memcpy((void*)(pa::PPAStatus->GetThreadState()->szResponseTerminalCommand_), szResponse, 127);
	
		strTemp = hcutil::ASCII_TO_CSTRING( szResponse );
		strLog.Format( _T("IPC_SUBCMD_SEND_COMMAND : RECV. %s"),  strTemp );
		writeLog_IPC( strLog );
		break;

	case IPC_SUBCMD_SEND_MDACOMMAND:
		strTemp = hcutil::ASCII_TO_CSTRING( cmd.param.sp.param );
		strLog.Format( _T("IPC_SUBCMD_SEN_MDACOMMAND : %s"), strTemp );
		writeLog_IPC( strLog );
		// line command 
		pa::PAMotion->SendMDACommand( cmd.param.sp.param );
		break;

	case IPC_SUBCMD_SEND_MACRO_COMMAND:
		{
// 			index = 0; 
// 			memcpy((void*)&dwMacroNo, (void*)cmd.param.sp.param, sizeof(DWORD));
// 			index += sizeof(DWORD);
// 			memcpy((void*)&dwTimeout, (void*)(cmd.param.sp.param+index), sizeof(DWORD));
// 			index += sizeof(DWORD);
// 			memset((void*)sztemp, 0, sizeof(char)*32);
// 			memcpy((void*)sztemp, (void*)(cmd.param.sp.param+index), sizeof(char)*30);
// 			// 
// 			pa::PAMotion->SendMotionCommand((pa::CPAAsyncComm::EN_COMMAND)dwMacroNo, FALSE, )
		}
		break;

	case IPC_SUBCMD_SERVO:			
		strLog.Format( _T("IPC_SUBCMD_SERVO : %d-%d"), cmd.param.sp.param[0], cmd.param.sp.param[1] );
		writeLog_IPC( strLog );
		// servo on/off. [axis, on/off] 
		if( cmd.param.sp.param[1] == 0 ) {
			PAMotion->RDISABLE();
		} else {
			PAMotion->RENABLE();
		}
		break;

	case IPC_SUBCMD_JOGSTART:
		// jog start.    [axis, dir, continue/stsep, stepdist]
		memset((void*)sztemp, 0, sizeof(char)*32);
		memcpy((void*)sztemp, (const void*)((char*)cmd.param.sp.param+3), sizeof(char)*5);
		ftemp = atof(sztemp);

		strLog.Format( _T("IPC_SUBCMD_JOGSTART : %d %d %d %.3f"), cmd.param.sp.param[0], cmd.param.sp.param[1], cmd.param.sp.param[2], ftemp );
		writeLog_IPC( strLog );
		pa::PAMotion->JOG(
			(pa::EN_AXIS)(cmd.param.sp.param[0]),					// axis
			(BOOL)(cmd.param.sp.param[1] != 0 ? TRUE : FALSE),		// dir : 1+, 0-
			(BOOL)(cmd.param.sp.param[2] != 0 ? TRUE : FALSE),		// continue/step : 1step, 0cont
			(double)ftemp );										// step dist 
		break;

	case IPC_SUBCMD_JOGSTOP:		
		// jog stop.     [axis]
		pa::PAMotion->JSTOP();
		strLog.Format( _T("IPC_SUBCMD_JOGSTOP : %d"), cmd.param.sp.param[0] );
		writeLog_IPC( strLog );
		break;

	case IPC_SUBCMD_TOOLCLAMP:		
		strLog.Format( _T("IPC_SUBCMD_TOOLCLAMP : %d [0:CLAMP, 1:UNCLAMP"), cmd.param.sp.param[0] );
		writeLog_IPC( strLog );
		// tool clamp.   [unclamp/clamp]
		pa::PAMotion->ToolClamp( (pa::CPAMotion::EN_STATE)( cmd.param.sp.param[0] == 0 ? pa::CPAMotion::CLAMP : pa::CPAMotion::UNCLAMP ) );
		break;

	case IPC_SUBCMD_BLOCKCLAMP:
		strLog.Format( _T("IPC_SUBCMD_BLOCKCLAMP : %d [0:UNCLAMP, 1:CLAMP]"), cmd.param.sp.param[0] );
		writeLog_IPC( strLog );
		// block clamp.  [unclamp/clamp]
		pa::PAMotion->BlockClamp( (pa::CPAMotion::EN_STATE)( cmd.param.sp.param[0]==0 ? pa::CPAMotion::UNCLAMP : pa::CPAMotion::CLAMP ) );
		break;

	case IPC_SUBCMD_MELODY:			
		break;

	case IPC_SUBCMD_ATCDOOR:
		strLog.Format( _T("IPC_SUBCMD_ATCDOOR : %d [0:CLOSE, 1:OPEN]"), cmd.param.sp.param[0] );
		writeLog_IPC( strLog );
		// atcdoor.      [close(0)/open(1)]
		pa::PAMotion->ATCDoor( (pa::CPAMotion::EN_STATE)( cmd.param.sp.param[0]==0 ? pa::CPAMotion::CLOSE : pa::CPAMotion::OPEN ) );
		break;

	case IPC_SUBCMD_TOOL_RESET:
		// tool reset.	[toolNo, maximum time]
		memset((void*)sztemp, 0, sizeof(char)*32);
		memcpy((void*)sztemp, (const void*)((char*)cmd.param.sp.param+1), sizeof(char)*31 );
		dwtemp = (DWORD)atoi(sztemp);

		strLog.Format( _T("IPC_SUBCMD_TOOL_RESET : %d-%d"), cmd.param.sp.param[0], dwtemp );
		writeLog_IPC( strLog );

		pa::PTool->ResetToolUsingTime( cmd.param.sp.param[0], dwtemp );
		break;

	case IPC_SUBCMD_TOOL_SET_MAXIMUM:
		// tool reset.	[toolNo, maximum time]
		memset((void*)sztemp, 0, sizeof(char)*32);
		memcpy((void*)sztemp, (const void*)((char*)cmd.param.sp.param+1), sizeof(char)*31 );
		dwtemp = (DWORD)atoi(sztemp);

		strLog.Format( _T("IPC_SUBCMD_TOOL_SET_MAXIMUM : %d-%d"), cmd.param.sp.param[0], dwtemp );
		writeLog_IPC( strLog );

		pa::PTool->SetToolMaximumTime(cmd.param.sp.param[0], dwtemp); //ResetToolUsingTime( cmd.param.sp.param[0], dwtemp );
		break;

	case IPC_SUBCMD_CLEAR_TOOL_ERR:
		strLog.Format( _T("IPC_SUBCMD_CLEAR_TOOL_ERR : %d"), cmd.param.sp.param[0] );
		writeLog_IPC( strLog );

		pa::PTool->ClearToolError( cmd.param.sp.param[0] );
		break;

	case IPC_SUBCMD_AUTOLOADER_REFILL:
		strLog.Format( _T("IPC_SUBCMD_AUTOLOADER_REFILL") );
		writeLog_IPC( strLog );
		// AutoLoader ReFill. 동작 시작
		pa::PThread->DoAutoLoaderReFill();
		break;

	case IPC_SUBCMD_STOP_AUTOLOADER_REFILL:
		strLog.Format( _T("IPC_SUBCMD_STOP_AUTOLOADER_REFILL") );
		writeLog_IPC( strLog );
		// AutoLoader ReFill. 동작 정지
		pa::PThread->DoStopAutoLoaderReFill();
		break;

	case IPC_SUBCMD_SAVE_AUTOLOAD_CONFIG:
		strLog.Format( _T("IPC_SUBCMD_SAVE_AUTOLOADER_CONFIG") );
		writeLog_IPC( strLog );
		// AutoLoader Config 데이터 저장 
		pa::PAutoLoader->SaveAutoLoaderConfig();
		break;

	case IPC_SUBCMD_UPLOAD_PARAM:
		pa::PPAStatus->GetThreadState()->bCheckStatus = FALSE;
		pa::PPAStatus->GetThreadState()->bIpcUpDownLoadComplete_ = FALSE;
		// Pmac 제어기 파라메타를 PC로 업로드 한다 (param. 0:coord/teaching, 1:option, 2:autoloader)
		switch( (int)cmd.param.sp.param[0] )
		{
		case 0: // coordinate_offset
			strLog.Format( _T("IPC_SUBCMD_UPLOAD_PARAM : coordinate_offset") );
			writeLog_IPC( strLog );
			uploadCoordinateOffset();
			break;
		case 1:	// teaching_point
			strLog.Format( _T("IPC_SUBCMD_UPLOAD_PARAM : teaching_point") );
			writeLog_IPC( strLog );
			uploadTeachingPoint();
			break;
		case 2: // option
			strLog.Format( _T("IPC_SUBCMD_UPLOAD_PARAM : option") );
			writeLog_IPC( strLog );
			uploadOption();
			break;
		case 3: // autoloader teaching_point
			strLog.Format( _T("IPC_SUBCMD_UPLOAD_PARAM : autoloader_teaching_point") );
			writeLog_IPC( strLog );
			uploadAutoLoaderTeachingPoint();
			break;
		case 4:	// using flow sensor and timeout 
			strLog.Format( _T("IPC_SUBCND_UPLOAD_PARAM : flow sernsor data") );
			writeLog_IPC( strLog );
			uploadFlowSensorData();
			break;
		}
		pa::PPAStatus->GetThreadState()->bIpcUpDownLoadComplete_ = TRUE;
		pa::PPAStatus->GetThreadState()->bCheckStatus = TRUE;
		break;

	case IPC_SUBCMD_DOWNLOAD_PARAM:
		pa::PPAStatus->GetThreadState()->bCheckStatus = FALSE;
		pa::PPAStatus->GetThreadState()->bIpcUpDownLoadComplete_ = FALSE;
		// PC에 저장된 제어기 파라메타를 제어기로 다운로드 한다 (param. 0:coord/teaching, 1:option, 2:autoloader)
		switch( (int)cmd.param.sp.param[0] )
		{
		case 0: // coordinate_offset
			strLog.Format( _T("IPC_SUBCMD_DOWNLOAD_PARAM : coordinate_offset") );
			writeLog_IPC( strLog );
			downloadCoordinateOffset();
			break;
		case 1:	// teaching_point
			strLog.Format( _T("IPC_SUBCMD_DOWNLOAD_PARAM : teaching_point") );
			writeLog_IPC( strLog );
			downloadTeachingPoint();
			break;
		case 2: // option
			strLog.Format( _T("IPC_SUBCMD_DOWNLOAD_PARAM : option") );
			writeLog_IPC( strLog );
			downloadOption();
			break;
		case 3: // autoloader teaching_point
			strLog.Format( _T("IPC_SUBCMD_DOWNLOAD_PARAM : autoloader_teaching_point") );
			writeLog_IPC( strLog );
			downloadAutoLoaderTeachingPoint();
			break;
		case 4:	// using flow sensor and timeout 
			strLog.Format( _T("IPC_SUBCMD_DOWNLOAD_PARAM : flow sensor data") );
			writeLog_IPC( strLog );
			downloadFlowSensorData();
			break;
		}
		pa::PAMotion->RND_SAVEFLASH(TRUE);	// 2023.10.30 Save Flash 
		pa::PPAStatus->GetThreadState()->bIpcUpDownLoadComplete_ = TRUE;
		pa::PPAStatus->GetThreadState()->bCheckStatus = TRUE;
		break;

	case IPC_SUBCMD_SAVE_PARAM:
		break;

	case IPC_SUBCMD_UPLOAD_SOFTLIMIT:
		strLog.Format( _T("IPC_SUBCMD_UPLOAD_SWLIMIT") );
		writeLog_IPC( strLog );
		pa::PAMotion->UploadSoftLimit();
		break;

	case IPC_SUBCMD_DOWNLOAD_SOFTLIMIT:
		strLog.Format( _T("IPC_SUBCMD_DOWNLOAD_SWLIMIT") );
		writeLog_IPC( strLog );
		pa::PAMotion->DownloadSoftLimit();
		pa::PAMotion->RND_SAVEFLASH(TRUE);	// 2023.10.30 Save Flash 
		break;

	case IPC_SUBCMD_SAVE_TOOL_TOTAL_TIME:
		strLog.Format( _T("IPC_SUBCMD_SAVE_TOOL_TOTAL_TIME") );
		writeLog_IPC( strLog );
		pa::SAVE_TOTAL_SPINDLE_RUN_TIME();
		break;

		//////////////////////////////////////////////////////////////////////////

	case IPC_SUBCMD_START_AUTOCAL_COORDINATE_OFFSET:
		strLog.Format( _T("IPC_SUBCMD_AUTOCAL_COORDINATE_OFFSET") );
		writeLog_IPC( strLog );
		pa::PThread->DoStartAutoCalCoordinateOffset();
		break;

	case IPC_SUBCMD_STOP_AUTOCAL_COORDINATE_OFFSET:
		strLog.Format( _T("IPC_SUBCMD_STOP_AUTOCAL_COORDINATE_OFFSET") );
		writeLog_IPC( strLog );
		pa::PThread->DoStopAutoCalCoordinateOffset();
		break;

	case IPC_SUBCMD_START_AUTOTEACH_MULTIORG:
		strLog.Format( _T("IPC_SUBCMD_START_AUTOTEACH_MULTIORG") );
		writeLog_IPC( strLog );
		pa::PThread->DoStartAutoTeachMultiOrigin();
		break;

	case IPC_SUBCMD_STOP_AUTOTEACH_MULTIORG:
		strLog.Format( _T("IPC_SUBCMD_STOP_AUTOTEACH_MULTIORG") );
		writeLog_IPC( strLog );
		pa::PThread->DoStopAutoTeachMultiOrigin();
		break;

	case IPC_SUBCMD_START_AUTOTEACH_TOOLPOCKET:
		strLog.Format( _T("IPC_SUBCMD_START_AUTOTEACH_TOOLPOCKET") );
		writeLog_IPC( strLog );
		pa::PThread->DoStartAutoTeachToolPocket();
		break;

	case IPC_SUBCMD_STOP_AUTOTEACH_TOOLPOCKET:
		strLog.Format( _T("IPC_SUBCMD_STOP_AUTOTEACH_TOOLPOCKET") );
		writeLog_IPC( strLog );
		pa::PThread->DoStopAutoTeachToolPocket();
		break;

	case IPC_SUBCMD_CLEANROOM:
		strLog.Format( _T("IPC_SUBCMD_CLEANROOM : %d [0:CLOSE, 1:OPEN]"), cmd.param.sp.param[0] );
		writeLog_IPC( strLog );
		//
		pa::PAMotion->ClearRoom( (cmd.param.sp.param[0] == 0) ? FALSE : TRUE );	
		break;

	case IPC_SUNCMD_MOVE_READYPOS:
		strLog.Format( _T("IPC_SUNCMD_MOVE_READYPOS") );
		writeLog_IPC( strLog );
		//
		PPAStatus->GetThreadState()->SetManualMoving();
		pa::PAMotion->MoveReadyPos();
		PPAStatus->GetThreadState()->ResetManualMoving();
		break;

	case IPC_SUNCMD_MOVE_MANUAL:
		{
			PPAStatus->GetThreadState()->SetManualMoving();
			int id = (int)cmd.param.sp.param[0]; 
			strLog.Format(_T("IPC_SUNCMD_MOVE_MANUAL [%d]"), id);
			writeLog_IPC(strLog);
			pa::PAMotion->MoveManualButton(id);
			PPAStatus->GetThreadState()->ResetManualMoving();
		}
		break; 

	case IPC_SUBCMD_SET_HOME_OFFSET:
		strLog.Format( _T("IPC_SUBCMD_SET_HOME_OFFSET") );
		writeLog_IPC( strLog );
		//
		pa::PAMotion->RND_SUHO();
		break;

	case IPC_SUBCMD_SET_HOME_OFFSET_AB:
		strLog.Format( _T("IPC_SUBCMD_SABHO") );
		writeLog_IPC( strLog );
		//
		pa::PAMotion->RND_SABHO();
		break;

		//////////////////////////////////////////////////////////////////////////
		//
		//////////////////////////////////////////////////////////////////////////

	case IPC_SUBCMD_MAXXLINK_SEND_DATA:
		break;
	
	case IPC_SUBCMD_MAXXLINK_SERVICE:
		break;

	case IPC_SUBCMD_START_SA_AUTOCAL_COORDINATE_OFFSET:
		strLog.Format( _T("IPC_SUBCMD_START_SA_AUTOCAL_COORDINATE_OFFSET") );
		writeLog_IPC( strLog );
		pa::PThread->DoStartAutoCalSingleAbutmentCoordinateOffset();
		break;

	case IPC_SUBCMD_STOP_SA_AUTOCAL_COORDINATE_OFFSET:
		strLog.Format( _T("IPC_SUBCMD_STOP_SA_AUTOCAL_COORDINATE_OFFSET") );
		writeLog_IPC( strLog );
		pa::PThread->DoStopAutoCalSingleAbutmentCoordinateOffset();
		break;

	case IPC_SUBCMD_START_SA_AUTOCAL_COORDINATE_OFFSET_A:
		strLog.Format( _T("IPC_SUBCMD_START_SA_AUTOCAL_COORDINATE_OFFSET_A") );
		writeLog_IPC( strLog );
		pa::PThread->DoStartAutoCalSingleAbutmentCoordinateOffset_A();
		break;

	case IPC_SUBCMD_STOP_SA_AUTOCAL_COORDINATE_OFFSET_A:
		strLog.Format( _T("IPC_SUBCMD_STOP_SA_AUTOCAL_COORDINATE_OFFSET_A") );
		writeLog_IPC( strLog );
		pa::PThread->DoStopAutoCalSingleAbutmentCoordinateOffset_A();
		break;

		//////////////////////////////////////////////////////////////////////////
		// 2017.01.13. 제어기 IP 주소를 변경 한다 
	case IPC_SUBCMD_CHANGE_IP_ADDRESS:
		strLog.Format( _T("IPC_SUBCMD_CHANGE_IP_ADDRESS") );
		writeLog_IPC( strLog );
		{
			EN_CHANGE_IP change_ip = (EN_CHANGE_IP)(cmd.param.sp.param[0]);
			pa::PAMotion->ChangeIPAddress( change_ip );
		}
		break;
	case IPC_SUBCMD_UPLOAD_IP_ADDRESS:
		strLog.Format( _T("IPC_SUBCMD_UPLOAD_IP_ADDRESS") );
		writeLog_IPC( strLog );
		pa::PAMotion->UploadIPAddress();
		break;

		//////////////////////////////////////////////////////////////////////////
		// 2017.01.16. ATC Test 기능 추가 
	case IPC_SUBCMD_START_ATC_TEST:
		strLog.Format( _T("IPC_SUBCMD_START_ATC_TEST") );
		writeLog_IPC( strLog );
		pa::PThread->DoStartATCTest();
		break;
	case IPC_SUBCMD_STOP_ATC_TEST:
		strLog.Format( _T("IPC_SUBCMD_STOP_ATC_TEST") );
		writeLog_IPC( strLog );
		pa::PThread->DoStopATCTest();
		break;

		//////////////////////////////////////////////////////////////////////////
		// 2017.03.24 
	case IPC_SUBCMD_UPLOAD_OPERATION_M28:
		strLog.Format( _T("IPC_SUBCMD_UPLOAD_OPERATION_M28") );
		writeLog_IPC( strLog );
		pa::PAMotion->GWVF( TRUE );
		break;
	case IPC_SUBCMD_DOWNLOAD_OPERATION_M28:
		strLog.Format( _T("IPC_SUBCMD_DOWNLOAD_OPERATION_M28 : %d"), PConfig->pConfig_->nSelectM28Operation );
		writeLog_IPC( strLog );
		pa::PAMotion->SWVF( TRUE, pa::PConfig->pConfig_->nSelectM28Operation );
		break;

		//////////////////////////////////////////////////////////////////////////
		// 2017.06.22 
		//	
	case IPC_SUNCMD_READ_BARCODE:
		strLog.Format( _T("IPC_SUNCMD_READ_BARCODE") );
		writeLog_IPC( strLog );
		{
			int barcode = pa::PAMotion->ReadBarcode();
			strLog.Format( _T("===> barcode is %d"), barcode );
			writeLog_IPC( strLog );
		}
		break;

		//////////////////////////////////////////////////////////////////////////
		// 2017.09.02 
	case IPC_SUBCMD_RESET_ORIGIN:
		strLog.Format( _T("IPC_SUBCMD_RESET_ORIGIN") );
		writeLog_IPC( strLog );
		{
			int axis_no = (int)cmd.param.sp.param[0];
			strLog.Format( _T("reset origin : axis-%d"), axis_no );
			writeLog_IPC( strLog );
			PAMotion->ResetOrigin( (EN_AXIS)axis_no, FALSE );
		}
		break;
	
	case IPC_SUBCMD_RETURN_ITEMS:
		strLog.Format( _T("IPC_SUBCMD_RETURN_ITEMS") );
		writeLog_IPC( strLog );
		
		pa::PThread->DoReturnItems();
		break;

	case IPC_SUBCMD_AUTOLOADER_INIT_POS:
		strLog.Format( _T("IPC_SUBCMD_AUTOLOADER_INIT_POS") );
		writeLog_IPC( strLog );

		// pa::PThread->DoAutoloaderInitPos();
		PAMotion->RND_InitPosALHand(TRUE);
		break;

	case IPC_SUBCMD_SEND_SALF:
		{
			strLog.Format( _T("IPC_SUBCMD_SEND_SALF") );
			writeLog_IPC( strLog );

			int nUsingAirLimitSensor = PConfig->pConfig_->bUsingAirLimitSensor == FALSE ? 0 : 1;
			int nAirLimitInterval = PConfig->pConfig_->nAirLimitInterval;
			int nSensorType = 0; // 항목을 삭제하여 항상 0:Single을 사용한다 (int)pa::MODEL_INFO.GetAirPressureSensorType();
			PAMotion->RND_SALF( TRUE, nUsingAirLimitSensor, nAirLimitInterval, nSensorType );
		}
		break;

	case IPC_SUBCMD_SEND_SFSF:
		{
			strLog.Format( _T("IPC_SUBCMD_SEND_SFSF") );
			writeLog_IPC( strLog );

			int nUsingWaterFlowSensor = PConfig->pConfig_->bUsingFlowSensor == FALSE ? 0 : 1;
			int startTimeout = PConfig->pConfig_->nFlowSensorStartTimeout;
			int sensingTimeout = PConfig->pConfig_->nFlowSensorTimeout;
			PAMotion->RND_SFSF( TRUE, nUsingWaterFlowSensor, startTimeout, sensingTimeout);
		}
		break;

	case IPC_SUBCMD_SEND_WPAR:
		{
			strLog.Format( _T("IPC_SUBCMD_SEND_WPAR") );
			writeLog_IPC( strLog );

			BOOL bUsingSpindleAirPurge = PConfig->pConfig_->bUsingSpindleAirPurge;
			int nPurgeAirHoldTime = (bUsingSpindleAirPurge == TRUE) ? PConfig->pConfig_->nPurgeAirHoldTime : 0;
			PAMotion->RND_WPAR( TRUE, nPurgeAirHoldTime );
		}
		break;

	case IPC_SUBCMD_MOVE_READYPOS_FOR_AUTOCAL:
		strLog.Format( _T("IPC_SUBCMD_MOVE_READYPOS_FOR_AUTOCAL") );
		writeLog_IPC( strLog );
		pa::PThread->DoMoveReadyPosForAutoCal();
		break;

	case IPC_SUBCMD_SEND_SAVEFLASH:		// 2023.10.30 
		strLog.Format(_T("IPC_SUBCMD_SEND_SAVEFLASH"));
		writeLog_IPC(strLog);
		PAMotion->RND_SAVEFLASH(TRUE);
		break;

	case IPC_SUBCMD_START_AUTOLOADER_LONGRUN_TEST:	// 2024.11.27 
		strLog.Format(_T("IPC_SUBCMD_START_AUTOLOADER_LONGRUN_TEST"));
		writeLog_IPC(strLog);
		pa::PThread->RunStartAutoloaderLongRunTest();
		break;
	case IPC_SUBCMD_STOP_AUTOLOADER_LONGRUN_TEST: // 2024.11.27 
		strLog.Format(_T("IPC_SUBCMD_STOP_AUTOLOADER_LONGRUN_TEST"));
		writeLog_IPC(strLog);
		pa::PThread->RunStopAutoloaderLongRunTest();
		break; 
	}
}

//////////////////////////////////////////////////////////////////////////

void pa::CPIpcServer::uploadCoordinateOffset()
{
	for( int i = 0; i<pa::COORD_NUM; i++ ) 
	{
		pa::PAMotion->RCFG( (pa::EN_COORDINATE)i );
		Sleep(1);
	}
}

void pa::CPIpcServer::uploadTeachingPoint()
{
	DWORD dw = GetTickCount();
	for( int i = 0; i<pa::TEACHING_POINT_NUM; i++ ) 
	{
		pa::PAMotion->RTCP( (pa::EN_TEACHING_POINT)i );
		Sleep(1);
	}
}

void pa::CPIpcServer::uploadOption()
{
	pa::PAMotion->RZOO();	// 	OPTION_ZAXIS_ORIGIN_OFFSET = 0,	// double
	Sleep(1);
	pa::PAMotion->RTHS();	// 	OPTION_TOOL_SENSING_HIGHSPEED,	// double
	Sleep(1);
	pa::PAMotion->RTLS();	// 	OPTION_TOOL_SENSING_LOWSPEED,	// double
	Sleep(1);
	pa::PAMotion->RTMG();	//	OPTION_TOOL_SENSING_MARGIN		// double
	Sleep(1);
	// 2017.01.11
	pa::PAMotion->RTPPO();	//	OPTION_TOOL_POCKET_PUT_OFFSET	// double 
	Sleep(1);
}

void pa::CPIpcServer::uploadFlowSensorData()
{

}

void pa::CPIpcServer::uploadAutoLoaderTeachingPoint()
{
	pa::PAMotion->RALP();	// AutoLoader TeachingPoint 데이터를 업로드 한다 
}

//////////////////////////////////////////////////////////////////////////

void pa::CPIpcServer::downloadCoordinateOffset()
{
	for( int i = 0; i<pa::COORD_NUM; i++ ) {
		pa::PAMotion->WCFG( (pa::EN_COORDINATE)i, pa::PConfig->pConfig_->fCoordOffset[i] );

		//////////////////////////////////////////////////////////////////////////
		// logging 
		CString strLog;
		strLog.Format( _T("[G%d] %.3f, %.3f, %.3f, %.3f, %.3f"),
			53+i, 
			pa::PConfig->pConfig_->fCoordOffset[i][pa::AXIS_X],
			pa::PConfig->pConfig_->fCoordOffset[i][pa::AXIS_Y],
			pa::PConfig->pConfig_->fCoordOffset[i][pa::AXIS_Z],
			pa::PConfig->pConfig_->fCoordOffset[i][pa::AXIS_A],
			pa::PConfig->pConfig_->fCoordOffset[i][pa::AXIS_B] );
		P_LOG->WriteLog_EXT( strLog );
		//////////////////////////////////////////////////////////////////////////
	}
}

void pa::CPIpcServer::downloadTeachingPoint()
{
	for( int i = 0; i<pa::TEACHING_POINT_NUM; i++ ) 
	{
		pa::PAMotion->WTCP( (pa::EN_TEACHING_POINT)i );	

		//////////////////////////////////////////////////////////////////////////
		// logging 
		CString strLog;
		strLog.Format( _T("[TP-%d] %.3f %.3f %.3f %.3f %.3f"), 
			i,
			pa::PConfig->pConfig_->fTeachingPoint[i][pa::AXIS_X],
			pa::PConfig->pConfig_->fTeachingPoint[i][pa::AXIS_Y],
			pa::PConfig->pConfig_->fTeachingPoint[i][pa::AXIS_Z],
			pa::PConfig->pConfig_->fTeachingPoint[i][pa::AXIS_A],
			pa::PConfig->pConfig_->fTeachingPoint[i][pa::AXIS_B] );
		P_LOG->WriteLog_EXT( strLog );
		//////////////////////////////////////////////////////////////////////////
	}
}

void pa::CPIpcServer::downloadOption()
{
	pa::PAMotion->WZOO( pa::PConfig->pConfig_->fOptionData[0] );		// 	OPTION_ZAXIS_ORIGIN_OFFSET = 0,	// double
	pa::PAMotion->WTHS( (int)pa::PConfig->pConfig_->fOptionData[1] );	// 	OPTION_TOOL_SENSING_HIGHSPEED,	// double
	pa::PAMotion->WTLS( (int)pa::PConfig->pConfig_->fOptionData[2] );	// 	OPTION_TOOL_SENSING_LOWSPEED,	// double
	pa::PAMotion->WTMG( pa::PConfig->pConfig_->fOptionData[3] );		//	OPTION_TOOL_SRNSING_MARGIB		// double 
	// 2017.01.11 
	pa::PAMotion->WTPPO( pa::PConfig->pConfig_->fOptionData[OPTION_TOOL_POCKET_PUT_OFFSET] );	// double 

	//////////////////////////////////////////////////////////////////////////
	// logging 
	CString strLog;
	strLog.Format( _T("OPTION_1 : %.3f"), pa::PConfig->pConfig_->fOptionData[0] );
	P_LOG->WriteLog_EXT( strLog );
	strLog.Format( _T("OPTION_2 : %d"), (int)pa::PConfig->pConfig_->fOptionData[1] );
	P_LOG->WriteLog_EXT( strLog );
	strLog.Format( _T("OPTION_3 : %d"), (int)pa::PConfig->pConfig_->fOptionData[2] );
	P_LOG->WriteLog_EXT( strLog );
	strLog.Format( _T("OPTION_4 : %.3f"), pa::PConfig->pConfig_->fOptionData[3] );
	P_LOG->WriteLog_EXT( strLog );
	// 2017.01.11
	strLog.Format( _T("OPTION_5 : %.3f"), pa::PConfig->pConfig_->fOptionData[4] );
	P_LOG->WriteLog_EXT( strLog );
	//////////////////////////////////////////////////////////////////////////
}

void pa::CPIpcServer::downloadFlowSensorData()
{
	
}

void pa::CPIpcServer::downloadAutoLoaderTeachingPoint()
{
	pa::PAMotion->WALP();	// AutoLoader TeachingPoint를 다운로드 한다 

	//////////////////////////////////////////////////////////////////////////
	// logging 
	CString strLog;
	for( int i = 0; i<pa::AUTOLOADER_TP_NUM; i++ ) 
	{
		strLog.Format( _T("%s : %.3f"), 
			pa::STR_AUTOLOADER_TEACHING_POINT_NAME[i],
			pa::PAutoLoader->GetAutoLoaderConfig()->fTeachingPoint_[i] );
		P_LOG->WriteLog_EXT( strLog );
	}
	//////////////////////////////////////////////////////////////////////////
}

//////////////////////////////////////////////////////////////////////////

void pa::CPIpcServer::writeLog_IPC( LPCTSTR logMsg )
{
	P_LOG->WriteLog( CLog::TYPE_IPC, 0, logMsg );
}

