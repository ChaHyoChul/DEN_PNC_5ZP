#include "StdAfx.h"
#include "PThread.h"
#include "HomeDlg.h"
#include "math.h"
#include "AutoCalDlg.h"

//////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////

#define SEND_CMD_MDA(StepVar, StepNo, NextStepNo, LineCmd)					\
	case StepNo:															\
		PAMotion->MDA(FALSE, LineCmd);										\
		Sleep(300);															\
		StepVar = NextStepNo;												\
		break;																\

#define MOVE_DNE_MDA(StepVar, StepNo, NextStepNo)							\
	case StepNo:															\
		if( PAMotion->MotionDone(CPAAsyncComm::CMD_RND_MDA, TRUE) )			\
			StepVar = NextStepNo;											\
		break;																\
/*
#define MOVE_DNE_Mxxx(StepVar, StepNo, NextStepNo, Mxxx)					\
	case StepNo:															\
		if( PAMotion->MotionDone(Mxxx, TRUE) )								\
			StepVar = NextStepNo;											\
	break;																	\
*/
#define MOVE_DNE_Mxxx(StepVar, StepNo, NextStepNo, Mxxx)					\
	case StepNo:															\
		if( PAMotion->MotionDone(Mxxx, FALSE) )								\
			StepVar = NextStepNo;											\
	break;																	\


#define SEND_STREAM_CMD(StepVar, StepNo, NextStepNo, StreamCmd, WaitCmd)	\
	case StepNo:															\
		PAMotion->SendStreamCommand(StreamCmd, TRUE);						\
		PAMotion->SendStreamCommand(WaitCmd, TRUE);							\
		Sleep(100);															\
		StepVar = NextStepNo;												\
		break;																\

#define MOVE_DNE_STREAM(StepVar, StepNo, NextStepNo)						\
	case StepNo:															\
		if( PAMotion->SendStreamCommand("?\r\n", FALSE) == 0 )				\
			StepVar = NextStepNo;											\
		Sleep(100);															\
		break;

#define TO_G54(axis, val) ( val - (PConfig->pConfig_->fCoordOffset[pa::COORD_G54][axis]) )	

//////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////

/*
	TCHAR	*PATH = _T("/Flash Disk/rnd");	//_T("/SD Card/EPNC/rnd")
	FILE *pf = _tfopen( PATH, _T("wb") );

	if( pf == NULL )
		return ;

	fwrite( (void*)&(PPAStatus->GetThreadState()->dwTOTAL_SPINDLE_RUN_TIME), 1, sizeof(DWORD), pf );

	fclose( pf ); pf = NULL;
*/

void pa::CPThread::WRITE_TOOL_INFO( int tool_no, double tool_length, int tool_length_update_flag )
{
	struct STemp
	{
		int i;
		double f;
		int j;
	};

	TCHAR	*PATH = TOOL_INFO_PATH;
	FILE* pf = _tfopen( PATH, _T("wb") );
	STemp s;
	s.i = tool_no;
	s.f = tool_length;
	s.j = tool_length_update_flag;

	if( pf==NULL )
		return ;

	fwrite( (void*)&s, 1, sizeof(STemp), pf );

	fclose( pf ); pf = NULL;
}

void pa::CPThread::READ_TOOL_INF0( int* tool_no, double* tool_length, int* tool_length_update_flag )
{
	struct STemp
	{
		int i;
		double f;
		int j;
	};

	TCHAR	*PATH = TOOL_INFO_PATH;
	FILE* pf = _tfopen( PATH, _T("rb") );
	STemp s;

	if( pf == NULL ) {
		*tool_no = 0;
		*tool_length = 0.0;
		*tool_length_update_flag = 0;
		return ;
	}

	fread( (void*)&s, 1, sizeof(STemp), pf );

	*tool_no = s.i;
	*tool_length = s.f;
	*tool_length_update_flag = s.j;

	fclose( pf ); pf = NULL;
}

//////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////

pa::CPThread::CPThread(void)
{
	InitializeCriticalSection( &cs_ );

	for( int i = 0; i<RUNMODE_NUM; i++ ) {
		nStep_[i] = 0;
	}

	nStartLineNo_			= 0;
	bIsPressStopButton_		= FALSE;
	bIsSensingExistBlock_	= FALSE;
	bIsNeedBlockLoading_	= FALSE;
	bIsNeedBlockUnloading_	= FALSE;
	hasRescanForRefill_		= FALSE;

	hPrevRunMode_			= RUNMODE_NUM;
	PREV_SPINDLE_AIR_PURGE_	= -1;
	nCurrSpindleAirPurge_	= 0;
// 	dwSpindleAirPurgeOffTime_ = 0;

	nToolErrorHandlingCode_	= -1;

	bIsToolError_ = FALSE;
	bIsEMOError_ = FALSE;
}

pa::CPThread::~CPThread(void)
{
	DeleteCriticalSection( &cs_ );
	Destoy();
}

BOOL pa::CPThread::Initialize( DWORD dwCycleTime, CString& strErrMsg )
{
	if( !Create( dwCycleTime, IThread::ThreadType_Continue, NULL, 0 ) ) {
		strErrMsg.Format( _T("create thread error for pa::CPThread") );
		return FALSE;
	}

	try {
		if( PPAAsyncComm[0]->GetConnectState() == pa::CONNECT_STATUS_CONNECTED ||
			PPAAsyncComm[1]->GetConnectState() == pa::CONNECT_STATUS_CONNECTED ) 
		{
// 			change_external_button_led( pa::RUNMODE_STOP );
		}
	}
	catch( CPException& e ) {
		PPAAsyncComm[0]->Close();
		PPAAsyncComm[1]->Close();
	}

	PPAStatus->GetThreadState()->bCheckStatus = TRUE;

	change_external_button_led( pa::RUNMODE_STOP );		// LED 상태를 Stop 로 만든다 

	changeRunMode( pa::RUNMODE_STOP, TRUE );

	return TRUE;
}

void pa::CPThread::Destoy()
{
	Stop();
}

//////////////////////////////////////////////////////////////////////////

// 초기화 하기 전, autoloader의 각 센서 상태를 checking 한다 
pa::EN_PNC_ERR pa::CPThread::checkAutoloaderStartInterlock()
{
// #ifdef _USE_PMAC_
// 	// 1. 블록 로더가 블록을 가지고 있는지 확인 
// 	if( PState->GetPmacState()->nOut24_BlockLoader_PNC_Gripper_Grip ||
// 		PState->GetPmacState()->nIn26_BlockLoader_Gripper_Grip )
// 	{
// 		return PNC_ERR_AutoLoader_Interlock_GripBlock;
// 	}
// 
// 	// 2. 블록 로더의 암이 전진되어 있는지 
// 	if( PState->GetPmacState()->nIn24_BlockLoader_EXT_ARM ) 
// 	{
// 		return PNC_ERR_AutoLoader_Interlock_ExtArm;
// 	}
// 
// 	// 3. 블록 로더가 PNC 쪽으로 향하고 있는지 확인 
// 	if( PState->GetPmacState()->nIn30_BlockLoader_ROT_ARM_ToPNC ) 
// 	{
// 		return PNC_ERR_AutoLoader_Interlock_RotPNC;
// 	}
// #endif
	return PNC_ERR_NONE;
}

//////////////////////////////////////////////////////////////////////////

void pa::CPThread::DoInit()
{
	if( PPAStatus->GetRunMode() == pa::RUNMODE_STOP ) {
		changeRunMode( pa::RUNMODE_INIT, TRUE );
	}
	else {
		// 에러 
		throw CPException( ERR_PNC, PNC_ERR_INVALID_RUNMODE, _T("pa::CPThread::DoInit(1)") );
	}
}

void pa::CPThread::DoStop( BOOL bUseToStop )
{
	bIsPressStopButton_ = TRUE;

	if( bUseToStop == TRUE ) {
		changeRunMode( pa::RUNMODE_TOSTOP, TRUE );
	} else {
		changeRunMode( pa::RUNMODE_STOP, TRUE );
	}
}

void pa::CPThread::DoPause()
{
//	if( PPAStatus->GetRunMode() == pa::RUNMODE_RUN ) {
//		changeRunMode( pa::RUNMODE_PAUSE, TRUE );
//	}
//	else {
//		// 에러 
//		CString strEx;
//		strEx.Format( _T("pa::CPThread::DoPause(1) - %d"), PPAStatus->GetRunMode() );
// 		throw CPException( ERR_PNC, PNC_ERR_INVALID_RUNMODE, _T("pa::CPThread::DoPause(1)") );
//		throw CPException( ERR_PNC, PNC_ERR_INVALID_RUNMODE, strEx );
//	}

	EnterCriticalSection(&cs_);

	EN_RUNMODE runMode = PPAStatus->GetRunMode();

	if (runMode == pa::RUNMODE_PAUSE) 
	{

	}
	else if (runMode == pa::RUNMODE_RUN) 
	{
		changeRunMode( pa::RUNMODE_PAUSE, TRUE );
	}
	else 
	{
		LeaveCriticalSection(&cs_);
		// 에러 
		CString strEx;
		strEx.Format( _T("pa::CPThread::DoPause(1) - %d"), PPAStatus->GetRunMode() );
		throw CPException( ERR_PNC, PNC_ERR_INVALID_RUNMODE, strEx );
	}

	LeaveCriticalSection(&cs_);
}

// nStartLineNo는 1부터 사용 
// - 제어기에서 응답으로 오는 라인 번호가 1부터 시작 
// - thread state의 nCurrentNCCodeStepNo를 StartLineNo-1로 초기화 
// - 이 후 update status에서 제어기의 line number를 읽으면, 두 값을 더해서 nCurrentNCCodeStepNo 관리 
void pa::CPThread::DoRun( int nStartLineNo, BOOL bRestoreBeforeRun )
{
	bIsPressStopButton_		= FALSE;
	bIsNeedBlockLoading_	= FALSE;
	bIsNeedBlockUnloading_	= FALSE;
	
	bIsSensingExistBlock_	= FALSE;

	SET_ERROR_LINENO( 0 );

	if( nStartLineNo <= 1 ) {
		nStartLineNo = 1;
	}

	pa::PPAStatus->GetThreadState()->nPauseByDoorOpen = 0;	// 변수 초기화 

	if( PPAStatus->GetRunMode() == pa::RUNMODE_PAUSE )
	{
		// pa 제어기로 이어서 실행 명령을 전송한다 
		PAMotion->CONTINUE();
		Sleep( 500 );
		// RunMode로 변경하고,
		changeRunMode( RUNMODE_RUN, FALSE );
	}
	else if( PPAStatus->GetRunMode() == RUNMODE_STOP )
	{
		pa::PPAStatus->GetThreadState()->bIsPauseAirLimit_ = FALSE;		// 에어 리밋 에러 때문에 멈추었을면 TRUE

		PPAStatus->GetThreadState()->nStartingNCCodeStepNo	= nStartLineNo - 1;
		PPAStatus->GetThreadState()->nCurrentNCCodeStepNo	= nStartLineNo - 1;
		PPAStatus->GetThreadState()->nNumberOfPreparingStep = 0;

		nStartLineNo_		= nStartLineNo;
		bRestoreBeforeRun_	= bRestoreBeforeRun;

		if( nStartLineNo_ == 1 ) {
			// 시작 라인이 1이면, PNCFile의 WorkLine을 초기화 한다 
			PNCFile->ResetWorkLine();
		}

		//////////////////////////////////////////////////////////////////////////
		// 블록 로딩이 필요한지 확인한다
		//////////////////////////////////////////////////////////////////////////
#ifdef _USE_AUTOLOADER_
		if( nStartLineNo == 1 ) 
		{
			// 처음부터 실행. AutoLoader를 사용하면 블록을 로딩  
			bIsNeedBlockLoading_ = PAutoLoader->IsUsingAutoLoader();
		}
		else 
		{
			// NC 파일이 열려 있는지 확인 
			if( PPAStatus->GetThreadState()->bIsOpenNCFile == FALSE ) {
				// 에러. 이어서 실행할 NC 파일이 Open 되어 있지 않음 
				throw CPException( ERR_PNC, PNC_ERR_NOT_OPENED_NCFIEL_FOR_CONTINUE, _T("pmac::CThread::DoRun(1)") );
			}

			// 이어서 실행. 블록이 감지 되지 않으면 에러 
			bIsNeedBlockLoading_ = FALSE;
			if( PConfig->pConfig_->bUsingDetectBlock && ( PPAStatus->GetPAStatus()->bInput[pa::IN20017_DetectedBlock] == FALSE ) ) {
				// 에러. 이어서 실행할 블록이 없음 
				throw CPException( ERR_PNC, PNC_ERR_NO_BLOCK_FOR_CONTINU_RUN, _T("pmac::CPThread::DoRun(2)") );
			}
		}

		// AutoLoader를 사용하지 않을 경우, FALSE로 만든다 
		if( PAutoLoader->IsUsingAutoLoader() == FALSE ) {
			bIsNeedBlockLoading_ = FALSE;
		}

#else 
		bIsNeedBlockLoading_ = FALSE;
#endif

		if (PAutoLoader->IsUsingAutoLoader() && !PAutoLoader->IsThisNCFileValid(pa::PPAStatus->GetThreadState()->hNCFileInfo.file_name)) {
			changeRunMode( pa::RUNMODE_TOSTOP, TRUE );
		} else {
			changeRunMode( pa::RUNMODE_TORUN, TRUE );
		}
	} 
	else {
		// 에러. 잘못된 모드 변경
		throw CPException( ERR_PNC, PNC_ERR_INVALID_RUNMODE, _T("pmac::CPThread::DoRun(4)") );
	}
}

// AutoLoader의 ReFill 동작 
void pa::CPThread::DoAutoLoaderReFill()
{
	PAutoLoader->ResetAutoLoaderItemNumberState();

	// 블록 감지 센서를 비활성화 한다 
	bIsSensingExistBlock_ = FALSE;

	// 
	nStep_[RUNMODE_RUN] = 10000;	// 10000번이 AutoLoader의 ReFill 기능 
	changeRunMode( RUNMODE_RUN, FALSE );
}

void pa::CPThread::DoStopAutoLoaderReFill()
{
	changeRunMode( RUNMODE_STOP, TRUE );
}

void pa::CPThread::DoReturnItems()
{
	// PAMotion->MoveReadyPos();
	bIsSensingExistBlock_ = FALSE;

	nStep_[RUNMODE_RUN] = 14000;	// 10000번이 AutoLoader의 ReFill 기능 
	changeRunMode( RUNMODE_RUN, FALSE );
}
//////////////////////////////////////////////////////////////////////////

void pa::CPThread::DoStartAutoCalCoordinateOffset()
{
	nStep_[RUNMODE_RUN] = 50000;			// 50000번이 AutoCal CoordinateOffset 
	changeRunMode( RUNMODE_RUN, FALSE );
}

void pa::CPThread::DoStopAutoCalCoordinateOffset()
{	
	//////////////////////////////////////////////////////////////////////////
	// 매크로 정지 
	PAMotion->STOP();
	Sleep(10);
	PAMotion->STOP();
	Sleep(10);
	PAMotion->HALT();
	Sleep(10);
	PAMotion->HALT();
	//////////////////////////////////////////////////////////////////////////
	changeRunMode( RUNMODE_STOP, TRUE );
}


void pa::CPThread::DoStartAutoTeachMultiOrigin()
{
	nStep_[RUNMODE_RUN] = 56000;	// 56000번이 AutoCal CoordinateOffset 
	changeRunMode( RUNMODE_RUN, FALSE );
}

void pa::CPThread::DoStopAutoTeachMultiOrigin()
{
	//////////////////////////////////////////////////////////////////////////
	// 매크로 정지 
	PAMotion->STOP();
	Sleep(10);
	PAMotion->STOP();
	Sleep(10);
	PAMotion->HALT();
	Sleep(10);
	PAMotion->HALT();
	//////////////////////////////////////////////////////////////////////////
	changeRunMode( RUNMODE_STOP, TRUE );
}

void pa::CPThread::DoStartAutoTeachToolPocket()
{
	nStep_[RUNMODE_RUN] = 52000;	// 52000 ~ 54000번이 Auto Teaching for Tool Pocket 
	changeRunMode( RUNMODE_RUN, FALSE );
}

void pa::CPThread::DoStopAutoTeachToolPocket()
{
	//////////////////////////////////////////////////////////////////////////
	// 매크로 정지
	PAMotion->STOP();
	Sleep(10);
	PAMotion->STOP();
	Sleep(10);
	PAMotion->HALT();
	Sleep(10);
	PAMotion->HALT();
	Sleep(10);
	//////////////////////////////////////////////////////////////////////////
	changeRunMode( RUNMODE_STOP, TRUE );
}


void pa::CPThread::DoStartAutoCalSingleAbutmentCoordinateOffset()
{
	nStep_[RUNMODE_RUN] = 58000;	// 58000 ~ 59999 
	changeRunMode( RUNMODE_RUN, FALSE );
}

void pa::CPThread::DoStopAutoCalSingleAbutmentCoordinateOffset()
{
	//////////////////////////////////////////////////////////////////////////
	// 매크로 정지
	PAMotion->STOP();
	Sleep(10);
	PAMotion->STOP();
	Sleep(10);
	PAMotion->HALT();
	Sleep(10);
	PAMotion->HALT();
	Sleep(10);
	//////////////////////////////////////////////////////////////////////////
	changeRunMode( RUNMODE_STOP, TRUE );
}

void pa::CPThread::DoStartAutoCalSingleAbutmentCoordinateOffset_A()
{
	nStep_[RUNMODE_RUN] = 60000;	// 60000 ~ 61999 
	changeRunMode( RUNMODE_RUN, FALSE );
}

void pa::CPThread::DoStopAutoCalSingleAbutmentCoordinateOffset_A()
{
	//////////////////////////////////////////////////////////////////////////
	// 매크로 정지
	PAMotion->STOP();
	Sleep(10);
	PAMotion->STOP();
	Sleep(10);
	PAMotion->HALT();
	Sleep(10);
	PAMotion->HALT();
	Sleep(10);
	//////////////////////////////////////////////////////////////////////////
	changeRunMode( RUNMODE_STOP, TRUE );
}

void pa::CPThread::DoStartATCTest()
{
	nStep_[RUNMODE_RUN] = 62000;	// 62000 ~ 62999 
	changeRunMode( RUNMODE_RUN, FALSE );
}

void pa::CPThread::DoStopATCTest()
{
	//////////////////////////////////////////////////////////////////////////
	// 매크로 정지
	PAMotion->STOP();
	Sleep(10);
	PAMotion->STOP();
	Sleep(10);
	PAMotion->HALT();
	Sleep(10);
	PAMotion->HALT();
	Sleep(10);
	//////////////////////////////////////////////////////////////////////////
	changeRunMode( RUNMODE_STOP, TRUE );
}

//////////////////////////////////////////////////////////////////////////
// index 번째 NC File을 Open 한다  
BOOL pa::CPThread::OpenNCFile( int nNCFileIndex, CString& strErrMsg )
{
	PPAStatus->GetThreadState()->bIsFileOpening = TRUE;

	SNCFileInfo* pInfo = PNCFileMgr->GetNCFileInfo( nNCFileIndex );

	ASSERT( pInfo );

	CString strFilePath;

	strFilePath.Format( _T("%s\\%s"), NCFILE_PATH, pInfo->file_name );

	// 2015.09.10 Open 함수 테스트 
	/*
	if( !PNCFile->Open( strFilePath, strErrMsg ) ) {
		PState->GetThreadState()->bIsFileOpening = FALSE;
		return FALSE;
	}
	*/

	// Open2 함수 내부에서 while loop 사용. 
	// 시간이 오래 걸림 
	if( !PNCFile->Open2( strFilePath, strErrMsg ) ) {
		PPAStatus->GetThreadState()->bIsFileOpening = FALSE;
		return FALSE;
	}
// 	if( !PNCFile->Open(strFilePath, strErrMsg ) ) {
// 		PPAStatus->GetThreadState()->bIsFileOpening = FALSE;
// 		return FALSE;
// 	}

	// 열린 NC File의 총 라인수를 저장 
	int nNumTotalLines = PNCFile->GetNumTotalLines();
	
	// NCFileMgr에 현재 작업파일 인덱스 저장 
	PNCFileMgr->SetCurrentWorkIndex( nNCFileIndex, FALSE );

	// PState에 현재 작업 파일 정보 복사 
	PPAStatus->SetNCFileInfo( nNCFileIndex );

	// NC File 정보에 총 라인 수를 저장한다
	PPAStatus->SetNCFileTotalLine( nNumTotalLines, TRUE );

	// 
	PPAStatus->GetThreadState()->bIsFileOpening = FALSE;

	return TRUE;
}

// NC File을 Close 한다 
void pa::CPThread::CloseNCFile()
{
	//
	PNCFile->Close();

	// 
	PNCFileMgr->SetNCFileSelect( PNCFileMgr->GetCurrentWorkNCFileIndex(), 0, TRUE );

	// NCFileMgr에 현재 작업파일 인덱스 초기화 
	PNCFileMgr->SetCurrentWorkIndex( -1, FALSE );

	// PState에 현재 작업 파일 정보 초기화 
	PPAStatus->ResetNCFileInfo();

}

// 에러 메시지를 찾아서 pThreadState_->szErrorMessage[128] 에 저장한다 
void pa::CPThread::errorProc(CPException& e)
{
	CString strErrType(_T(""));
	CString strErrCode(_T(""));
	CString strErrMssg(_T(""));
	int		nErrorTypeIsAlarm;
	BOOL bLogging = TRUE;

	hBackupExecpt_ = e;

	memset((void*)PPAStatus->GetThreadState()->szErrorType, 0, sizeof(TCHAR)*64 );
	memset((void*)PPAStatus->GetThreadState()->szErrorCode, 0, sizeof(TCHAR)*128 );
	memset((void*)PPAStatus->GetThreadState()->szErrorMessage, 0, sizeof(TCHAR)*512 );
	nErrorTypeIsAlarm = 0;

	switch( e.hErr )
	{
		// 연결 끊김. Solutuon/Comment 없음 
	case pa::ERR_NOTCONNECT:		
		//PState->GetThreadState()->bConnectedPmac = FALSE;
		strErrType.Format( _T("ERR_NOTCONNECT") );
		strErrCode.Format( _T("not connected pa controller") );
		break;

		// 명령에 대한 응답 없음. nErrCode는 명령 인덱스 
	case pa::ERR_TIMEOUT:
		strErrType.Format( _T("ERR_TIMEOUT") );
		{
			TCHAR szTempCommand[64];
			hcutil::ASCII_TO_UNICODE( CPAAsyncComm::STR_COMMAND[e.nErrCode], szTempCommand, 64 );
			strErrCode.Format( _T("command is %s"), szTempCommand );
		}
		break;

	case pa::ERR_SOCKET:			
		strErrType.Format( _T("ERR_SOCKET") );
		pa::GET_SOCKET_ERROR_MESSAGE( e.nErrCode, strErrCode );
		strErrCode.Format( _T("%d"), e.nErrCode );
		break;

	case ERR_RND_CMD:
		pa::GET_PA_ERROR_MESSAGE( (int)e.hErr, e.nErrCode, strErrType, nErrorTypeIsAlarm, strErrCode, strErrMssg );

		memset((void*)CPAAsyncComm::SZ_RND_ERR_MSG, 0, sizeof(TCHAR)*256);
		break;

	case ERR_PNC:
		pa::GET_PA_ERROR_MESSAGE( (int)e.hErr, e.nErrCode, strErrType,  nErrorTypeIsAlarm, strErrCode, strErrMssg );
		break;

	case ERR_PA_STREAM:
		strErrType.Format( _T("STREAM") );
		pa::GET_PA_ERROR_MESSAGE( (int)e.hErr, e.nErrCode, strErrType, nErrorTypeIsAlarm,  strErrCode, strErrMssg );
		break;

	default:
		strErrType.Format( _T("unknown [%d]"), e.hErr );
		strErrCode.Format( _T("unknown error [%d]"), e.nErrCode );
		break;
	}

	//////////////////////////////////////////////////////////////////////////
	pa::PPAStatus->GetThreadState()->nErrorType		= e.hErr;
	pa::PPAStatus->GetThreadState()->nErrorCode		= e.nErrCode;

	CString strTmp[2];
	strTmp[0] = strErrCode.GetLength() > 126 ? strErrCode.Left(126) : strErrCode;
	strTmp[1] = strErrMssg.GetLength() > 512 ? strErrMssg.Left(512) : strErrMssg;

	_stprintf_s( PPAStatus->GetThreadState()->szErrorType, 63, _T("%s"), (LPCTSTR)strErrType );
	PPAStatus->GetThreadState()->nErrorTypeIsAlarm = nErrorTypeIsAlarm;
	_stprintf_s( PPAStatus->GetThreadState()->szErrorCode, 127, _T("%s [%d]"), strTmp[0], e.nErrCode );
	_stprintf_s( PPAStatus->GetThreadState()->szErrorMessage, 513, _T("%s\n\n%s"), strTmp[1], e.strComment );

	//////////////////////////////////////////////////////////////////////////

	//////////////////////////////////////////////////////////////////////////
	// log 
	if( TRUE )
	{
		writeLog_EXT( PPAStatus->GetThreadState()->szErrorType );
		writeLog_EXT( PPAStatus->GetThreadState()->szErrorCode );
		writeLog_EXT( PPAStatus->GetThreadState()->szErrorMessage );

		writeLog_Error(
			PPAStatus->GetThreadState()->szErrorType,
			PPAStatus->GetThreadState()->szErrorCode,
			PPAStatus->GetThreadState()->szErrorMessage
		);

		// DW_SEND_RUNNING_COMMAND[], DE_RECV_RUNNING_COMMAND[] 시간을 로그 파일에 저장한다 
		CString strLog;
		writeLog_AutoCal( _T("COMMAND Send-Recv Time"), FALSE );
		for( int i = 0; i<pa::CPAAsyncComm::CMD_NUM; i++ )
		{
			strLog.Format( _T("[%02d] SEND[%d] RECV[%d] %d %d"), 
				i, 
				pa::CPAAsyncComm::DW_SEND_RUNNING_COMMAND[i],
				pa::CPAAsyncComm::DW_RECV_RUNNING_COMMAND[i],
				pa::CPAAsyncComm::DW_RECV_RUNNING_COMMAND[i] - pa::CPAAsyncComm::DW_SEND_RUNNING_COMMAND[i],
				pa::CPAAsyncComm::DW_SEND_RECV_MAX[i] );
			writeLog_EXT( strLog );
		}

		// 제어기 상태 데이터를 로그 파일에 저장한다 
		logging_pa_status();
	}

	//////////////////////////////////////////////////////////////////////////

	changeRunMode( RUNMODE_ERROR, TRUE );
}

//////////////////////////////////////////////////////////////////////////

void pa::CPThread::changeRunMode( EN_RUNMODE runMode, BOOL resetStep )
{
	CString strDbg;

	strDbg.Format( _T("CPThread::changeRunMode() : %s\n"), STR_RUNMODE[runMode] );
	TRACE(strDbg);

	if( PPAStatus->GetRunMode() == runMode ) {
		return;
	}

	strDbg.Format( _T("prev_runmode:%s, runmode:%s\n"), STR_RUNMODE[hPrevRunMode_], STR_RUNMODE[runMode] );
	TRACE( strDbg );

	hPrevRunMode_ = runMode;

	if( runMode == RUNMODE_ERROR )
	{
		runMode = runMode;
	}

	PPAStatus->SetRunMode( runMode );

	if( resetStep ) {
		nStep_[runMode] = 1;
	}

	//////////////////////////////////////////////////////////////////////////
	// log 
	CString strLog;
	strLog.Format( _T("thread runmode change. %s"), STR_RUNMODE[runMode] );
	writeLog_ChangeRunMode( strLog );
	//////////////////////////////////////////////////////////////////////////
}

void pa::CPThread::Execute()
{
	//////////////////////////////////////////////////////////////////////////
// 	static int N_COUNT = 0;
// 	CString strCount;
// 	strCount.Format(_T("CPThread::Execute() Count is %d\n"), N_COUNT++);
// 	TRACE(strCount);
	//////////////////////////////////////////////////////////////////////////

	try 
	{
#ifdef _USE_PA_
		if( pa::PPAAsyncComm[0]->GetConnectState() == hcsock::ISocket::CONNECTED &&
			pa::PPAAsyncComm[1]->GetConnectState() == hcsock::ISocket::CONNECTED )
		{
			PPAStatus->GetThreadState()->hConnectStatus = pa::CONNECT_STATUS_CONNECTED;
		}
		else 
		{
			PPAStatus->GetThreadState()->hConnectStatus = pa::CONNECT_STATUS_NOT;
		}

		//////////////////////////////////////////////////////////////////////////
		//
		if( pa::CPAMotion::NOT_CHECK_STATUS == TRUE )
		{
			CString str;
			static int i = 0;
			str.Format( _T("[%05d] pa::CPAMotion::NOT_CHECK_STATUS\n"), i++ );
			TRACE( str );
			return ;
		}
		//////////////////////////////////////////////////////////////////////////
		//
		BOOL bTemp = PPAStatus->GetThreadState()->bCheckStatus;	// 에 값이 1730이 저장되어 있어서, 아래 if문에서 true로 비교하며 
	//	if( PPAStatus->GetThreadState()->bCheckStatus == TRUE )
		if( PPAStatus->GetThreadState()->bCheckStatus != FALSE )
		{
			checkState();
#ifdef _DEBUG
// 			CString strDbg;
// 			strDbg.Format(_T("line number : %d\n"), PPAStatus->GetPAStatus()->nLineNumber );
// 			TRACE( strDbg );
#endif
			//
			checkM00Command();
			//
			checkHome();
			//
			checkOpPanel();
			//
			checkDoorOpen();
			//
			check_abnormal_stop();
		}
#endif 
		//
		checkRemoteUploadData();

#ifdef _USE_PA_
		//
		checkSpindleAirPurge();
#endif 

		// 
		switch( PPAStatus->GetRunMode() ) 
		{
		case RUNMODE_STOP:
			doStop();
			break;
		case RUNMODE_TOSTOP:
			doToStop();
			break;
		case RUNMODE_TORUN:
			doToRun2();
			break;
		case RUNMODE_RUN:
			doRun();
			doAutoCal_CoordinateOffset();					// 50000 ~ 52000
#ifdef _TOOL_POCKET_8_
			doAutoTeaching_ToolPocket8();					// 52000 ~ 54000
#endif
#ifdef _TOOL_POCKET_12_
			doAutoTeaching_ToolPocket12();					// 52000 ~ 54000
#endif
			doAutoTeaching_MultiOrigin();					// 56000 ~ 58000 
			doAutoCal_SingleAbutmentCoordinateOffset();		// 58000 ~ 59999
			doAutoCal_SingleAbutmentCoordinateOffset_A();	// 60000 ~ 61999
			doATCTest();									// 62000 ~ 62999
			break;
		case RUNMODE_INIT:
			doInit();
			break;
		case RUNMODE_ERROR:
			doError();
			break;
		case RUNMODE_PAUSE:
			doPause();
			break;
		}

		pa::PPAStatus->GetThreadState()->nRunMode_StepNo = nStep_[RUNMODE_RUN];
	}
// 	catch( CPException& e )
// 	{
// 		//////////////////////////////////////////////////////////////////////////
// 		// 가장 최근 에러 코드를 저장한다 
// 		// 에러 리셋할때, 이 값이 PMAC, 16이면 Servo-On 명령을 먼저 내린다
// 		PMotion->SetLastErrorInfo( e.hErr, e.nErrCode );
// 		//////////////////////////////////////////////////////////////////////////
// 
// 		// 2015.03.14 Tool 에러 처리 기능 추가 
//		if( ( PState->GetThreadState()->hRunMode == pmac::RUNMODE_RUN ) &&
// 			( e.hErr == pmac::ERR_PMAC ) &&
// 			( e.nErrCode == 7 ||		// Probe No-Signal 
// 			  e.nErrCode == 24 ||		// Tool check error broken 
// 			  e.nErrCode == 25 ||		// Tool long
// 			  e.nErrCode == 26 ) )		// Tool short 
// 		{
// 			//////////////////////////////////////////////////////////////////////////
// 			// 툴 에러 코드를 저장 
// 			int nToolNo = PState->GetPmacState()->nCurrentToolNo;
// 			PTool->SetToolErrCode( nToolNo, e.nErrCode );
// 			PTool->SaveToolUsingTime( nToolNo );
// 			//////////////////////////////////////////////////////////////////////////
// 			// Rotary Buffer를 닫는다 (그래야 ErrorReset 명령이 전송된다)
// 			PMotion->StopRotaryBuffer();
// 			Sleep(100);
// 			// 에러 리셋 
// 			PMotion->ErrorReset();
// 			//////////////////////////////////////////////////////////////////////////
// 
// 			/*
// 			if( pmac::PAutoLoader && pmac::PAutoLoader->IsUsingAutoLoader() == TRUE ) 
// 			{
// 				//////////////////////////////////////////////////////////////////////////
// 				// AutoLoader를 사용하는 경우 
// 				//////////////////////////////////////////////////////////////////////////
// 				// 에러 리커버리 스텝 지정 (Rotary Buffer를 여는 기능부터 살행해야 한다)
// 				nStep_[RUNMODE_RUN] = 20000;
// 				// 재 시작 
// 				changeRunMode( RUNMODE_RUN, FALSE );
// 			}
// 			else 
// 			{
// 				//////////////////////////////////////////////////////////////////////////
// 				// AutoLoader를 사용하지 않는 경우, 사용자에게 Confirm 받는다 
// 				//	- Stop
// 				//	- restart from tool changed line
// 				//	- restart from beginning 
// 				//	- start from next nc-file 
// 				//////////////////////////////////////////////////////////////////////////
// 				
// 			}
// 			*/
// 
// 			nToolErrorHandlingCode_ = PConfig->pConfig_->nToolErrorOccure_HandlingCode;
// 			if( nToolErrorHandlingCode_ < 0 || nToolErrorHandlingCode_ >= 4 ) {
// 				/*
// 				// 다이얼로그를 모달리스로 띄우고, 리모트가 연결되어 있으면 신호를 보낸다 
// 				// 다이얼로그/리모트에서 다음 작업을 선택할때 까지 Event를 사용해서 대기 한다 
// 				// show user confirm dialog 
// 				CUserConfirmDlg dlg;
// 				dlg.DoModal();
// 				nToolErrorHandlingCode_ = dlg.nSelect_;
// 				*/
// 
// 				//////////////////////////////////////////////////////////////////////////
// 				// UserConfirm Dialog를 띄운다 
// 				CUserConfirmDlg::SHOW_DLG();
// 				// 사용자 응답을 대기 한다 
// 				nToolErrorHandlingCode_ = CUserConfirmDlg::WAIT_FOR_SELECT();
// 				// UserConfirm Dialog를 내린다 
// 				CUserConfirmDlg::HIDE_DLG();
// 				//////////////////////////////////////////////////////////////////////////
// 			} 
// 
// 			nStep_[RUNMODE_RUN] = 20000;
// 
// 			changeRunMode( RUNMODE_RUN, FALSE );
// 		}
// 		else 
// 		{
// 			errorProc( e );
// 		}
// 	}
	catch( CPException& e )
	{
		ERROR_PROC( e );
	}
}

void pa::CPThread::checkHome()
{
	EN_RUNMODE	hRunMode = PPAStatus->GetRunMode(); 
	BOOL bShowDlg = FALSE;

	//////////////////////////////////////////////////////////////////////////
	// Stop 모드이고 서보 Power=1이고 Homing=0일 경우, Homing Dialog을 띄운다 
	if( hRunMode == pa::RUNMODE_STOP || hRunMode == pa::RUNMODE_INIT )
	{
		if( ( pa::PPAStatus->GetPAStatus()->nServoPower != 0 ) &&			// 파워 o
			( pa::PPAStatus->GetPAStatus()->nServoHomeState == 0 ) )		// 원접복귀 x
		{
			bShowDlg = TRUE;
		}
	}

	//////////////////////////////////////////////////////////////////////////
	// ERROR 모드일 경우 HOME_DLG가 HIDE 됨 
	if (bShowDlg && !CHomeDlg::IS_SHOW())
	{
		CHomeDlg::SHOW_DLG();
	}
	else if (!bShowDlg && CHomeDlg::IS_SHOW()) 
	{
		CHomeDlg::HIDE_DLG();
	}
}

void pa::CPThread::checkState()
{
	EN_RUNMODE	hRunMode = PPAStatus->GetRunMode();

	//////////////////////////////////////////////////////////////////////////
	// pa 제어기 상태를 업데이트 하고, 
	PPAStatus->UpdatePAState();
#ifdef _SAVE_RUNTIME_
	PPAStatus->SAVE_RUNNING_TIME(FALSE, _T(""));	
#endif

	static int	N_PREV_AIR_SENSING = -1;
	static EN_RUNMODE H_PREV_RUNMODE = RUNMODE_NUM;
	static DWORD AIR_LOW_TICKCOUNT = 0;
	CString strLog;

	if( PConfig->pConfig_->bUsingAirLimitSensor == TRUE )
	{
		if( pa::MODEL_INFO.GetAirPressureSensorType() == pa::SModelInfo2::AIR_PRESSURE_TYPE_SINGLE ) {
			checkAirLimit_SingleSensor();
		}

		switch( pa::MODEL_INFO.GetAirPressureSensorType() )
		{
		case pa::SModelInfo2::AIR_PRESSURE_TYPE_SINGLE:
		default:
			checkAirLimit_SingleSensor();
			break;
		case pa::SModelInfo2::AIR_PRESSURE_TYPE_DUAL:
			checkAirLimit_DaulSensor();
			break;
		}
	}

	// 필요한 경우, Flow Sensor를 체크 한다 
	// 2018.05.16 Flow 센서 체크 하는 기능을 제거 한다 
	// checkFlowSensor();

	//////////////////////////////////////////////////////////////////////////
	// I/O Board 상태 Checking 
	if( PPAStatus->GetPAStatus()->nIO_Board_Status != 1 )
	{
		if( PPAStatus->GetPAStatus()->nServoPower != 0 ) 
		{
			throw CPException( ERR_PNC, PNC_ERR_IOBOARD_NOT_CONNECT, _T("") );
		}
	}

	//////////////////////////////////////////////////////////////////////////
	// Spindle Board 상태 Checking 
	if( PPAStatus->GetPAStatus()->nSpindle_Board_Status != 1 ) 
	{
		if( PPAStatus->GetPAStatus()->nServoPower != 0 ) 
		{
			throw CPException( ERR_PNC, PNC_ERR_SPINDLEBOARD_NOT_CONNECT, _T("") );
		}
	} 

	//////////////////////////////////////////////////////////////////////////
	// RUNMODE_RUN일 경우, Push-Limit 센서 상태를 확인 
	/*
	if( TRUE )
	{
#ifdef _PA_G2400_
#endif
#ifdef _PA_G1600_
		int nATCPushLimitSensor = PPAStatus->GetPAStatus()->bInput[IN20010_AtcPushLimit];
#endif
		BOOL bIsRunning = ( PPAStatus->GetPAStatus()->nRunStatus == pa::PA_RUN_STATUS_RUN || PPAStatus->GetPAStatus()->nRunStatus == pa::PA_RUN_STATUS_PAUSE )
							|| ( PPAStatus->GetPAStatus()->nMDCode == 3 );	// MDCode = [OFF/AUTO/STEP/MDA]
			
		if( (nATCPushLimitSensor != 0) &&
			(hRunMode == RUNMODE_RUN || hRunMode == RUNMODE_TORUN || hRunMode == RUNMODE_TOSTOP || (hRunMode == RUNMODE_STOP && bIsRunning)) )
		{
			PAMotion->EMO( PNC_ERR_ATC_PUSH_LIMIT_SENSOR );
		//	throw CPException( ERR_PNC, PNC_ERR_ATC_PUSH_LIMIT_SENSOR, _T("") );
		}
	}
	*/

#ifdef _USE_AUTOLOADER_
	// 블록 감지 센서 확인 
	if( hRunMode == RUNMODE_RUN && PConfig->pConfig_->bUsingDetectBlock && bIsSensingExistBlock_ ) {
		if( PPAStatus->GetPAStatus()->bInput[pa::IN20017_DetectedBlock] == FALSE ) {
			// 블록 감지 에러 
			throw CPException( ERR_PNC, PNC_ERR_BLOCK_NOT_DETECT, _T("") );
		}
	}
#endif
}

//////////////////////////////////////////////////////////////////////////
// 2018.05.16. STOP 모드에서만 상시 체크하고, RUN 모드일 경우 체크 하지 않는다 
// STOP 모드일 경우에만 공압 상태를 상시 체크 해서, 일정 시간이상 LOW가 유지되면 에러 
//////////////////////////////////////////////////////////////////////////
void pa::CPThread::checkAirLimit_SingleSensor()
{
	static int	N_PREV_AIR_SENSING = -1;
	static EN_RUNMODE H_PREV_RUNMODE = RUNMODE_NUM;
	static DWORD AIR_LOW_TICKCOUNT = 0;
	EN_RUNMODE	hRunMode = PPAStatus->GetRunMode();
	CString strLog;

	// runmode가 바뀌면, 다시 체크 
	if( H_PREV_RUNMODE != hRunMode ) {
		H_PREV_RUNMODE = hRunMode;
		N_PREV_AIR_SENSING = -1;
	}

	// 현재 공압 상태 저장 
	int curr_air_sensor = PPAStatus->GetPAStatus()->bInput[pa::IN20006_MainAirCheck];

	// RUN_MODE가 Stop 모드이고, 이전 공압 상태와 달라 졌을 경우...
	if( hRunMode == RUNMODE_STOP )
	{
		if( N_PREV_AIR_SENSING != curr_air_sensor )
		{
			N_PREV_AIR_SENSING = curr_air_sensor;
			if( curr_air_sensor == FALSE )
			{
				// HIGH -> LOW 로 떨어진 경우, 떨어진 시간을 저장 한다 
				AIR_LOW_TICKCOUNT = GetTickCount();
			}
			else 
			{
				// LOW -> HIGH 로 올라간 경우,
				AIR_LOW_TICKCOUNT = 0;
			}
		}

		if( curr_air_sensor == FALSE)
		{
			if( (GetTickCount() - AIR_LOW_TICKCOUNT) > (DWORD)(PConfig->pConfig_->nAirLimitInterval))
			{
				N_PREV_AIR_SENSING = -1;
				AIR_LOW_TICKCOUNT = 0;
				throw CPException( ERR_PNC, PNC_ERR_AIR_LIMIT, _T("") );
			}
		}
	}
}

// Doul 신호 타입일 경우,
// - 기존에 사용하던 20006_Main_Air_Sensor를 Low 신호로 사용하고,
// - 추가된 10006_Main_Air_Sensor2의 Low 신호를 High 신호로 사용한다
// 동작 방법 
// - 20006_Main_Air_Sensor의 경우, Off 되면 에러 
// - 10006_Main_Air_Sensor2의 경우,
//   콜렛이 열렸을 경우에만 확인 
void pa::CPThread::checkAirLimit_DaulSensor()
{
	static int	N_PREV_AIR_SENSING = -1;
	static EN_RUNMODE H_PREV_RUNMODE = RUNMODE_NUM;
	static DWORD AIR_LOW_TICKCOUNT = 0;
	EN_RUNMODE	hRunMode = PPAStatus->GetRunMode();
	CString strLog;

	// runmode가 바뀌면, 다시 체크 
	if( H_PREV_RUNMODE != hRunMode ) {
		H_PREV_RUNMODE = hRunMode;
		N_PREV_AIR_SENSING = -1;
	}
	// 현재 공압 상태 저장 
	int curr_main_air1 = PPAStatus->GetPAStatus()->bInput[pa::IN20006_MainAirCheck];
	int curr_main_air2 = PPAStatus->GetPAStatus()->bInput[pa::IN10006_MainAirCheck2];
// 	int curr_collet_state = PPAStatus->GetPAStatus()->bOutput[pa::OUT20040_ToolClamp];

	// Error 모드일 경우, 리턴 
	if( hRunMode == RUNMODE_ERROR ) {
		return ;
	}

	// Low Limit는 상시 체크 
	if( curr_main_air1 == 0 ) 
	{
		N_PREV_AIR_SENSING = -1;
		H_PREV_RUNMODE = RUNMODE_NUM;
		AIR_LOW_TICKCOUNT = 0;
		// 에러
		throw CPException( ERR_PNC, PNC_ERR_AIR_LIMIT, _T("BASIC-AIR-VOLUME LOW LIMIT") );
	}

	// 콜렛이 열려 있을 때,  
	// if( curr_collet_state != 0 )
	if( pa::PPAStatus->GetPAStatus()->nDuringToolChaneFlag != 0 )
	{
		if( N_PREV_AIR_SENSING != curr_main_air2 )
		{
			N_PREV_AIR_SENSING = curr_main_air2;
			if( curr_main_air2 == FALSE )
			{
				// HIGH -> LOW 
				switch( hRunMode )
				{
				case pa::RUNMODE_RUN:
					if( nStep_[RUNMODE_RUN]>0 && nStep_[RUNMODE_RUN]<6000 ) 
					{
						AIR_LOW_TICKCOUNT = GetTickCount();
						strLog.Format( _T("Low air pressure... change pause mode") );
						writeLog_AutoCal( strLog, FALSE );
						// Pause 모드로 전환 
						pa::PPAStatus->GetThreadState()->bIsPauseAirLimit_ = TRUE;
						DoPause();
					}
					break;
				default:
					// Runmode가 아니면 에러 
					// - Tool 화면에서 툴체인지를 하는등. 매뉴얼 모드일 경우, 이쪽에서 에러 발생 
					throw CPException( ERR_PNC, PNC_ERR_AIR_LIMIT, _T("COLLET-OPEN LOW LIMIT (Manual Mode)") );
				}
			}
			else 
			{
				// LOW -> HIGH 로 올랃간 경우, DoPause() 함수로 멈추었다면 이어서 실행한다 
				if( nStep_[RUNMODE_RUN]>0 && nStep_[RUNMODE_RUN]<6000 )
				{
					strLog.Format( _T("High air pressure... change run mode") );
					writeLog_AutoCal( strLog, FALSE );

					N_PREV_AIR_SENSING = -1;
					pa::PPAStatus->GetThreadState()->bIsPauseAirLimit_ = FALSE;
					PAMotion->CONTINUE();
					Sleep( 500 );
					changeRunMode( RUNMODE_RUN, FALSE );
				}
			}
		}
		else 
		{
			// 에러 리밋으로 pause 모드로 전환된 상태가 일정 시간 이상 지났을 경우, 에러 
			if( curr_main_air2 == FALSE )
			{
				DWORD curr_time = GetTickCount();
				if( pa::PPAStatus->GetThreadState()->bIsPauseAirLimit_ == TRUE )
				{
					if( ( curr_time - AIR_LOW_TICKCOUNT ) > (DWORD)(PConfig->pConfig_->nAirLimitInterval) )
					{
						N_PREV_AIR_SENSING = -1;
						pa::PPAStatus->GetThreadState()->bIsPauseAirLimit_ = FALSE;
						throw CPException( ERR_PNC, PNC_ERR_AIR_LIMIT, _T("COLLET-OPEN LOW LIMIT (Run Mode)") );
					}
				}
			}
		}
	}
}

void pa::CPThread::checkFlowSensor()
{
	static int		PREV_FLOW_SENSING = -1;
	static DWORD	FLOW_SENSING_TICKCOUNT = 0;
	EN_RUNMODE	hRunMode = PPAStatus->GetRunMode();

	if( (pa::MODEL_INFO.GetM28Type()==pa::SModelInfo2::M28_TYPE_WET) &&
		(PConfig->pConfig_->bUsingFlowSensor == TRUE ) )
	{
		int water_pump = PPAStatus->GetPAStatus()->bOutput[pa::OUT20048_WaterPumpOnSignal] == FALSE ? 0 : 1;
		int curr_flow_sensor = PPAStatus->GetPAStatus()->bInput[pa::IN20015_WaterFlowCheckSensor] == FALSE ? 0 : 1;
		int sensor_state = ( water_pump == 1 && curr_flow_sensor == 0 ) ? 0 : 1;

		if( PREV_FLOW_SENSING != sensor_state ) 
		{
			PREV_FLOW_SENSING = sensor_state;
			if( sensor_state == 0 ) 
			{
				// False 일 때, 시간 저장 
				FLOW_SENSING_TICKCOUNT = GetTickCount();
			}
		}
		else {
			if( ( hRunMode != RUNMODE_ERROR ) && ( sensor_state == 0 ) ) 
			{
				// 시간 비교 
				DWORD curr_time = GetTickCount();
				if( ( curr_time - FLOW_SENSING_TICKCOUNT ) > (DWORD)(PConfig->pConfig_->nFlowSensorTimeout ) ) 
				{
					PREV_FLOW_SENSING = -1;
					throw CPException( ERR_PNC, PNC_ERR_WATER_FLOW_SENSOR, _T("") );
				}
			}
		}
	}
}

pa::CPThread::EN_CHECK_NC_CODE pa::CPThread::checkNCCode( char* pNCCode, int* pnErrorToolNo, int* pnToolNo )
{
	// 주석문 제거 
	CGCodeHelper::RemoveCommentFromGCode( pNCCode );

	// M30 확인 
	if( CGCodeHelper::CheckM30_Stop( pNCCode ) ) {
		return CHECK_NC_CODE_M30;
	}

	// M47 확인 
	if( CGCodeHelper::CheckM47_Repeat( pNCCode ) ) {
// 		sprintf_s( pNCCode, 256, "DUMMY" );
		sprintf_s( pNCCode, 256, "M999" );
		return CHECK_NC_CODE_M47;
	}

	// M140-M148 확인. 대체툴 기능을 사용할 경우, 대체 툴 번호로 교체 
	// 사용할 수 있는 툴이 없을 경우, 에러 발생. 
	// (nErrorToolNo에 대해서 에러를 발생한다)
	if( CGCodeHelper::Check_ToolChange( pNCCode, pnErrorToolNo, pnToolNo ) == FALSE ) {
		return CHECK_NC_CODE_TOOL_OVERTIME;
	}

	// Replace Command가 있는지 확인한다 
//	CGCodeHelper::CheckReplaceCommand( pNCCode );	// NC 파일 Open에서 실행 하고 있음. 여기서는 제거 

	//////////////////////////////////////////////////////////////////////////
	// 2015.06.11 좌표 변환 
	//	- 어번먼트 가공시, 환봉의 지그 옵셋 계산
	if( hTransformVPst_.TRANSFORM2( pNCCode, 256 ) == FALSE ) {
		// nc-code 에러 
		return CHECK_NC_CODE_ERROR;
	}
	//////////////////////////////////////////////////////////////////////////

	// 명령이 있는지 확인 
	if( strlen(pNCCode) == 0 ) {
		return CHECK_NC_CODE_SKIP;
	}

	return CHECK_NC_CODE_RUN;
}

void pa::CPThread::checkOpPanel()
{
#ifdef _PA_G2400_
	static DWORD BTN_DELAY = 500;
	static DWORD BTN_TIME = GetTickCount();
	BOOL	bBtnProcess = FALSE;
	BOOL	bRet = TRUE;
	CString strErrMsg;
	pa::EN_RUNMODE hRunMode = pa::PPAStatus->GetRunMode();

	//////////////////////////////////////////////////////////////////////////
	//
	if( PConfig->pConfig_->bUsingOpPanel == FALSE ) {
		return ;
	}
	//////////////////////////////////////////////////////////////////////////

	//////////////////////////////////////////////////////////////////////////
	// ERROR RESET. 스위치 입력 처리 
	//////////////////////////////////////////////////////////////////////////
	static int PREV_OPPANEL_BTN_ALARMCLEAR = -1;
	int currOpPanelBtnAlarmClear = PPAStatus->GetPAStatus()->bInput[pa::IN115_ALARM_CLEAR_SWITCH];
	
	if( PREV_OPPANEL_BTN_ALARMCLEAR != currOpPanelBtnAlarmClear ) {
		PREV_OPPANEL_BTN_ALARMCLEAR = currOpPanelBtnAlarmClear;
		if( (BTN_TIME-GetTickCount()) < BTN_DELAY ) { return ; }
		if( PREV_OPPANEL_BTN_ALARMCLEAR == 0 && hRunMode == RUNMODE_ERROR ) {
			//////////////////////////////////////////////////////////////////////////
			// log
			writeLog_OpPanel( _T("oppanel reset button press") );
			//////////////////////////////////////////////////////////////////////////
			// 에러 리셋 
			PMotion->ErrorReset();
			bBtnProcess = TRUE;
		}
	}

	//////////////////////////////////////////////////////////////////////////
	// RUN. 스위치 입력 처리 
	//////////////////////////////////////////////////////////////////////////
	CString strLog;
	static int PREV_OPPANEL_BTN_RUN = -1;
	int currOpPanelBtnRun = PPAStatus->GetPAStatus()->bInput[pa::IN113_RUN_SWITCH];

	if( PREV_OPPANEL_BTN_RUN != currOpPanelBtnRun ) {
		PREV_OPPANEL_BTN_RUN = currOpPanelBtnRun;
		if( (BTN_TIME-GetTickCount()) < BTN_DELAY ) { return ; }
		if( PREV_OPPANEL_BTN_RUN == 0 ) //&& ( hRunMode_ == RunMode_Stop || hRunMode_ == RunMode_Pause ) ) {
		{
			//////////////////////////////////////////////////////////////////////////
			// log
			writeLog_OpPanel( _T("oppanel run button press") );
			//////////////////////////////////////////////////////////////////////////
			switch( hRunMode )
			{
			case pa::RUNMODE_PAUSE:
				//////////////////////////////////////////////////////////////////////////
				// log
				writeLog_OpPanel( _T("run from pause mode") );
				//////////////////////////////////////////////////////////////////////////
				DoRun(-1);
				bBtnProcess = TRUE;
				break;
			case pa::RUNMODE_STOP:
				{
					int		nStartLine = 0;
					BOOL	bRun = TRUE;
					if( PPAStatus->GetThreadState()->bIsOpenNCFile )
					{
						// 열려 있는 파일이 있으면, 이어서 실행 
						nStartLine = PPAStatus->GetThreadState()->hNCFileInfo.machining_lines;
						if( nStartLine > 0 ) {
							nStartLine -= 1;
						}
						//////////////////////////////////////////////////////////////////////////
						// log 
						strLog.Format( _T("run from continuous [line:%d]"), nStartLine );
						writeLog_OpPanel( strLog );
						//////////////////////////////////////////////////////////////////////////
					}
					else 
					{
						// 열려 있는 파일이 없으면, 첵크된 파일을 찾아 처음부터 실행 
						int nNCFileIndex = PNCFileMgr->FindFirstCheckingNCFileIndex();
						if( nNCFileIndex != -1 )
						{
							//////////////////////////////////////////////////////////////////////////
							// log 
							strLog.Format( _T("open ncfile(%d), and run from begining"), nNCFileIndex );
							writeLog_OpPanel( strLog );
							//////////////////////////////////////////////////////////////////////////
							// 파일을 Open 한다 
							if( OpenNCFile( nNCFileIndex, strErrMsg ) == FALSE )
							{
								// 에러.
								throw CPException( ERR_PNC, PNC_ERR_FILE_OPEN, (LPCTSTR)strErrMsg );
							}
							nStartLine = 0;
						}
						else 
						{
							// 첵크된 파일도 없으면, 작업할 파일이 없다는 메시지 박스를 띄운다 
							bRun = FALSE;
							//////////////////////////////////////////////////////////////////////////
							// log 
							strLog.Format( _T("not selected ncfile") );
							writeLog_OpPanel( strLog );
							//////////////////////////////////////////////////////////////////////////
						}
					}
					
					if( bRun )
					{
						DoRun( nStartLine );
					}
				}

				bBtnProcess = TRUE;

				break;
			}
		}
	}

	//////////////////////////////////////////////////////////////////////////
	// STOP. 스위치 입력 처리 
	//////////////////////////////////////////////////////////////////////////
	static int PREV_OPPANEL_BTN_STOP = -1;
	int currOpPanelBtnStop = PPAStatus->GetPAStatus()->bInput[IN114_STOP_SWITCH];
	if( PREV_OPPANEL_BTN_STOP != currOpPanelBtnStop ) {
		PREV_OPPANEL_BTN_STOP = currOpPanelBtnStop;
		if( (BTN_TIME-GetTickCount()) < BTN_DELAY ) { return ; }
		if( PREV_OPPANEL_BTN_STOP == 0 ) {
			//////////////////////////////////////////////////////////////////////////
			// log
			P_LOG->WriteLog( CLog::TYPE_OPER, 8, _T("oppanel stop button press") );
			//////////////////////////////////////////////////////////////////////////
			switch( hRunMode )
			{
			case pa::RUNMODE_PAUSE:
				DoStop(TRUE);
				bBtnProcess = TRUE;
				break;
			case pa::RUNMODE_RUN:
				DoPause();
				bBtnProcess = TRUE;
				break;
			}
		}
	}

	if( bBtnProcess ) {
		BTN_TIME = GetTickCount();
	}

	//////////////////////////////////////////////////////////////////////////
	// 스위치 LED 처리 
	//////////////////////////////////////////////////////////////////////////
	// Rotary buffer가 열려있는 경우, 통신 에러가 발생할 수 있기 때문에
	// LED의 On/Off는 toRun, toStop, toError 같은 함수에서 처리 한다 
#endif
}

/** 
 * 문이 열릴때만 멈춤. 문을 열고 다시 시작하면 동작하는 현상 
 */
void pa::CPThread::checkDoorOpen()
{
	static int PREV_DOOR_STATE = -1;		// 0:닫힘. 1:열림 
// 	static int nDoorCode = 0;
	static int N_DOOR_CODE = 0;			

	pa::EN_RUNMODE hRunMode = PPAStatus->GetThreadState()->hRunMode;
	int IN2007_FRONTDOORCHECK = PPAStatus->GetPAStatus()->bInput[pa::IN20007_FrontDoorCheck] == TRUE ? 1 : 0;

	N_DOOR_CODE = 0;	// static 변수로 선언해서 매번 초기화 해야 함 

	if( PConfig->pConfig_->bUsingOpPanel == FALSE ) {
		pa::PPAStatus->GetThreadState()->nPauseByDoorOpen = 0;
		return ;
	}

	if( hRunMode==pa::RUNMODE_STOP || hRunMode==pa::RUNMODE_ERROR ||
		hRunMode==pa::RUNMODE_TORUN ||
		hRunMode==pa::RUNMODE_PAUSE || hRunMode==pa::RUNMODE_INIT )
	{
		pa::PPAStatus->GetThreadState()->nPauseByDoorOpen = 0;
		return ;
	}

	//////////////////////////////////////////////////////////////////////////
	// 2016.10.29. Auto Cal./Teaching 중 Door Open의 인터락은 해제 한다 
	if( (hRunMode==pa::RUNMODE_RUN) && !(nStep_[pa::RUNMODE_RUN]>0 && nStep_[pa::RUNMODE_RUN]<6000) )
	{
		return ;
	}

	//////////////////////////////////////////////////////////////////////////

#ifdef _PA_G2400_
	if( PREV_DOOR_STATE != PPAStatus->GetPAStatus()->bInput[pa::IN105_FRONT_DOOR_CLOSE] ) {
		if( PREV_DOOR_STATE == 0 && PPAStatus->GetPAStatus()->bInput[pa::IN105_FRONT_DOOR_CLOSE] != 0 ) {
			N_DOOR_CODE = 1;
		}
		else if( PREV_DOOR_STATE == 0 && PPAStatus->GetPAStatus()->bInput[pa::IN105_FRONT_DOOR_CLOSE] == 0 ) {
			N_DOOR_CODE = 2;
		}
	}
#endif 
#ifdef _PA_G1600_
	if( PREV_DOOR_STATE != IN2007_FRONTDOORCHECK ) {
		if( PREV_DOOR_STATE != 0 && IN2007_FRONTDOORCHECK == 0 ) {
			// door is open 		
			N_DOOR_CODE = 1;
		}
		else if( PREV_DOOR_STATE == 0 && IN2007_FRONTDOORCHECK != 0 ) {
			// door is close 
			N_DOOR_CODE = 2;
		}
		PREV_DOOR_STATE = IN2007_FRONTDOORCHECK; 
	}
#endif 

	if( N_DOOR_CODE == 1 )
	{
#ifdef _PA_G2400_
		// Front Door 열림 
		if( PPAStatus->GetPAStatus()->bInput[pa::IN116_INTERLOCK_SWITCH] == 0 )
		{
			//////////////////////////////////////////////////////////////////////////
			// log 
			writeLog_Door( _T("front door is open but interlock switch is off") );
			//////////////////////////////////////////////////////////////////////////
			// Interlock S/W가 꺼진 상태이면, 아무것도 안함 
			;
		}
		else 
		{
			// Run 중이었으면 Pause 상태로 전환, ToRun, ToStop 상태이면 Stop 상태로 전환 
			if( hRunMode == pa::RUNMODE_RUN )
			{
				// pause 상태로 전환 
				DoPause();
				//////////////////////////////////////////////////////////////////////////
				// log 
				writeLog_Door( _T("front door is open. change runmode to pause") );
				//////////////////////////////////////////////////////////////////////////
			}
			else if( hRunMode==pa::RUNMODE_TOSTOP || hRunMode==pa::RUNMODE_TORUN )
			{
				// stop 상태로 전환 
				DoStop( TRUE );
				//////////////////////////////////////////////////////////////////////////
				// log 
				writeLog_Door( _T("front door is open. change runmode to stop") );
				//////////////////////////////////////////////////////////////////////////
			}
			else 
			{
				//////////////////////////////////////////////////////////////////////////
				// log 
				writeLog_Door( _T("front door is open. change runmode to emo") );
				//////////////////////////////////////////////////////////////////////////
			//	pa::PMotion->EMO( PNC_ERR_INTERNAL_EMO_OPEN_DOOR );
				throw CPException( ERR_PNC, PNC_ERR_OPEN_DOOR, _T("") );
			}
		}
#endif 
#ifdef _PA_G1600_
		// Run 중이었으면 Pause 상태로 전환, ToRun, ToStop 상태이면 Stop 상태로 전환 
		if( hRunMode == pa::RUNMODE_RUN )
		{
			// pause 상태로 전환 
			DoPause();
			//////////////////////////////////////////////////////////////////////////
			// log 
			writeLog_Door( _T("front door is open. change runmode to pause") );
			//////////////////////////////////////////////////////////////////////////
			// 알림 변수 셋 
			pa::PPAStatus->GetThreadState()->nPauseByDoorOpen = 1;
			TRACE( _T("front door is open. change runmode to pause") );
		}
		else if( hRunMode==pa::RUNMODE_TOSTOP || hRunMode==pa::RUNMODE_TORUN )
		{
			// stop 상태로 전환 
			DoStop( TRUE );
			//////////////////////////////////////////////////////////////////////////
			// log 
		//	writeLog_Door( _T("front door is open. change runmode to stop") );
			//////////////////////////////////////////////////////////////////////////
		}
		else 
		{
			// 여기까지 오지 못 함 
			//////////////////////////////////////////////////////////////////////////
			// log 
			writeLog_Door( _T("front door is open. change runmode to emo") );
			//////////////////////////////////////////////////////////////////////////
			//	pa::PMotion->EMO( PNC_ERR_INTERNAL_EMO_OPEN_DOOR );
			throw CPException( ERR_PNC, PNC_ERR_OPEN_DOOR, _T("") );
		}
#endif 
	}
	else if( N_DOOR_CODE == 2 )
	{
		//////////////////////////////////////////////////////////////////////////
		// log 
	//	writeLog_Door( _T("front door is close") );
		//////////////////////////////////////////////////////////////////////////
	}
}

// Client가 연결되어 있고, 
// bRemoteAutoUpdate_가 True 일 경우, 
// Flag의 상태를 확인해서, True 이면 해당 데이터를 전송 한다 
// thread의 cycle은 10msec 이므로 10회당 한번씩 실행한다 
void pa::CPThread::checkRemoteUploadData()
{
}

void pa::CPThread::checkLimitSensor()
{
	if( PPAStatus->GetPAStatus()->bInput[IN10003_X_M_Limit] )
	{
		throw CPException( ERR_PNC, PNC_ERR_LIMIT_SENSOR_XM, _T("") );
	}
	else if( PPAStatus->GetPAStatus()->bInput[IN10004_Y_M_Limit] ) 
	{
		throw CPException( ERR_PNC, PNC_ERR_LIMIT_SENSOR_YM, _T("") );
	}
	else if( PPAStatus->GetPAStatus()->bInput[IN20001_X_P_Limit] ) 
	{
		throw CPException( ERR_PNC, PNC_ERR_LIMIT_SENSOR_XP, _T("") );
	}
	else if( PPAStatus->GetPAStatus()->bInput[IN20002_Y_P_Limit] )
	{
		throw CPException( ERR_PNC, PNC_ERR_LIMIT_SENSOR_YP, _T("") );
	}
	else if( PPAStatus->GetPAStatus()->bInput[IN20003_Z_P_Limit] ) 
	{
		throw CPException( ERR_PNC, PNC_ERR_LIMIT_SENSOR_ZP, _T("") );
	}
	else if( PPAStatus->GetPAStatus()->bInput[IN20004_Z_M_Limit] ) 
	{
		throw CPException( ERR_PNC, PNC_ERR_LIMIT_SENSOR_ZM, _T("") );
	}
}

// 가공중 일정시간 멈추어 있을 경우, 에러 처리 한다 
void pa::CPThread::check_abnormal_stop()
{
	static const int		TIME_LIMIT = 5 * 60 * 1000;	// 5분 
	static pa::EN_RUNMODE	PREV_RUNMODE = pa::RUNMODE_NUM;
	static int				PREV_NCCODE_STEP_NO = -1;
	static int				PREV_NC_FILE_INDEX = -1;
	static DWORD			TIME_UPDATE = 0;
	
	pa::EN_RUNMODE run_mode = pa::PPAStatus->GetThreadState()->hRunMode;
	int curr_nccode_step_no = pa::PPAStatus->GetThreadState()->nCurrentNCCodeStepNo;
	int curr_run_step = nStep_[RUNMODE_RUN];

	// runmode가 바뀌었을 때, run 이 아니면 prev_step 변수 초기화 
	if( PREV_RUNMODE != run_mode ) 
	{
		if( PREV_RUNMODE == pa::RUNMODE_PAUSE && run_mode == pa::RUNMODE_RUN )
		{
			// pause->run으로 넘어갈 경우... 초기화. 
			// Step 번호를 초기화 하기 때문에, 아래 부분에서 TIME_UPDATE 가 재설정 된다 
			PREV_NCCODE_STEP_NO = -1;	
		}
		else if( run_mode == pa::RUNMODE_STOP || 
			run_mode == pa::RUNMODE_ERROR || 
			run_mode == pa::RUNMODE_INIT )
		{
			// 혹은 STOP, ERROR, INIT 일 경우... 초기화 
			// Step 번호를 초기화 하기 때문에, 아래 부분에서 TIME_UPDATE 가 재설정 된다 
			PREV_NCCODE_STEP_NO = -1;
		}
		PREV_RUNMODE = run_mode;
	}

	// run 모드일 경우,
	if( run_mode == pa::RUNMODE_RUN )
	{
		//////////////////////////////////////////////////////////////////////////
		// RUNMODE_RUN 이고,
		// step이 0~6000 사이일 경우에만 적용 한다 
		if( curr_run_step>0 && curr_run_step<6000 )
		{
			int currWorkNcFileIndex = PNCFileMgr->GetCurrentWorkNCFileIndex();
			if( PREV_NCCODE_STEP_NO != curr_nccode_step_no )
			{
				PREV_NCCODE_STEP_NO = curr_nccode_step_no;
				TIME_UPDATE = GetTickCount();
			}
			else if( PREV_NC_FILE_INDEX != currWorkNcFileIndex )
			{
				PREV_NC_FILE_INDEX = currWorkNcFileIndex;
				TIME_UPDATE = GetTickCount();
			}
			else 
			{
				// 라인이 바뀌지 않을 경우...
				if( (GetTickCount() - TIME_UPDATE) > TIME_LIMIT )
				{
					//////////////////////////////////////////////////////////////////////////
					// 로그 수집 
					//	- 각 축의 위치 
					//	- input/output 상태 
					//	- spindle, io-board 연결 상태
					//	- spindle RPM 
					//	- 각 축의 상태 (motion done / waiting)
					//	- 정지 되어 있는 NC 코드 라인 번호 
					//	- pa에서 실행중인 모듈 이름 (lock을 풀어야 함)
					//	- network 동작 상태 기록 

					//////////////////////////////////////////////////////////////////////////
					// 에러 처리
					throw CPException( ERR_PNC, PNC_ERR_ABNORMAL_STOP, _T("") );
					//////////////////////////////////////////////////////////////////////////
				}
			}
		}
	}
}

void pa::CPThread::checkM00Command()
{
	static int PREV_M00Command_Flag = -1;

	if (PREV_M00Command_Flag != PPAStatus->GetPAStatus()->nM00CommandFlag)
	{
		PREV_M00Command_Flag = PPAStatus->GetPAStatus()->nM00CommandFlag;

		if (PREV_M00Command_Flag != 0)
		{
			// Pause 상태로 만든다 
			DoPause();

			// 변수를 리셋해 본다 
			// PPAStatus->GetPAStatus()->nM00CommandFlag = 0;
		}
	}
}

//////////////////////////////////////////////////////////////////////////

void pa::CPThread::doStop()
{
	int& step = nStep_[RUNMODE_STOP];

	//////////////////////////////////////////////////////////////////////////
	static int PREV_STEP_NO = -1;
	if( PREV_STEP_NO != step ) {
		PREV_STEP_NO = step;
		CString strLog;
		strLog.Format( _T("doStop step = %d"), step );
		writeLog_EXT( strLog );
	}
	//////////////////////////////////////////////////////////////////////////

	switch( step )
	{
	case 0: break;
	case 1:
		hBackupExecpt_.hErr = ERR_NONE;
		hBackupExecpt_.nErrCode = 0;
		//////////////////////////////////////////////////////////////////////////
		// STOP 버튼의 LED만 ON
		//PMotion->SendCommand( "P1022=1 P1021=0 P1040=0", NULL, 0 );			
		change_external_button_led( pa::RUNMODE_STOP );
		//////////////////////////////////////////////////////////////////////////
		step = 2;
	case 2:
		PContinueRunInfo->Terminate();
		step = 0;
		break;
	}
}

void pa::CPThread::doToStop()
{
	static int DELAY;
	int& step = nStep_[RUNMODE_TOSTOP];

	PPAStatus->GetPAStatus()->nLineNumber = 0;

	//////////////////////////////////////////////////////////////////////////
	static int PREV_STEP_NO = -1;
	if( PREV_STEP_NO != step ) {
		PREV_STEP_NO = step;
		CString strLog;
		strLog.Format( _T("doToStop step = %d"), step );
		writeLog_EXT( strLog );
	}
	//////////////////////////////////////////////////////////////////////////

	switch( step )
	{
	case 0: break;
	case 1: 
		step = 100;
		break;

	case 100:
		// 사용자가 Stop 버튼을 눌렸을 경우, 
		// pause 시킨 후, 현재 작업 라인을 저장한 후, Strame 모드를 멈춘다 
		if( bIsPressStopButton_ == TRUE ) 
		{
			int nCurrNCFileIndex = PNCFileMgr->GetCurrentWorkNCFileIndex();
			if( nCurrNCFileIndex != -1 ) 
			{
				// 현재 라인번호 저장 
				int nTemp = PPAStatus->GetThreadState()->nCurrentNCCodeStepNo;
				PPAStatus->SetNCFileMachiningLine( PPAStatus->GetThreadState()->nCurrentNCCodeStepNo, TRUE );			
			}

			PAMotion->StopStreamMode();
			Sleep(100);
			PAMotion->STOP( 1 );
		//	Sleep(50);
		//	PAMotion->STOP( 1 );
		}
		step = 400;
		break;

	case 400:
		if( bIsPressStopButton_ == TRUE ) {
			step = 410;
		} else {
			step = 500;
		}
		break;
	case 410:
		PAMotion->MDA( TRUE, "M05" );	// spindle stop
		Sleep( 100 );
		step = 420;
		break;
	case 420:
		PAMotion->MDA( TRUE, "M29" );	// 집진기(물펌프) stop
		Sleep( 100 );
		step = 430;
		break;
	case 430:
		PAMotion->MDA( TRUE, "M136" );	// spindle blow stop
		Sleep( 100 );
		step = 500;
		break;

		// 사용자가 Stop 버튼을 누렸는지 여부에 따라, 각각 다른 설정값을 저장한다 
	case 500:
		{
			P_LOG->WriteLog_EXT( _T("doToStop [step:500]") );
			int nCurrNCFileIndex = PNCFileMgr->GetCurrentWorkNCFileIndex();
			if( nCurrNCFileIndex != -1 ) 
			{
				if( !bIsPressStopButton_ ) 
				{
					// 사용자가 Stop 번튼을 누르지 않은 경우.. 작업 완료 
					PPAStatus->SetNCFileMachiningLine( 0, FALSE );
					if( PPAStatus->GetNCFileState() != pa::NCFILE_STATE_ERROR ) 
					{

						SNCFileInfo* fileInfo = PNCFileMgr->GetNCFileInfo(nCurrNCFileIndex);
						if( PAutoLoader->IsUsingAutoLoader() && !PAutoLoader->IsThisNCFileValid(fileInfo->file_name) ) {
							// 
						} else {
							PPAStatus->SetNCFileFinish( 1, FALSE );
							PPAStatus->SetNCFileState( NCFILE_STATE_COMPLETE, FALSE );
						}
					}
					PPAStatus->SetNCFileWorkTime( PPAStatus->GetThreadState()->dwRunningTime, TRUE ); //FALSE );
					step = 1100;
				} 
				else 
				{
					// 사용자가 Stop 버튼을 누른 경우,
					PPAStatus->SetNCFileState( NCFILE_STATE_STOP, TRUE ); //FALSE );
					step = 1000;
				}
			}
			else 
			{
				step = 1000;
			}

			if( step == 1100 ) 
			{
				// Autolaoder를 사용하고, 블록이 감지되면 다음 작업을 이어서 하지 않는다 
			//	if( PAutoLoader->IsUsingAutoLoader() == TRUE && PConfig->pConfig_->nModelID != 5) {
				if( PAutoLoader->IsUsingAutoLoader() == TRUE && pa::MODEL_INFO.GetAutoLoaderType() != pa::SModelInfo2::AL_TYPE_DISK ) {
					if( PConfig->pConfig_->bUsingDetectBlock && PPAStatus->GetPAStatus()->bInput[pa::IN20017_DetectedBlock] != 0 ) {
						step = 1000;
					}
				}
			}
		}
		break;

	case 1000: {
		//////////////////////////////////////////////////////////////////////////
		// 2016.08.19. COMPLETE로 멈춘 경우만 파을을 닫는다 
		if( PPAStatus->GetNCFileState() == pa::NCFILE_STATE_COMPLETE )
		{
			CloseNCFile();
		} else {
			int nCurrNCFileIndex = PNCFileMgr->GetCurrentWorkNCFileIndex();
			SNCFileInfo* fileInfo = PNCFileMgr->GetNCFileInfo(nCurrNCFileIndex);
			if( PAutoLoader->IsUsingAutoLoader() && (!PAutoLoader->IsThisNCFileValid(fileInfo->file_name) || PPAStatus->GetNCFileState() == pa::NCFILE_STATE_ERROR ) ) {

				CloseNCFile();
			} 	
		}

		changeRunMode( RUNMODE_STOP, TRUE );
		step = 0;
		break;

		//////////////////////////////////////////////////////////////////////////
		// 사용자가 Stop 버튼을 누르지 않았을 경우, 
		// 다음 Checking 파일이 있으면, 바로 시작 한다 
	}
	case 1100:
		// 다음 작업할 NC 파일이 있는지 확인한다 
		nNextNCFileIndex_ = PNCFileMgr->GetNextWorkNCFileIndex();
		if( nNextNCFileIndex_ != -1 ) {
			step = 1200;
		} 
		else {
			step = 1000;
			// 데모 모드일 경우, 
			// 등록된 NC 파일 모두 Checking 한 후 다시 찾는다 
			if( PPAStatus->GetThreadState()->bIsDemoMode_ && PNCFileMgr->GetNumNCFile() > 0 ) {
				PNCFileMgr->SetCurrentWorkIndex( -1, FALSE );
				PNCFileMgr->SetAllNCFileSelectAndFinish( 1, 0, NCFILE_STATE_BEFORE );	// is_select, finish, state 
				step = 1100;
			}
		}
		break;

	case 1200:
		CloseNCFile();
		step = 1210;
		break;
	case 1210:
		{
			// TODO: will need to clean this logic up. This is a edge-casing code.
			// 다음 파일이 Valid 하지 않을시 열지 않는다. DoRun에서 스킵할 것이다.
			SNCFileInfo* nextValidFileInfo = PNCFileMgr->GetNCFileInfo(nNextNCFileIndex_);
			if( PAutoLoader->IsUsingAutoLoader() && !PAutoLoader->IsThisNCFileValid(nextValidFileInfo->file_name) ) {
				// Open ㅤㄷㅚㅆ을시 저장하는 인덱스를 Invalid한 NC File일때도 따라한다.
				// Invalid 파일의 DoToStop 함수가 불려졌을시 파일을 Complete 상태로 만들어 놓기 위해 index를 세팅한다.

				// NCFileMgr에 현재 작업파일 인덱스 저장 
				PNCFileMgr->SetCurrentWorkIndex( nNextNCFileIndex_, FALSE );

				// PState에 현재 작업 파일 정보 복사 
				PPAStatus->SetNCFileInfo( nNextNCFileIndex_ );
			} else {
				CString strErrMsg(_T(""));
				if( OpenNCFile( nNextNCFileIndex_, strErrMsg ) == FALSE ) {
					// 에러.
					throw CPException( ERR_PNC, PNC_ERR_FILE_OPEN, _T("pmac::CPThread::doToStop(1)") );
				}
			}

			step = 1220;
			break;
		}
	case 1220:
		step = 0;
		changeRunMode( RUNMODE_STOP, TRUE );
		DoRun( 0, FALSE );
		break;
		//////////////////////////////////////////////////////////////////////////
	}
}

// PA 제어기로 수정하면서, AutoLoader 초기화 부분은 뺀다 
// void pa::CPThread::doInit()
// {
// 	static int DELAY_COUNT = 0;
// 	int& step = nStep_[RUNMODE_INIT];
// 
// 	switch( step )
// 	{
// 	case 0: break;
// 	case 1: 
// 		//////////////////////////////////////////////////////////////////////////
// 		// 전체 버튼의 LED ON
// 		// PMotion->SendCommand( "P1022=1 P1021=1 P1040=1", NULL, 0 );
// 		change_external_button_led( pa::RUNMODE_INIT );
// 		step = 100;
// 		break;
// 
// 	case 100:
// 		PAMotion->INIT();
// 		DELAY_COUNT = 10;
// 		step = 200;
// 		break;
// 
// 	case 200:
// 		if( --DELAY_COUNT < 0 ) {
// 			step = 1000;
// 		}
// 		break;
// 
// 		//////////////////////////////////////////////////////////////////////////
// 		// AutoLoader를 사용할 경우
// // 	case 1000:
// // 		step = PAutoLoader->IsUsingAutoLoader() == TRUE ? 1100 : 2000;
// // 		break;
// // 	case 1100:
// // 		PMotion->AL_Init_Loader_ARM( TRUE );
// // 		step = 1110;
// // 		break;
// // 	case 1110:
// // 		if( PMotion->AL_Init_Loader_ARM( FALSE ) ) {
// // 			step = 1200;
// // 		}
// // 		break;
// // 	case 1200:
// // 		PMotion->AL_Origin();
// // 		Sleep( 100 );
// // 		step = 1300;
// // 		break;
// // 	case 1300:
// // 		PMotion->AL_Init_PNC_ARM( TRUE );
// // 		step = 1310;
// // 		break;
// // 	case 1310:
// // 		if( PMotion->AL_Init_PNC_ARM( FALSE ) == TRUE ) {
// // 			step = 1400;
// // 		}
// // 		break;
// // 	case 1400:
// // 		step = 2000;
// // 		break;
// 	case 1000:
// 		step = 2000;
// 		break;
// 
// 		//////////////////////////////////////////////////////////////////////////
// 		// XYZAB축 원점복귀
// 	case  2000:
// 		PAMotion->HOME( FALSE );
// 		Sleep(500);
// 		step = 2010;
// 		break;
// 	case 2010:
// // 		if( PAMotion->MotionDone( CPAAsyncComm::CMD_RND_HOME, TRUE ) == TRUE ) {
// // 			step = 2100;
// // 		}
// 		step = 2100;
// 		break;
// 	case 2100:
// 		if( PPAStatus->GetPAStatus()->nServoHomeState != 0 ) {
// 			step = 2200;
// 		}
// 		break;
// 
// 		//////////////////////////////////////////////////////////////////////////
// 		// AB축 수평을 맞춘다 
// 		SEND_CMD_MDA( step, 2200, 2210, "G00 G90 G53 Z0" )
// 		MOVE_DNE_MDA( step, 2210, 2220 )
// 
// 		SEND_CMD_MDA( step, 2220, 2230, "G00 G90 G53 X0 Y0 A0 B0" )
// 		MOVE_DNE_MDA( step, 2230, 2240 )
// 
// 	case 2240:
// 		step = 2500;
// 		break;
// 
// 		//////////////////////////////////////////////////////////////////////////
// 		// AutoLoader 완료 확인 
// // 	case 2500:
// // 		step = ( PAutoLoader->IsUsingAutoLoader() == TRUE ) ? 2510 : 5000;
// // 		break;
// // 	case 2510:
// // 		if( PState->GetPmacState()->nOriginComplete_BlockLoader != 0 ) {
// // 			step = 3000;
// // 		}
// // 		break;
// // 
// // 		// Door Close 
// // 	case 3000:
// // 		PMotion->SendLineCommand( "M772" );
// // 		step = 3010;
// // 		break;
// // 	case 3010:
// // 		if( PMotion->MotionDone( TRUE ) ) {
// // 			step = 3020;
// // 		}
// // 		break;
// // 	case 3020:
// // 		step = 5000;
// // 		break;
// 	case 2500:
// 		step = 5000;
// 		break;
// 
// 		// 완료 
// 	case 5000:
// 		changeRunMode( RUNMODE_STOP, TRUE );
// 		step = 0;
// 		break;
// 	}
// }

void pa::CPThread::doInit()
{
	static int		DELAY_COUNT = 0;
	static double	F_POS[pa::AXIS_NUM] = { 0.0, 0.0, 0.0, 0.0, 0.0 };
	int& step = nStep_[RUNMODE_INIT];
	

	switch( step )
	{
	case 0: break;
	case 1: 
		//////////////////////////////////////////////////////////////////////////
		// 전체 버튼의 LED ON
		// PMotion->SendCommand( "P1022=1 P1021=1 P1040=1", NULL, 0 );
		change_external_button_led( pa::RUNMODE_INIT );
		step = 100;
		break;

	case 100:
		PAMotion->INIT();
		DELAY_COUNT = 10;
		step = 200;
		break;

	case 200:
		if( --DELAY_COUNT < 0 ) {
			step = 1000;
		}
		break;

		//////////////////////////////////////////////////////////////////////////
		// AutoLoader를 사용할 경우
		// 	case 1000:
		// 		step = PAutoLoader->IsUsingAutoLoader() == TRUE ? 1100 : 2000;
		// 		break;
		// 	case 1100:
		// 		PMotion->AL_Init_Loader_ARM( TRUE );
		// 		step = 1110;
		// 		break;
		// 	case 1110:
		// 		if( PMotion->AL_Init_Loader_ARM( FALSE ) ) {
		// 			step = 1200;
		// 		}
		// 		break;
		// 	case 1200:
		// 		PMotion->AL_Origin();
		// 		Sleep( 100 );
		// 		step = 1300;
		// 		break;
		// 	case 1300:
		// 		PMotion->AL_Init_PNC_ARM( TRUE );
		// 		step = 1310;
		// 		break;
		// 	case 1310:
		// 		if( PMotion->AL_Init_PNC_ARM( FALSE ) == TRUE ) {
		// 			step = 1400;
		// 		}
		// 		break;
		// 	case 1400:
		// 		step = 2000;
		// 		break;
	case 1000:
		step = 2000;
		break;

		//////////////////////////////////////////////////////////////////////////
		// XYZAB축 원점복귀
	case  2000:
		PAMotion->HOME( TRUE );
		Sleep(500);
		step = 2010;
		break;
	case 2010:
		step = 2100;
		break;
	case 2100:
		if( PPAStatus->GetPAStatus()->nServoHomeState != 0 ) {
			step = 2200;
		}
		break;

		//////////////////////////////////////////////////////////////////////////
		// XY, AB축을 Ready 위치로 이동한다 
		//////////////////////////////////////////////////////////////////////////
	case 2200:
		{
			int fTempPosA = (int)(PPAStatus->GetPAStatus()->fPosition[pa::AXIS_A] + 0.5) % 360;
			int fTempPosB = (int)(PPAStatus->GetPAStatus()->fPosition[pa::AXIS_B] + 0.5) % 360;

			if( fTempPosA < 90 && fTempPosA > -90 ) {
				F_POS[pa::AXIS_A] = 0.0;
			}
			else if( fTempPosA >= 90 ) {
				F_POS[pa::AXIS_A] = 180.0;
			}
			else {
				F_POS[pa::AXIS_A] = -180.0;
			}

			if( fTempPosB < 90 && fTempPosB > -90 ) {
				F_POS[pa::AXIS_B] = 0.0;
			}
			else if( fTempPosB >= 90 ) {
				F_POS[pa::AXIS_B] = 180.0;
			}
			else {
				F_POS[pa::AXIS_B] = -180.0;
			}
		}
		step = 2210;
		break;

		//////////////////////////////////////////////////////////////////////////
		// ZUp & AB 수평
	case 2210:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 X%.3f Y%.3f Z%.3f A%.3f B %.3f",
			PPAStatus->GetPAStatus()->fPosition[pa::AXIS_X],
			PPAStatus->GetPAStatus()->fPosition[pa::AXIS_Y],
			0.0,
			PPAStatus->GetPAStatus()->fPosition[pa::AXIS_A],
			PPAStatus->GetPAStatus()->fPosition[pa::AXIS_B] );
		step = 2220;
		break;

		SEND_CMD_MDA( step, 2220, 2230, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 2230, 2240 )

		//////////////////////////////////////////////////////////////////////////
		// A축 수평
	case 2240:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 X%.3f Y%.3f Z%.3f A%.3f B %.3f",
			PPAStatus->GetPAStatus()->fPosition[pa::AXIS_X],
			PPAStatus->GetPAStatus()->fPosition[pa::AXIS_Y],
			0.0,
			F_POS[pa::AXIS_A],
			PPAStatus->GetPAStatus()->fPosition[pa::AXIS_B] );
		step = 2250;
		break;

		SEND_CMD_MDA( step, 2250, 2260, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 2260, 2270 )

		//////////////////////////////////////////////////////////////////////////
		// B축 수평 
	case 2270:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 X%.3f Y%.3f Z%.3f A%.3f B %.3f",
			PPAStatus->GetPAStatus()->fPosition[pa::AXIS_X],
			PPAStatus->GetPAStatus()->fPosition[pa::AXIS_Y],
			0.0,
			F_POS[pa::AXIS_A],
			F_POS[pa::AXIS_B] );
		step = 2280;
		break;

		SEND_CMD_MDA( step, 2280, 2290, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 2290, 2300 )

		//////////////////////////////////////////////////////////////////////////
		// XY 이동 
	case 2300:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 X%.3f Y%.3f Z%.3f A%.3f B%.3f",
			PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_READYPOS][pa::AXIS_X],
			PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_READYPOS][pa::AXIS_Y],
			0.0,
			PPAStatus->GetPAStatus()->fPosition[pa::AXIS_A],
			PPAStatus->GetPAStatus()->fPosition[pa::AXIS_B] );
		step = 2310;
		break;

		SEND_CMD_MDA( step, 2310, 2320, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 2320, 2330 )

		//////////////////////////////////////////////////////////////////////////
		// AB 이동 
	case 2330:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 X%.3f Y%.3f Z%.3f A%.3f B%.3f",
			PPAStatus->GetPAStatus()->fPosition[pa::AXIS_X],
			PPAStatus->GetPAStatus()->fPosition[pa::AXIS_Y],
			0.0,
			PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_READYPOS][pa::AXIS_A],
			PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_READYPOS][pa::AXIS_B] );
		step = 2340;
		break;

		SEND_CMD_MDA( step, 2340, 2350, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 2350, 2360 )

	case 2360:
	//	step = 2500;
		step = 5000;
		break;

		//////////////////////////////////////////////////////////////////////////
		// AutoLoader 완료 확인 
		// 	case 2500:
		// 		step = ( PAutoLoader->IsUsingAutoLoader() == TRUE ) ? 2510 : 5000;
		// 		break;
		// 	case 2510:
		// 		if( PState->GetPmacState()->nOriginComplete_BlockLoader != 0 ) {
		// 			step = 3000;
		// 		}
		// 		break;
		// 
		// 		// Door Close 
		// 	case 3000:
		// 		PMotion->SendLineCommand( "M772" );
		// 		step = 3010;
		// 		break;
		// 	case 3010:
		// 		if( PMotion->MotionDone( TRUE ) ) {
		// 			step = 3020;
		// 		}
		// 		break;
		// 	case 3020:
		// 		step = 5000;
		// 		break;

		// 완료 
	case 5000:
		changeRunMode( RUNMODE_STOP, TRUE );
		step = 0;
		break;
	}
}

void pa::CPThread::doError()
{
	int& step = nStep_[RUNMODE_ERROR];

	//////////////////////////////////////////////////////////////////////////
	static int PREV_STEP_NO = -1;
	if( PREV_STEP_NO != step ) {
		PREV_STEP_NO = step;
		CString strLog;
		strLog.Format( _T("doError step = %d"), step );
		writeLog_EXT( strLog );
	}
	//////////////////////////////////////////////////////////////////////////

	switch( step )
	{
	case 0: break;
	case 1: 
		//////////////////////////////////////////////////////////////////////////
		// 2017.08.28. Error 로그 추가 
		PAMotion->RND_MSC();
		//////////////////////////////////////////////////////////////////////////
		// 2017.08.23 ERROR 모드 비교는 꼭 들어가야 함 
		if( hPrevRunMode_ == RUNMODE_RUN || hPrevRunMode_ == RUNMODE_PAUSE || hPrevRunMode_ == RUNMODE_ERROR ) { 
			if( PAMotion->IsStopStreamMode() == FALSE || bIsEMOError_ == TRUE ) {
				PPAStatus->SetNCFileState( NCFILE_STATE_ERROR, TRUE );
				if( !( hBackupExecpt_.hErr == pa::ERR_PNC && hBackupExecpt_.nErrCode == pa::PNC_ERR_NO_BLOCK_FOR_CONTINU_RUN ) ) {
				//	PPAStatus->SetNCFileMachiningLine( PPAStatus->GetThreadState()->nCurrentNCCodeStepNo, TRUE );
					PPAStatus->SetNCFileMachiningLine( nErrorLineNo_, TRUE );
				}
			}
		}

		//////////////////////////////////////////////////////////////////////////
		// ERROR 버튼의 LED만 ON
		// PMotion->SendCommand( "P1022=0 P1021=0 P1040=1", NULL, 0 );
		change_external_button_led( pa::RUNMODE_ERROR );

		//////////////////////////////////////////////////////////////////////////
		//
		if( bIsToolError_ == TRUE )
		{
			if( PAMotion->IsStopStreamMode() == TRUE ) 
			{
				step = 100;
			}
			else
			{
				//////////////////////////////////////////////////////////////////////////
				// 툴 에러이고, StreamMode일 경우 10번 step으로...
				step = 10;
				//////////////////////////////////////////////////////////////////////////
				// 2016.08.19 
				// => 위 조건에 hPrevRunMode가 RUN/PAUSE 일때 조건을 붙인다 
				// 2016.09.28 
				// => op 모드에서 툴 에러일 경우, hPrevRunMode는 RUNMODE_ERROR 임. 아래 조건을 사용할 수 없음 
/*				if( hPrevRunMode_ == RUNMODE_RUN || hPrevRunMode_ == RUNMODE_PAUSE )
				{
					step = 10;
				}
				else 
				{
					PPAStatus->SetNCFileState( NCFILE_STATE_ERROR, TRUE );
				//	PPAStatus->SetNCFileMachiningLine( nErrorLineNo_, TRUE );	// TORUN에서 에러난 것으로, Error LineNo는 저장하지 않는다 
					PAMotion->StopStreamMode();
				//	CloseNCFile();	// 2016.09.26
					step = 100;
				}
*/				//////////////////////////////////////////////////////////////////////////
				// 위 부분 주석처리하면 아래 코드 필요
				PPAStatus->SetNCFileState( NCFILE_STATE_ERROR, TRUE );
				PAMotion->StopStreamMode();
			}
		}
		else 
		{
			PPAStatus->SetNCFileState( NCFILE_STATE_ERROR, TRUE );
			// 2016.09.10 조건 추가  
			//  toStop에서 STOP 명령에 대해 통신에러가 났을 경우, 라인 번호가 리셋되는 현상때문에 아래 조건 추가 
			if( hPrevRunMode_ == RUNMODE_RUN || hPrevRunMode_ == RUNMODE_PAUSE ) {
				PPAStatus->SetNCFileMachiningLine( nErrorLineNo_, TRUE );
			}
			PAMotion->StopStreamMode();
			CloseNCFile();
			step = 100;
		}
		/*
		2016.09.28 위 조건식 변경에 따른 수정 
		if( step == 100 )
		{
		//	pa::PPAStatus->GetThreadState()->hCurrentScreen == SCRN_OPERATION
			// 2016.09.28. 현재 화면 모드가 OPERATION 일 경우에만, tool 에러 화면으로 전환 
			if( bIsToolError_ == TRUE ) // && ( pa::PPAStatus->GetThreadState()->hCurrentScreen == SCRN_OPERATION ) )
			{
				step = 10;
			}
		}
		*/
		if( step == 100 )
		{
			CloseNCFile();
		}

		break;

		//////////////////////////////////////////////////////////////////////////
		// 2017.11.28 
		//	- 툴의 길이 보정 여부에 따라, M149를 호출할지 (길이 보정 ok), 에러를 유지할지 (길이보정x) 결정 
	case 10:
		if( pa::PPAStatus->GetPAStatus()->nToolLengthUpdateFlag == 0 ) 
		{
			// 에러 유지 
			step = 100;
			break;
		}

		// M149 호출하는 루틴으로...
		change_external_button_led( pa::RUNMODE_RUN );

		PAMotion->RST();
		Sleep( 10 );
//		PAMotion->STOP();
		PAMotion->STOP(1);
		Sleep( 10 );

		PPAAsyncComm[0]->Reset();
		PPAAsyncComm[1]->Reset();
		step = 20;
		break;

	case  20:
		PPAStatus->GetThreadState()->bRemoteReset_ = TRUE;	// ERROR DIALOG를 숨긴다 
		nToolErrorHandlingCode_ = PConfig->pConfig_->nToolErrorOccure_HandlingCode;
		if( nToolErrorHandlingCode_ < 0 || nToolErrorHandlingCode_ >= 4 )
		{
			//////////////////////////////////////////////////////////////////////////
			// UserConfirm Dialog를 띄운다 
			CUserConfirmDlg::SHOW_DLG();
			// 사용자 응답을 대기 한다 
			nToolErrorHandlingCode_ = CUserConfirmDlg::WAIT_FOR_SELECT();
			// UserConfirm Dialog를 숨긴다 
			CUserConfirmDlg::HIDE_DLG();
		}

		nStep_[RUNMODE_RUN] = 20000;
		changeRunMode( RUNMODE_RUN, FALSE );
		step = 0;
		break;

		//////////////////////////////////////////////////////////////////////////
		// Spindle Stop, 집진기 Stop
	case 100:
// 		PAMotion->STOP();
// 		Sleep(10);
// 		PAMotion->STOP();
// 		Sleep(10);
// 		PAMotion->HALT();
// 		Sleep(10);
// 		PAMotion->HALT();
// 		Sleep(10);
		PAMotion->STOP(1);
		Sleep(100);
		PAMotion->M05();
		Sleep(100);
		PAMotion->M29();
		step = 0;
		break;
		//////////////////////////////////////////////////////////////////////////
	}

	if( step == 0 ) 
	{
		bIsToolError_ = FALSE;
		bIsEMOError_ = FALSE;
	}
}

void pa::CPThread::doPause()
{
	int& step = nStep_[RUNMODE_PAUSE];

	switch( step )
	{
	case 0: break;
	case 1: 
		if (pa::PPAStatus->GetPAStatus()->nM00CommandFlag == 0)
		{
			PAMotion->PAUSE();
		}
		step = 0;
		break;
	}
}

void pa::CPThread::doToRun2()
{
	static int DELAY;
	static int COUNT_SPINDLE_RUN;
	int& step = nStep_[RUNMODE_TORUN];
	char sztemp[128];
	int	 ntemp;

	//////////////////////////////////////////////////////////////////////////
	static int PREV_STEP_NO = -1;
	if( PREV_STEP_NO != step ) {
		PREV_STEP_NO = step;
		CString strLog;
		strLog.Format( _T("doToRun2 step = %d"), step );
		writeLog_EXT( strLog );
	}
	//////////////////////////////////////////////////////////////////////////

	switch( step )
	{
	case 0: break;
	case 1: 

#ifdef _SAVE_RUNTIME_
		pa::PPAStatus->SAVE_RUNNING_TIME(TRUE, pa::PPAStatus->GetThreadState()->hNCFileInfo.file_name );	// 초기화 
#endif
		logging_tool_status();

		checkLimitSensor();

		SET_ERROR_LINENO( 0 );
		//////////////////////////////////////////////////////////////////////////
		// 시작하기 전 리셋 
		hTransformVPst_.RESET();
		//////////////////////////////////////////////////////////////////////////
		// RUN 상태 LED만 ON
		change_external_button_led( pa::RUNMODE_RUN );
		//////////////////////////////////////////////////////////////////////////
		PPAStatus->GetThreadState()->RESET_LAST_USED_TOOL_CHANGED_LINENO();
		//////////////////////////////////////////////////////////////////////////
		// 2015.10.05 -> 이 곳에 있으면, 이어서 실행할 경우 문제 있음 
		// 		if( pmac::PState->GetPmacState()->nOperationOfM28_ == 1 )
		// 		{
		// 			// OperationOfM28_이 DRY(1)일 경우, 집진기 ON
		// 			PMotion->SendLineCommand( "M28" );
		// 		}
		//////////////////////////////////////////////////////////////////////////
		// DS200-5Z의 경우, 집진기를 Spindle로 연결한다 
		if( pa::MODEL_INFO.IsUsingCleanRoomSol() )
		{
			if( PPAStatus->GetPAStatus()->bInput[pa::IN20011_VacuumSelectSpindle_] == 0 ) {
				step = 2;
			}
			else {
				step = 8;
			}
		}
		else
		{
			// 4W(A/S) 모델일 경우, 물펌프를 끈다 
			step = 4;
		}
		break;
	case 2:
		PAMotion->IOT( pa::OUT20041_RoomCleaning, 0 );
		step = 8;
		break;
	case 4:
// 		switch( PConfig->pConfig_->nModelID )
// 		{
// 		case 1:	// 4W
// 		case 2:	// 4WA
// 		case 3:	// 4WAS 
// 			// 물펌프를 끈다
// 			if( PPAStatus->GetPAStatus()->bOutput[pa::OUT20048_WaterPumpOnSignal] != 0 ) {
// 				PAMotion->IOT( pa::OUT20048_WaterPumpOnSignal, 0 );
// 			}
// 			break;
// 		}
		if( pa::MODEL_INFO.GetM28Type() == pa::SModelInfo2::M28_TYPE_WET )
		{
			// 물펌프를 끈다
			if( PPAStatus->GetPAStatus()->bOutput[pa::OUT20048_WaterPumpOnSignal] != 0 ) {
				PAMotion->IOT( pa::OUT20048_WaterPumpOnSignal, 0 );
			}
		}
		step = 5;
		break;

		//////////////////////////////////////////////////////////////////////////
		// DS200-4WAS 모델일 경우, 처음부터 시작할때, SORZ 명령을 전송한다 (0:5Z, 1:4W, 2:4WA, 3:4WAS, 4:5P)
	case 5:
//		if( (PConfig->pConfig_->nModelID == 3) && !(nStartLineNo_ > 1) ) {
		if( pa::MODEL_INFO.IsUsingSORZCommandWhenToRun() && !(nStartLineNo_ > 1) ) {
			// SORZ 명령 전송 
			PAMotion->SORZ( TRUE );
			step = 6;
		}
		else {
			step = 8;
		}
		break;
	case 6:
		if( PAMotion->MotionDone( CPAAsyncComm::CMD_SORZ, TRUE ) ) {
			step = 8;
		}
		break;

		//////////////////////////////////////////////////////////////////////////
		// Stream Mode를 시작 한다 
// 	case 8:
// 		PAMotion->StartStreamMode();
// 		//////////////////////////////////////////////////////////////////////////
// 		step = 10; 
// 		break;
// 
// 		//////////////////////////////////////////////////////////////////////////
// 		// Z축 Up 하고, ATC 도어를 닫는다 
// 		// -> Z-UP 과 동시에 A, B축 0으로 이동 
// 		SEND_STREAM_CMD( step, 10, 20, "G00 G90 G53 Z0.0\r\n", "G00\r\n")
// 		MOVE_DNE_STREAM( step, 20, 30 )

		// 2017.08.23
		// prepare command 개수가 늘어나서, 정확한 라인 번호 카운트가 안됨
		// startstreammode 이전으로 옯긴다 
		SEND_CMD_MDA( step, 8, 10, "G00 G90 G53 Z0.0" )
		MOVE_DNE_MDA( step, 10, 20 )

	case 20:
		PAMotion->StartStreamMode();
		step = 30;
		break;

#ifdef _PA_G2400_
	case 30:
		if( PPAStatus->GetPAStatus()->bInput[pa::IN102_ATC_DOOR_CLOSE] == 0 ) {
			// ATC DOOR를 닫는다 (M702) 
			PAMotion->MDA( "M702" );
			step = 40;
		} else {
			step = 100;
		}
		break;
	case 40:
		if( PAMotion->MotionDone( CPAAsyncComm::CMD_RND_MDA, TRUE ) == TRUE ) {
			step = 100;
		}
		break;
#endif 
#ifdef _PA_G1600_
		// DS200-5Z일 경우, 집진기를 Spindle 쪽으로 돌린다 
	case 30:
	//	if(pa::PConfig)
		step = 100;
		break;
#endif 

	case 100:
		//////////////////////////////////////////////////////////////////////////
		// 이어서 실행 여부 확인 
		//////////////////////////////////////////////////////////////////////////
		step = ( nStartLineNo_ > 1) ? 190 : 3000;
		if( step == 3000 ) {
			// 처음부터 시작일 경우, 작업 시간을 초기화 한다
		//	PPAStatus->GetThreadState()->dwRunningTime = 0;
			PPAStatus->ResetRunningTime();
		}
		PPAStatus->GetThreadState()->dwFirstHalfRunningTime = 0;
		PPAStatus->GetThreadState()->dwSecondHalfRunningTime = 0;
		break;
	case 190:
		// 이어서 실행하더라도, 이전 상태를 복구하는지 확인한다 
		if( bRestoreBeforeRun_ == TRUE ) {
			step = 200;
		} else {
			// 작업 시간을 초기화 하지 않는다 
			step = 3000;
		}
		break;

	case 200:
		// 이어서 실행할 경우, 이어서 실행할 정보를 수집한다 
		// 2015.07.20. nStartLineNo_-1까지 복구하고, nStartLineNo 부터 재-시작 
		PContinueRunInfo->StartCheckingRunInfo( nStartLineNo_-1, &hTransformVPst_ );
		step = 210;
		break;
	case 210:
		if( PContinueRunInfo->IsComplete() == TRUE ) {
			step = 220;
		}
		break;
	case 220:
		if( PContinueRunInfo->IsError() == FALSE ) {
			step = 1000;
		} else {
			// 에러.
			throw CPException( ERR_PNC, PNC_ERR_INVALID_NCCODE, _T("pmac::CPThread::doToRun2(1)") );
		}
		break;

		//////////////////////////////////////////////////////////////////////////
		// 이어서 실행. 
		// 모든 축을 최기 위치로 이동 
		//////////////////////////////////////////////////////////////////////////

		//////////////////////////////////////////////////////////////////////////
		// Z축 UP -> A,B축이 동시에 0으로 이동 -> PA 버그 -> 그래서 stream 모드로 이동 
		SEND_STREAM_CMD( step, 1000, 1100, "G00 G90 G53 Z0.0\r\n", "G00\r\n")
		MOVE_DNE_STREAM( step, 1100, 1200 )

		//////////////////////////////////////////////////////////////////////////
		// 3, 4, 5 축에 대해 다르게 동작 
	case 1200:
		switch( pa::MODEL_INFO.GetNumAxis() )
		{
		case 3: step = 1210; break;		// 3축 
		case 4: step = 1300; break;		// 4축 
		case 5: step = 1400; break;		// 5축 
		default:
			ASSERT( FALSE );
			throw CPException( ERR_PNC, PNC_ERR_INVALID_RUNMODE, _T("pmac::CPThread::doToRun2(2)") );
		}
		break;

		// 3축 : Z0 -> X0Y0
		SEND_STREAM_CMD( step, 1210, 1220, "G01 F1000 G90 G53 X0 Y0\r\n", "G01\r\n" )
		MOVE_DNE_STREAM( step, 1220, 1230 )
	case 1230:
		step = 1500;
		break;

		// 4축 : Z0 -> A0/A180 -> X0Y0 -> A0
	case 1300:
		{
		//	double fAPos = PPAStatus->GetPAStatus()->fPosition[pa::AXIS_A];
			int fAPos = (int)(PPAStatus->GetPAStatus()->fPosition[pa::AXIS_A] + 0.5) % 360;
			if( fAPos > -90 && fAPos < 90 ) {
				sprintf_s( sztemp, 128, "G01 F1000 G90 G53 A0\r\n" );
			} 
			else if( fAPos >= 90 ) {
				sprintf_s( sztemp, 128, "G01 F1000 G90 G53 A180\r\n" );
			}
			else {
				sprintf_s( sztemp, 128, "G01 F1000 G90 G53 A-180\r\n" );
			}
		}
		PAMotion->SendStreamCommand( sztemp, TRUE );
		PAMotion->SendStreamCommand( "G01\r\n", TRUE );
		Sleep( 100 );
		step = 1310;
		break;
		MOVE_DNE_STREAM( step, 1310, 1320 )

		SEND_STREAM_CMD( step, 1320, 1330, "G01 F1000 G90 G53 X0 Y0\r\n", "G01\r\n" )
		MOVE_DNE_STREAM( step, 1330, 1340 )

		SEND_STREAM_CMD( step, 1340, 1350, "G01 F1000 G90 G53 A0\r\n", "G01\r\n" )
// 		MOVE_DNE_STREAM( step, 1350, 1360 )
		MOVE_DNE_STREAM( step, 1350, 1500 )

	case 1360:
		step = 1500;
		break;

		// 5축 : Z0 -> A0 -> X0 -> Y0 -> B0
		SEND_STREAM_CMD( step, 1400, 1410, "G01 F1000 G90 G53 A0\r\n", "G01\r\n" )
		MOVE_DNE_STREAM( step, 1410, 1420 )
		SEND_STREAM_CMD( step, 1420, 1430, "G01 F1000 G90 G53 X0\r\n", "G01\r\n" )
		MOVE_DNE_STREAM( step, 1430, 1440 )
		SEND_STREAM_CMD( step, 1440, 1450, "G01 F1000 G90 G53 Y0\r\n", "G01\r\n" )
		MOVE_DNE_STREAM( step, 1450, 1460 )
		SEND_STREAM_CMD( step, 1460, 1470, "G01 F1000 G90 G53 B0\r\n", "G01\r\n" )
		MOVE_DNE_STREAM( step, 1470, 1480 )

	case 1480:
		step = 1500;
		break;

		//////////////////////////////////////////////////////////////////////////
		// Tool 변경. 
	case 1500:
		if( PContinueRunInfo->GetToolNo() == 0 && 
			PPAStatus->GetPAStatus()->nCurrentToolNo != 0 )
		{
			PAMotion->SendStreamCommand( "M148\r\n", TRUE );
			PAMotion->SendStreamCommand( "G01\r\n", TRUE );
			Sleep( 300 );
			step = 1510;
		}
		else 
		{
			if( PContinueRunInfo->GetToolNo() == 0 ) 
			{
				// 툴을 들고 있을 필요 없음 
				step = 1510;
			}
			else 
			{
				// TOOL_NO는 NC 코드상에 나타나는 툴번호를 기준으로 사용할 수 있는 툴 번호를 찾은 것 
				int TOOL_NO = CGCodeHelper::CheckM140_M145_Restart( PContinueRunInfo->GetToolNo() );
				if( TOOL_NO == 0 ) 
				{
					// 사용할 수 있는 툴이 없음 
					throw CPException( ERR_PNC, PNC_ERR_Tool01+PContinueRunInfo->GetToolNo()-1, _T("pmac::CPThread::doToRun(1)") );
				}
				else 
				{
					if( TOOL_NO == PPAStatus->GetPAStatus()->nCurrentToolNo ) 
					{
						// 이미 툴을 가지고 있음 
						//////////////////////////////////////////////////////////////////////////
						// 2017.08.22. 툴을 가지고 있을 경우, 
						// 툴 길이 보정 여부를 확인 하고, 안되어 있을 경우, M207 매크로를 호출 한다 
						if( pa::PPAStatus->GetPAStatus()->nToolLengthUpdateFlag == 0 ) 
						{
							PAMotion->SendStreamCommand( "M207\r\n", TRUE );
							PAMotion->SendStreamCommand( "G01\r\n", TRUE );
						}
						//////////////////////////////////////////////////////////////////////////
						step = 1510;
					}
					else 
					{
						// 가지고 있는 툴이 다른것 임 
						sprintf_s( sztemp, 128, "T%d\r\n", TOOL_NO );
						PAMotion->SendStreamCommand( sztemp, TRUE );
						PAMotion->SendStreamCommand( "G01\r\n", TRUE );
						Sleep( 300 );
						step = 1510;
					}
				}
			}
		}
		step = 1510;
		break;
	case 1510:
		//////////////////////////////////////////////////////////////////////////
		// 2016.08.24
		//	- 위 tool change 에서 에러가 났을 경우,
		//	- 제어기가 에러 상태이기 때문에 "?" 명령에 대한 응답이 안온다 
		//	- 그래서 timeout 에러일 경우, 따로 처리 하도록 수정 
		try 
		{
			if( PAMotion->SendStreamCommand( "?\r\n", FALSE ) == 0 ) {
				step = 1520; 
			}
		}
		catch( CPException& e )
		{
			if( e.hErr == ERR_PNC && e.nErrCode == PNC_ERR_STREAM_SOCKET_TIMEOUT )
			{
				step = 0;
			}
			else 
			{
				throw e;
			}
		}
		//////////////////////////////////////////////////////////////////////////
		break;
	case 1520:
		step = 1600;
		break; 

		//////////////////////////////////////////////////////////////////////////
		// 최종 작업 위치로 이동 
		// 3,4,5 축 각각 따로 이동 
		//////////////////////////////////////////////////////////////////////////
	case 1600:
//		switch( PConfig->pConfig_->nNumAxis )
		switch( pa::MODEL_INFO.GetNumAxis() )
		{
		case 3: step = 1610; break;		// 3축 
		case 4: step = 1700; break;		// 4축 
		case 5: step = 1800; break;		// 5축 
		default:
			ASSERT( FALSE );
			throw CPException( ERR_PNC, PNC_ERR_INVALID_RUNMODE, _T("pa::CPThread::doToRun2(3)") );
		}
		break;

		// 3축 : X -> Y -> (Z)
	case 1610:	// X
		sprintf_s( sztemp, 128, "G01 F1000 G%d X%.3f\r\n", PContinueRunInfo->GetPositionCoordinate( AXIS_X ), PContinueRunInfo->GetPosition( AXIS_X ) );
		PAMotion->SendStreamCommand( sztemp, TRUE );
		PAMotion->SendStreamCommand( "G01\r\n", TRUE );
		Sleep( 100 );
		step = 1620;
		break;
		MOVE_DNE_STREAM( step, 1620, 1630 )

	case 1630:	// Y
		sprintf_s( sztemp, 128, "G01 F1000 G%d Y%.3f\r\n", PContinueRunInfo->GetPositionCoordinate( AXIS_Y ), PContinueRunInfo->GetPosition( AXIS_Y ) );
		PAMotion->SendStreamCommand( sztemp, TRUE );
		PAMotion->SendStreamCommand( "G01\r\n", TRUE );
		Sleep( 100 );
		step = 1640;
		break;
		MOVE_DNE_STREAM( step, 1640, 1650 )

	case 1650:
		step = 2000;
		break;

		// 4축 : A0/180 -> Y -> X -> A -> (Z)
	case 1700:	// A0/180
		{
		//	double fAPos = PContinueRunInfo->GetPosition( AXIS_A );
			int fAPos = (int)(PContinueRunInfo->GetPosition( AXIS_A ) + 0.5) % 360;
			if( fAPos > -90 && fAPos < 90 ) {
				sprintf_s( sztemp, 128, "G01 F1000 G90 G53 A0\r\n" );
			} 
			else if( fAPos >= 90 ) {
				sprintf_s( sztemp, 128, "G01 F1000 G90 G53 A180\r\n" );
			}
			else {
				sprintf_s( sztemp, 128, "G01 F1000 G90 G53 A-180\r\n" );
			}
		}
		PAMotion->SendStreamCommand( sztemp, TRUE );
		PAMotion->SendStreamCommand( "G01\r\n", TRUE );
		step = 1710;
		break;
		MOVE_DNE_STREAM( step, 1710, 1720 )
	case 1720:	// Y
		sprintf_s( sztemp, 128, "G01 F1000 G%d Y%.3f\r\n", PContinueRunInfo->GetPositionCoordinate( AXIS_Y ), PContinueRunInfo->GetPosition( AXIS_Y ) );
		PAMotion->SendStreamCommand( sztemp, TRUE );
		PAMotion->SendStreamCommand( "G01\r\n", TRUE );
		Sleep( 100 );
		step = 1730;
		break;
		MOVE_DNE_STREAM( step, 1730, 1740 )
	case 1740:	// X
		sprintf_s( sztemp, 128, "G01 F1000 G%d X%.3f\r\n", PContinueRunInfo->GetPositionCoordinate( AXIS_X ), PContinueRunInfo->GetPosition( AXIS_X ) );
		PAMotion->SendStreamCommand( sztemp, TRUE );
		PAMotion->SendStreamCommand( "G01\r\n", TRUE );
		Sleep( 100 );
		step = 1750;
		break;
		MOVE_DNE_STREAM( step, 1750, 1760 )
	case 1760:	// A
		sprintf_s( sztemp, 128, "G01 F1000 G%d A%.3f\r\n", PContinueRunInfo->GetPositionCoordinate( AXIS_A ), PContinueRunInfo->GetPosition( AXIS_A ) );
		PAMotion->SendStreamCommand( sztemp, TRUE );
		PAMotion->SendStreamCommand( "G01\r\n", TRUE );
		Sleep( 100 );
		step = 1770;
		break;
		MOVE_DNE_STREAM( step, 1770, 1780 )

	case 1780:
		step = 2000;
		break;

		// 5축 : A0 -> B -> Y -> X -> A -> (Z)
		SEND_STREAM_CMD( step, 1800, 1810, "G00 G90 G53 A0\r\n", "G00\r\n" )
		MOVE_DNE_STREAM( step, 1810, 1820 )

	case 1820:	// B
		sprintf_s( sztemp, 128, "G01 F1000 G%d B%.3f\r\n", PContinueRunInfo->GetPositionCoordinate( AXIS_B ), PContinueRunInfo->GetPosition( AXIS_B ) );
		PAMotion->SendStreamCommand( sztemp, TRUE );
		PAMotion->SendStreamCommand( "G01\r\n", TRUE );
		Sleep( 100 );
		step = 1830;
		break;
		MOVE_DNE_STREAM( step, 1830, 1840 )

	case 1840:	// Y
		sprintf_s( sztemp, 128, "G01 F1000 G%d Y%.3f\r\n", PContinueRunInfo->GetPositionCoordinate( AXIS_Y ), PContinueRunInfo->GetPosition( AXIS_Y ) );
		PAMotion->SendStreamCommand( sztemp, TRUE );
		PAMotion->SendStreamCommand( "G01\r\n", TRUE );
		Sleep( 100 );
		step = 1850;
		break;
		MOVE_DNE_STREAM( step, 1850, 1860 )
	case 1860:	// X
		sprintf_s( sztemp, 128, "G01 F1000 G%d X%.3f\r\n", PContinueRunInfo->GetPositionCoordinate( AXIS_X ), PContinueRunInfo->GetPosition( AXIS_X ) );
		PAMotion->SendStreamCommand( sztemp, TRUE );
		PAMotion->SendStreamCommand( "G01\r\n", TRUE );
		Sleep( 100 );
		step = 1870;
		break;
		MOVE_DNE_STREAM( step, 1870, 1880 )
	case 1880:	// A
		sprintf_s( sztemp, 128, "G01 F1000 G%d A%.3f\r\n", PContinueRunInfo->GetPositionCoordinate( AXIS_A ), PContinueRunInfo->GetPosition( AXIS_A ) );
		PAMotion->SendStreamCommand( sztemp, TRUE );
		PAMotion->SendStreamCommand( "G01\r\n", TRUE );
		Sleep( 100 );
		step = 1890;
		break;
// 		MOVE_DNE( step, 1890, 1900 )
//		MOVE_DNE_STREAM( step, 1890, 1990 )
// 	case 1890:
// 		if( PMotion->SendStreamCommand("?\r\n", FALSE ) == 0 ) {
// 			step = 1900;
// 		}
// 		Sleep( 200 );
// 		break;
		MOVE_DNE_STREAM( step, 1890, 1900 )

	case 1900:
		step = 2000;
		break;

		//////////////////////////////////////////////////////////////////////////
		// Spindle(M3/4/5), 집진기(M28/29), G90/91, Spindle 속도(S0000), FeedRate(F000), 속도모드(G0/1) 복구
	case 2000:
		//////////////////////////////////////////////////////////////////////////
		// 2016.06.09. 
		// 재시작시 튀는 현상 때문에 아래 profile 명령 위치 변경 후 테스트 
		sprintf_s( sztemp, 128, "profile %d\r\n", PContinueRunInfo->GetProfileNo() );
		PAMotion->SendStreamCommand( sztemp, TRUE );
		//////////////////////////////////////////////////////////////////////////

		sprintf_s( sztemp, 128, "G%02d\r\n", PContinueRunInfo->GetCoordinate() );		// G53
		PAMotion->SendStreamCommand( sztemp, TRUE );
		sprintf_s( sztemp, 128, "G%02d\r\n", PContinueRunInfo->GetMovingMode() );		// G90
		PAMotion->SendStreamCommand( sztemp, TRUE );
	//	sprintf_s( sztemp, 128, "M%02d\r\n", PContinueRunInfo->GetSpindle() );			// M03
	//	PAMotion->SendStreamCommand( sztemp, TRUE );
	//	sprintf_s( sztemp, 128, "S%d\r\n", PContinueRunInfo->GetSpindleSpeed() );		// S1000
	//	PAMotion->SendStreamCommand( sztemp, TRUE );
		sprintf_s( sztemp, 128, "F%d\r\n", PContinueRunInfo->GetFeedRate() );			// F1000
		PAMotion->SendStreamCommand( sztemp, TRUE );
		sprintf_s( sztemp, 128, "M%02d\r\n", PContinueRunInfo->GetDustCollection() );	// M28
		PAMotion->SendStreamCommand( sztemp, TRUE );
		Sleep( 100 );
	//	step = 2100;
		step = 2010;
		break;

		//////////////////////////////////////////////////////////////////////////
		// Spindle 동작 
	case 2010:
		COUNT_SPINDLE_RUN = 0;
		step = 2020;
		break;
	case 2020:
		sprintf_s( sztemp, 128, "S%d\r\n", PContinueRunInfo->nSpindleSpeedValues_[COUNT_SPINDLE_RUN] );	// S10000
		PAMotion->SendStreamCommand( sztemp, TRUE );
		if( COUNT_SPINDLE_RUN == 0 ) {
			sprintf_s( sztemp, 128, "M%02d\r\n", PContinueRunInfo->GetSpindle() );	// M03
			PAMotion->SendStreamCommand( sztemp, TRUE );
		}
		DELAY = GetTickCount();
		step = 2030;
		break;
	case 2030:
		{
			DWORD dwTimeout = PContinueRunInfo->nDwellValues_[COUNT_SPINDLE_RUN] * 1000;
			DWORD dwTime = GetTickCount() - DELAY;
			if( dwTime > dwTimeout ) {
				step = 2040;
			}
		}
		break;

	case 2040:
		COUNT_SPINDLE_RUN += 1;
		if( COUNT_SPINDLE_RUN >= PContinueRunInfo->nNumSpindleDwell_ ) {
			step = 2100;
		} else {
			step = 2020;
		}
		break;
		//////////////////////////////////////////////////////////////////////////

		//////////////////////////////////////////////////////////////////////////
		// Z축 이동 
	case 2100:
// 		sprintf_s( sztemp, 128, "G01 F1000 G%d Z%.3f\r\n", PContinueRunInfo->GetPositionCoordinate(AXIS_Z), PContinueRunInfo->GetPosition(AXIS_Z) );
		sprintf_s( sztemp, 128, "G01 G%d Z%.3f\r\n", PContinueRunInfo->GetPositionCoordinate(AXIS_Z), PContinueRunInfo->GetPosition(AXIS_Z) );
		PAMotion->SendStreamCommand( sztemp, TRUE );
		sprintf_s( sztemp, 128, "G%02d\r\n", PContinueRunInfo->GetMovingVel() );		// G01 
		PAMotion->SendStreamCommand( sztemp, TRUE );
		Sleep( 100 );
		step = 2110;
		break;
		MOVE_DNE_STREAM( step, 2110, 2120 )
	case 2120:
		step = 2200;
		break;

		// G53 or G54 ...
	case 2200:
		sprintf_s( sztemp, 128, "G%d\r\n", PContinueRunInfo->GetCoordinate() );
		PAMotion->SendStreamCommand( sztemp, TRUE );
		step = 2210;
		break;
		// profile 10 or 11 ...
	case 2210:
	//	sprintf_s( sztemp, 128, "profile %d\r\n", PContinueRunInfo->GetProfileNo() );
	//	PAMotion->SendStreamCommand( sztemp, TRUE );
		step = 3000;
		break;

		//////////////////////////////////////////////////////////////////////////
		// 실행 시작 
		//////////////////////////////////////////////////////////////////////////
	case 3000:
		step = 3100;
		break;

	case 3100:
		// 작업 정보 저장 
		ntemp = PNCFileMgr->GetCurrentWorkNCFileIndex();
		// 시작 시간 저장 
		PPAStatus->SetNCFileStartTime( FALSE );
		// 작업 상태 저장 
		PPAStatus->SetNCFileState( NCFILE_STATE_RUNNING, TRUE );
		//////////////////////////////////////////////////////////////////////////
		// NC File의 상태중 Finish를 0으로 만든다 
		PPAStatus->SetNCFileFinish( 0, TRUE );
		//////////////////////////////////////////////////////////////////////////
		changeRunMode( RUNMODE_RUN, TRUE );
		step = 0;
		break;
	}
}

void pa::CPThread::doRun()
{
	static DWORD	CHECK_TIME = 0;
	static BOOL		GET_NEW_LINE = FALSE;
	static BOOL		IS_LAST_COMMAND = FALSE;
	static BOOL		IS_M47_REPEAT = FALSE;
	static BOOL		IS_M30_PGM_END = FALSE;
	static BOOL		IS_NO_TOOL_FOR_USING = FALSE;		// 사용할 수 있는 툴이 없음 
	static int		ERROR_TOOL_NO = 0;
	static int		AL_FIRST_SENSING_INDEX = 0;
//	static int		N_BUFFERED_LINES = 0;
	static int		N_BUFFERED_COUNT = 0;
	static int		N_BUFFERING_COUNT= 0;
	static int		N_100_LINE_BUFFERING = 0;			// 100라이이 버퍼링 되면, 상태를 읽을 수 있도록 리턴 한다 
	static int		DELAY_COUNT = 0; 

	static int	N_BUFF_MIN = 0;
	static int	N_BUFF_MAX = 0;
	static int	N_BUFF_OVER_5000 = 0;	// 버퍼링이 5000라인 이상이면 min 값을 저장한다 
	static int	N_PREV_BUFF_COUNT = 0;

	int& step = nStep_[RUNMODE_RUN];
	char sztemp[64];

	//////////////////////////////////////////////////////////////////////////
	// mechining_line를 갱신 한다 
	// 2016.09.26. tool 에러 처리를 하는 동안, 잠시 멈춘다 
	if( !( step >= 20000 && step <= 25010 ) )
	{
		PPAStatus->GetThreadState()->hNCFileInfo.machining_lines = PPAStatus->GetThreadState()->nCurrentNCCodeStepNo;
	}
	//////////////////////////////////////////////////////////////////////////

	switch( step )
	{
	case 0: break;
	case 1:
		GET_NEW_LINE	= TRUE;
		IS_LAST_COMMAND	= FALSE;
		IS_M47_REPEAT	= FALSE;
		IS_M30_PGM_END	= FALSE;
		IS_NO_TOOL_FOR_USING = FALSE;
		N_BUFFERING_COUNT= 10000; //20000; //10000; //5000;
		N_100_LINE_BUFFERING = 0;
		SET_ERROR_LINENO( 0 );

		N_BUFF_MIN = 10000;
		N_BUFF_MAX = 0;
		N_BUFF_OVER_5000 = 0;
		N_PREV_BUFF_COUNT= 0;
		step = 100;
		break;

#ifdef _USE_AUTOLOADER_
		//////////////////////////////////////////////////////////////////////////
		// 블록 로딩 
		//////////////////////////////////////////////////////////////////////////
	case 100:
		step = bIsNeedBlockLoading_ ? 300 : 900;
		break;

	case 300:
		doItemLoading( TRUE );
		step = 310;
		break;
	case 310:
		if ( doItemLoading( FALSE ) ) {
			step = 320;
		}
		break;
	case 320:
		// 2015.02.28. 데모 모드 기능 추가 
		if( PAutoLoader->GetWorkIndex() == -1 ) {
			// 데모 모드 사용 여부를 확인하고, 
			if( !PPAStatus->GetThreadState()->bIsDemoMode_ ) {
				// For 5A, do not throw error but skip.
//				if (PConfig->pConfig_->nModelID == 5) {
				if( pa::MODEL_INFO.GetModelID() == pa::SModelInfo2::MODEL_5A ) {
					PAMotion->StopStreamMode();
					Sleep(100);
					PAMotion->STOP( 1 );
					step = 5900;	
				} else {
					// 데모 모드가 아닐 경우, 
					// 사용할 수 있는 블록이 없음 에러 
					throw CPException( ERR_PNC, PNC_ERR_AutoLoaderEmpty, _T("pmac::CPThread::doRun(1)") );
				}
				break;
			} 
			else {
				// 데모 모드일 경우,
				// 모든 블록의 상태를 Ready로 만들고, 다시 로딩 한다 
//				if (PConfig->pConfig_->nModelID == 5) {
				if( pa::MODEL_INFO.GetModelID() == pa::SModelInfo2::MODEL_5A ) {
					PAMotion->StopStreamMode();
					Sleep(100);
					PAMotion->STOP( 1 );
					step = 5900;	
				} else {
					PAutoLoader->SetBlockState_All_Before( -1 );
					step = 300;
				}
				break;
			}
		} else {
			// 블록을 로딩 했음 
			PAutoLoader->SetBlockState( PAutoLoader->GetValidItemSlotIndex(), BLOCK_STATE_RUNNING );
		}
		step = 900;
		break;
#else 
	case 100:
		step = 900;
		break;
#endif

		//////////////////////////////////////////////////////////////////////////
		// Stream 모드를 시작 한다 
		//////////////////////////////////////////////////////////////////////////
	case 900:
		SET_ERROR_LINENO( 0 );			// 에러 발생 라인 번호를 0으로...
		GET_NEW_LINE = TRUE;
		bIsSensingExistBlock_ = TRUE;
		if( bIsNeedBlockLoading_ ) {
			PAutoLoader->SetBlockState( PAutoLoader->GetWorkIndex(), BLOCK_STATE_RUNNING );
		}

		//////////////////////////////////////////////////////////////////////////
		step = 1000;
		break;

		//////////////////////////////////////////////////////////////////////////
		// NC Code 다운로드 
		//////////////////////////////////////////////////////////////////////////
	case 1000:
		{
			static char	STR_CMD[256];
			static char STR_COMMAND[256];

NEXT_LINE:

			//////////////////////////////////////////////////////////////////////////
			// mechining_line를 갱신 한다 
			// 2016.09.27. 위에 같은 코드가 있음 
// 			PPAStatus->GetThreadState()->hNCFileInfo.machining_lines = PPAStatus->GetThreadState()->nCurrentNCCodeStepNo;
			//////////////////////////////////////////////////////////////////////////

			if( GET_NEW_LINE==TRUE ) 
			{
				// 2017.03.16. 한번에 10 라인씩 버퍼링 하도록 테스트 
				// NC 파일 코드를 읽는다 
				memset((void*)STR_CMD, 0, sizeof(char)*256);
				IS_LAST_COMMAND = PNCFile->GetNextLine( STR_CMD );	// copy
				IS_LAST_COMMAND = !IS_LAST_COMMAND;

				//////////////////////////////////////////////////////////////////////////
				// Tool Change 명령으로 M140-M147이 들어오면 T1-T8로 바꿔준다
				if ( (STR_CMD[0] == 'M' || STR_CMD[0] == 'm') &&
					 STR_CMD[1] == '1' && STR_CMD[2] == '4' && 
					 STR_CMD[3] >= '0' && STR_CMD[3] <= '7')
				{
					STR_CMD[0] = 'T';
					STR_CMD[1] = STR_CMD[3] + 1;
					STR_CMD[2] = STR_CMD[3] = NULL;
				}

				//////////////////////////////////////////////////////////////////////////
				// Tool Change 명령으로 T01, T001 등 숫자 앞에 0이 붙으면 T1로 바꿔준다
				if ( (STR_CMD[0] == 'T' || STR_CMD[0] == 't') &&
					 STR_CMD[1] == '0')
				{
					char szTempCMD[256];
					int toolnum;
					memset((void*)szTempCMD, 0, sizeof(char)*256);
					for (int i = 0; i < 255; i++)
					{
						szTempCMD[i] = STR_CMD[i+1];
					}
					toolnum = (int)atoi(szTempCMD);
					memset((void*)STR_CMD, 0, sizeof(char)*256);
					sprintf( STR_CMD, "T%d", toolnum);
				}

				//////////////////////////////////////////////////////////////////////////
				// GCode를 확인한다. 주석문 제거. M30, M47등 확인 
				int nToolNo = 0;
				EN_CHECK_NC_CODE hCheckNCCode = checkNCCode( STR_CMD, &ERROR_TOOL_NO, &nToolNo );
	
				//////////////////////////////////////////////////////////////////////////
				// 마지막 사용한 툴 번호화 NC-File의 라인 번호를 저장한다 
				if( nToolNo != 0 ) {
					int line_no = PNCFile->GetWorkLine();
					PPAStatus->GetThreadState()->ADD_LAST_USED_TOOL_LINENO( line_no );	// tool change 라인을 모두 저장 한다 
				}
				//////////////////////////////////////////////////////////////////////////

				sprintf_s( STR_COMMAND, 256, "%s\r\n", STR_CMD );

// 				//////////////////////////////////////////////////////////////////////////
// 				EN_CHECK_NC_CODE hCheckNCCode;
// 
// 				memset( (void*)STR_COMMAND, 0, 2560 );
// 
// 				for( int k = 0; k<10; k++ )
// 				{
// 					memset( (void*)STR_CMD, 0, 256 );
// 					IS_LAST_COMMAND = FALSE;
// 					IS_LAST_COMMAND = PNCFile->GetNextLine( STR_CMD );	// 마지막 데이터이면 FALSE
// 				//	IS_LAST_COMMAND != IS_LAST_COMMAND;
// 					if( IS_LAST_COMMAND == TRUE ) { 
// 						IS_LAST_COMMAND = FALSE;
// 					} else {
// 						IS_LAST_COMMAND = TRUE;
// 					}
// 
// 					int nToolNo = 0;
// 					hCheckNCCode = checkNCCode( STR_CMD, &ERROR_TOOL_NO, &nToolNo );
// 
// 					if( nToolNo != 0 ) {
// 						int line_no = PNCFile->GetWorkLine();
// 						PPAStatus->GetThreadState()->ADD_LAST_USED_TOOL_LINENO( line_no );
// 					}
// 
// 					strcat( STR_COMMAND, STR_CMD );			// 명령을 붙인다 
// 					strcat( STR_COMMAND, "\r\n" );			// 
// 
// 					if( IS_LAST_COMMAND ||					// 마지막 명령이거나 
// 						hCheckNCCode!= CHECK_NC_CODE_RUN )	// 정상 처리가 아니면 
// 					{
// 						break;								// 빠져 나온다 
// 					}
// 				}
// 				//////////////////////////////////////////////////////////////////////////
			
#ifdef _DEBUG
// 				CString strDebug = hcutil::ASCII_TO_CSTRING( STR_COMMAND );
// 				TRACE( strDebug ); //TRACE( _T("\n") );
#endif

				/*
				enum EN_CHECK_NC_CODE {
					CHECK_NC_CODE_RUN = 0,			// 정상 처리 
					CHECK_NC_CODE_M30,				// 코드에 M30 포함 
					CHECK_NC_CODE_M47,				// 코드에 M47 포함 
					CHECK_NC_CODE_ERROR,			// 코드 에러 
					CHECK_NC_CODE_SKIP,				// 라인 스킵
					CHECK_NC_CODE_TOOL_OVERTIME,	// 툴 사용시간 지남
					CHECK_NC_CODE_NUM				// 
				};
				*/
				switch( hCheckNCCode )
				{
				case CHECK_NC_CODE_RUN:				// 정상 처리 
					N_BUFFERED_COUNT= PAMotion->SendStreamCommand( STR_COMMAND, FALSE );
					GET_NEW_LINE	= N_BUFFERED_COUNT >= N_BUFFERING_COUNT ? FALSE : TRUE;
					IS_M30_PGM_END	= FALSE;
					IS_M47_REPEAT	= FALSE;
					break;	
				case CHECK_NC_CODE_M30:				// 코드에 M30 포함 
					N_BUFFERED_COUNT= PAMotion->SendStreamCommand( STR_COMMAND, FALSE );				
					GET_NEW_LINE	= N_BUFFERED_COUNT >= N_BUFFERING_COUNT ? FALSE : TRUE;
					IS_M30_PGM_END	= TRUE;
					IS_M47_REPEAT	= FALSE;
					break;
				case CHECK_NC_CODE_M47:				// 코드에 M47 포함 
//					N_BUFFERED_COUNT= PAMotion->SendStreamCommand( STR_COMMAND, FALSE );
//					GET_NEW_LINE	= N_BUFFERED_COUNT >= N_BUFFERING_COUNT ? FALSE : TRUE;
					N_BUFFERED_COUNT= PAMotion->SendStreamCommand( "M30\r\n", FALSE );
					GET_NEW_LINE	= FALSE;
					IS_M30_PGM_END	= FALSE;
					IS_M47_REPEAT	= TRUE;
					break;
				case CHECK_NC_CODE_ERROR:			// 코드 에러 (checkNCCode 함수에서 이 값을 리턴하지 않음)
					// 에러. 
					throw CPException( ERR_PNC, PNC_ERR_INVALID_NCCODE, _T("pmac::CPThread::doRun(2)") );
					break;
				case CHECK_NC_CODE_SKIP:			// 라인 스킵
// 					N_BUFFERED_COUNT= PAMotion->SendStreamCommand( STR_COMMAND, FALSE );
// 					GET_NEW_LINE	= N_BUFFERED_COUNT >= N_BUFFERING_COUNT ? FALSE : TRUE;
// 					IS_M30_PGM_END	= FALSE;
// 					IS_M47_REPEAT	= FALSE;
					break;
				case CHECK_NC_CODE_TOOL_OVERTIME:	// 툴 에러. 툴 사용 시간이 지났고, 사용할 수 있는 연관 툴도 없음  
					IS_NO_TOOL_FOR_USING= TRUE;
					IS_M30_PGM_END		= FALSE;
					IS_M47_REPEAT		= FALSE; 
					GET_NEW_LINE		= FALSE;
					// NCFile 에서 Work Line을 재-조정 한다 
					{
						int n = PNCFile->GetWorkLine();
						n = n -1;
					}
					PNCFile->SetWorkLine( PNCFile->GetWorkLine() - 1 );
					break;
				}
			}
			else 
			{
				//////////////////////////////////////////////////////////////////////////
				// 제어기에 버퍼링 라인이 ㅤㄲㅘㄲ 찾기 때문에 "?"를 보내서 상태 데이터만 업데이트 한다 
				N_BUFFERED_COUNT= PAMotion->SendStreamCommand( "?\r\n", FALSE );		
				GET_NEW_LINE	= N_BUFFERED_COUNT >= N_BUFFERING_COUNT ? FALSE : TRUE;
				//////////////////////////////////////////////////////////////////////////
			}
// 2017.03.13
#ifdef _DEBUG
			{
				CString strDbg;
				strDbg.Format( _T("BUFFERED COUNT : %d\n"), N_BUFFERED_COUNT );
				TRACE( strDbg );
			}
#endif

			// 2017.03.13 
// 			static int N_DBG_SSS = 0;
// 			if( N_BUFFERED_COUNT < 10 ) {
// 				if( N_DBG_SSS == 0 ) {
// 					N_DBG_SSS = 1;
// 					// logging 
// 					writeLog_AutoCal( _T("\n<<<BUFFERING UNDER 10>>>\n"), FALSE );
// 					TRACE( _T("<<<BUFFERING UNDER 10>>>\n") );
// 				}				
// 			} else {
// 				N_DBG_SSS = 0;
// 			}
			if( N_BUFFERED_COUNT > 2500 ) { N_BUFF_OVER_5000 = 1; }
// 			if( N_BUFFERED_COUNT > N_BUFF_MAX ) {
// 				N_BUFF_MAX = N_BUFFERED_COUNT; 
// 			}
// 			if( N_BUFF_OVER_5000==1 ) {
// 				if( N_BUFFERED_COUNT < N_BUFF_MIN ) {
// 					N_BUFF_MIN = N_BUFFERED_COUNT;
// 				}
// 			}

			if( N_BUFF_OVER_5000==1 && abs(N_PREV_BUFF_COUNT - N_BUFFERED_COUNT) > 1000 ) { // 500
				N_PREV_BUFF_COUNT = N_BUFFERED_COUNT;
				static TCHAR SZ_LOG[128];
				_stprintf_s( SZ_LOG, 128, _T("<<< BD : %d - %d"), PNCFile->GetWorkLine(), N_BUFFERED_COUNT );
				writeLog_AutoCal( SZ_LOG, FALSE );
			}

			if( GET_NEW_LINE ) 
			{
				N_100_LINE_BUFFERING += 1;

				//////////////////////////////////////////////////////////////////////////
				// update buffering line no.
				PPAStatus->GetThreadState()->nBufferingLine = PNCFile->GetWorkLine();
				//////////////////////////////////////////////////////////////////////////

				// push가 성공 했고,
				if( IS_LAST_COMMAND ) {
					// 마지막 명령이면 종료 
					step = 2000;
				}
				else
				{
					// 마지막 명령이 아니면,
					if( IS_M30_PGM_END == TRUE || IS_M47_REPEAT == TRUE ) {
						// M30 or M47이면 종료
						step = 2000;
					} 
					else {
						// 마지막 명령이 아니면, 바로 다음 명령 다운 로드 
						if( PPAStatus->GetRunMode() != pa::RUNMODE_RUN ) {
							break;
						}
						// 100라인을 연속으로 버퍼링 했다면, 한템포 쉬어 간다 
						if( N_100_LINE_BUFFERING >= 300 ) { //400 ) {		// 50 -> 100 -> 200 -> 500 2017.03.17
							N_100_LINE_BUFFERING = 0;
							break;
						}
						goto NEXT_LINE;
					}
				}
			} 
			else {
				// push 하지 못했으므로, 한 텀포 쉬어 간다 
				N_100_LINE_BUFFERING = 0;
				// 만약 tool 에러 상황이면, 2000 step으로...이전 까지 버퍼링된 코드를 실행한다 
				if( IS_NO_TOOL_FOR_USING == TRUE ) {
					step = 2000;
				}
				break;	
			}
		}
		break;

	case 2000:
		// PNCFile의 WorkLine과 실제 실행 라인을 비교해서, 같아 질때 까지 대기 
		// PA 제어기의 경우, Stream 모드에서 가공 코드를 모두 소진해서 끝나면 LineNumber를 1로 리턴 한다
		// 그리고 Stream Stop 하면 LineNumber를 0을 리턴한다 
		step = 2100;	// MotionDone이 PA제어기 모드의 IDLE 상태를 보기 때문에, 아래 함수에서 끝났는지 확인한다 
		DELAY_COUNT = 10;
		break;
	case 2100:
		// 가공이 끝날때 까지 대기. "?" 명령을 보내서 상태 데이터(status-code, line-number, buffer-count)를 업데이트 한다 
// 		if( --DELAY_COUNT <= 0 ) 
// 		{
// 			N_BUFFERED_COUNT= PAMotion->SendStreamCommand( "?\r\n", FALSE );		
// 			DELAY_COUNT = 10;
// 		}
// 		else 
// 		{
// 			break;
// 		}
// 		{
// 			int rnd_state = PPAStatus->GetPAStatus()->nRunStatus;
// 			CString strdbg;
// 			strdbg.Format( _T("rnd_state : %d\n"), rnd_state );
// 			TRACE( strdbg );
// 		}
// 		if( PPAStatus->GetPAStatus()->nRunStatus == 0 || N_BUFFERED_COUNT <= 0 ) { 
// 			// 가공 라인을 0으로 초기화 한다 
// 			PPAStatus->GetThreadState()->nStartingNCCodeStepNo = 0;
// 			PPAStatus->GetThreadState()->nNumberOfPreparingStep= 0;
// 			step = 2200;
// 		}
		// 2016.09.27
		// 아래 코드에서 0으로 초기화 해서, tool 에러시 잘못된 라인 번호가 들어가는 것으로 추정됨.
		// 변수를 초기화 하는 코드는 StopStreamMode에서 하는 것으로 수정해서 테스트 해봐야 함 
		//if( PPAStatus->GetPAStatus()->nRunStatus == 0 || N_BUFFERED_COUNT <= 10 ) 
		
		// 2016.10.12 debug 
#ifdef _DEBUG
		{
			CString strDbg;
			strDbg.Format( _T("RunStatus(%d) N_BUFFERED_COUNT(%d)\n"), PPAStatus->GetPAStatus()->nRunStatus, N_BUFFERED_COUNT );
			TRACE( strDbg );
		}
#endif
		
		// 2016.10.17. <=1 하면 M30 실행중 "?" 명령이 들아 왔을때, "?"에 대한 응답을 못 받는 현상이 있는것 같음 
		// 일단 다시 <=10으로 수정 후 배포 
		if( PPAStatus->GetPAStatus()->nRunStatus == 0 || N_BUFFERED_COUNT <= 10 ) //N_BUFFERED_COUNT <= 1)
		{
			// 가공 라인을 0으로 초기화 한다 
		//	PPAStatus->GetThreadState()->nStartingNCCodeStepNo = 0;
		//	PPAStatus->GetThreadState()->nNumberOfPreparingStep= 0;
			step = 2200;
			break;
		}
		else 
		{
			if( --DELAY_COUNT <= 0 ) 
			{
				N_BUFFERED_COUNT= PAMotion->SendStreamCommand( "?\r\n", FALSE );		
				DELAY_COUNT = 20;
			}
		}
		break;
	case 2200:
		// 0(idle), 1(running), 2(paused), 3(error)
		{
			int temp = PPAStatus->GetPAStatus()->nRunStatus;
			if( PPAStatus->GetPAStatus()->nRunStatus == 0 || IS_NO_TOOL_FOR_USING == TRUE ) 
			{
				step = 2210;
			}
		}
		break;
	case 2210:
		if( IS_M47_REPEAT ) {
			PAMotion->StopStreamMode();
			Sleep( 100 );
			// 현재 NC 파일 재 실행.
			PNCFile->ResetWorkLine();
			step = 900;
			PAMotion->StartStreamMode();
		} else {
			step = 2300;
		}
		break;
	case 2300:
		if( IS_M30_PGM_END ) {
			// NC 파일의 첫 번째 라인을 가르키도록 수정 
			PNCFile->ResetWorkLine();
		}
		step = 2400;
		break;
	case 2400:
		if( IS_NO_TOOL_FOR_USING ) 
		{
			IS_NO_TOOL_FOR_USING = FALSE;	// 변수 초기화 

			switch( ERROR_TOOL_NO )  
			{
			case 1: throw CPException( ERR_PNC, PNC_ERR_Tool01, _T("pmac::CPThread::doRun(3)") ); break;
			case 2: throw CPException( ERR_PNC, PNC_ERR_Tool02, _T("pmac::CPThread::doRun(4)") ); break;
			case 3: throw CPException( ERR_PNC, PNC_ERR_Tool03, _T("pmac::CPThread::doRun(5)") ); break;
			case 4: throw CPException( ERR_PNC, PNC_ERR_Tool04, _T("pmac::CPThread::doRun(6)") ); break;
			case 5: throw CPException( ERR_PNC, PNC_ERR_Tool05, _T("pmac::CPThread::doRun(7)") ); break;
			case 6: throw CPException( ERR_PNC, PNC_ERR_Tool06, _T("pmac::CPThread::doRun(8)") ); break;
			case 7: throw CPException( ERR_PNC, PNC_ERR_Tool07, _T("pmac::CPThread::doRun(9)") ); break;
			case 8: throw CPException( ERR_PNC, PNC_ERR_Tool08, _T("pmac::CPThread::doRun(10)") ); break;
			case 9: throw CPException( ERR_PNC, PNC_ERR_Tool09, _T("pmac::CPThread::doRun(12)") ); break;
			case 10: throw CPException( ERR_PNC, PNC_ERR_Tool10, _T("pmac::CPThread::doRun(13)") ); break;
			case 11: throw CPException( ERR_PNC, PNC_ERR_Tool11, _T("pmac::CPThread::doRun(14)") ); break;
			case 12: throw CPException( ERR_PNC, PNC_ERR_Tool12, _T("pmac::CPThread::doRun(15)") ); break;
			default:throw CPException( ERR_PNC, PNC_ERR_ToolUK, _T("pmac::CPThread::doRun(11)") ); break;
			}
		}

		//////////////////////////////////////////////////////////////////////////
		// Steram 모드 종료 
		PAMotion->StopStreamMode();
		//////////////////////////////////////////////////////////////////////////
		// 2017.03.13 
// 		{
// 			CString strDbg;
// 			strDbg.Format( _T("<<< BUFFERED_MIN : %d >>>\n"), N_BUFF_MIN );
// 			writeLog_AutoCal( strDbg, FALSE );
// 			strDbg.Format( _T("<<< BUFFERED_MAX : %d >>>\n"), N_BUFF_MAX );
// 			writeLog_AutoCal( strDbg, FALSE );
// 		}
		step = 5000;	// 종료 
		break;

		//////////////////////////////////////////////////////////////////////////
		// 가공 코드 종료 및 블록 언로딩 
	case 5000: {
		bIsSensingExistBlock_ = FALSE;

		if( PAutoLoader->IsUsingAutoLoader() == TRUE ) {
			// 
			int nWorkIndex = PAutoLoader->GetWorkIndex();
			if( nWorkIndex != -1 ) 
			{
				// 자동으로 블록을 로딩했을 경우,
				BOOL bExistUnloadingPos = ( PAutoLoader->GetBlockState( nWorkIndex ) == BLOCK_STATE_RUNNING ||
											PAutoLoader->GetBlockState( nWorkIndex ) == BLOCK_STATE_ERROR );
				if( bIsPressStopButton_ == FALSE && bExistUnloadingPos == TRUE ) {
					// 블록 Unloading. 사용자가 Stop 버튼을 누르지 않고, 언로딩 위치가 running / error 일 경우,
					bIsNeedBlockUnloading_ = TRUE;
				} 
				else 
				{
					if( bIsPressStopButton_ == FALSE )
					{
						// 사용자가 Stop 버튼을 누르지 않았으므로, 
						// 작업은 Complete, NC 파일 닫고,
						if( bIsNeedBlockLoading_ == TRUE ) 
						{
							PAutoLoader->SetBlockState( nWorkIndex, BLOCK_STATE_COMPLETE );
						}
					}
					bIsNeedBlockUnloading_ = FALSE;
				}
			}
			else 
			{
				bIsNeedBlockUnloading_ = FALSE;
			}
		} 
		else 
		{
			bIsNeedBlockUnloading_ = FALSE;
		}

		// TODO: This is an edge case senario. This will be removed after we clean up the logic.
		int nextValidItemSlotIndex = PAutoLoader->GetNextValidItemSlotIndex();
		// No need to unload if the next valid item is from the same slot.
		if ( PAutoLoader->IsUsingAutoLoader() && nextValidItemSlotIndex != -1 && nextValidItemSlotIndex == PAutoLoader->GetWorkIndex() ) {
			bIsNeedBlockUnloading_ = FALSE;
		}

		//////////////////////////////////////////////////////////////////////////
		// 블록 언로딩을 하지 않을 경우,
		if( bIsNeedBlockUnloading_ == FALSE ) {
			step = 5900;
		} else {
			step = 5100;
		}
		//////////////////////////////////////////////////////////////////////////
		break;
	}

		//////////////////////////////////////////////////////////////////////////
		// 블록 언로딩 
		//////////////////////////////////////////////////////////////////////////
	case 5100:
		step = 5300;
		break;
#ifdef _USE_AUTOLOADER_
	case 5300:
		if( PAutoLoader->IsUsingAutoLoader() == TRUE && bIsNeedBlockUnloading_ == TRUE ) {
			step = 5400;
		} else {
			step = 5900;
		}
		break;
	case 5400:
		if( ( PConfig->pConfig_->bUsingDetectBlock == TRUE ) && 
			( PPAStatus->GetPAStatus()->bInput[pa::IN20017_DetectedBlock] == FALSE ) )	//  TODO: might have to fix this	
		{
			// 블록이 없다 
			PAutoLoader->SetBlockState( PAutoLoader->GetWorkIndex(), BLOCK_STATE_LOST );
			step = 5900;
		}
		else 
		{
			step = 5410;
		}
		break;

	case 5410:
		doItemUnloading( TRUE );
		step = 5420;
		break;
	case 5420:
		if( doItemUnloading( FALSE ) ) {
			step = 5430;
		}
		break;
	case 5430:
		step = 5900;
		break;
#else 
	case 5300:
		step = 5900;
		break;
#endif

		//////////////////////////////////////////////////////////////////////////
	case 5900:
		step = 6000;
		break;
	case 6000:
		changeRunMode( RUNMODE_TOSTOP, TRUE );
		step = 0;
		break;

		//////////////////////////////////////////////////////////////////////////
		// AutoLoader ReFill 동작 
		//////////////////////////////////////////////////////////////////////////
	case 10000:
		AL_FIRST_SENSING_INDEX = -1;
		// 팔 접고, Cassette 방향으로..
		PAMotion->AL_Init_Loader_ARM( TRUE );
		step = 10010;
		break;
	case 10010:
		if( PAMotion->AL_Init_Loader_ARM( FALSE ) ) {
			step = 10100;
		}
		break;

	case 10100:
		ReturnItem( TRUE );
		step  = 10101;
		break;
	case 10101:
		if ( ReturnItem( FALSE ) ) {
			// If rescan happens inside `ReturnItem`, no need to rescan again.
			step = hasRescanForRefill_ ? 13000 : 10102;
			hasRescanForRefill_ = FALSE;
		}
		break;

	case 10102:
		doAutoloaderRescan(TRUE);
		step = 11000;
		break;
	case 11000:
		if (doAutoloaderRescan(FALSE)) {
			step = 13000;
		}
		break;

	// 종료 
	case 13000:
		changeRunMode( RUNMODE_STOP, TRUE );
		step = 0;
		break;

	case 14000:
		ReturnItem( TRUE );
		step  = 14001;
		break;
	case 14001:
		if ( ReturnItem( FALSE ) ) {
			changeRunMode( RUNMODE_STOP, TRUE );
		}
		break;

		//////////////////////////////////////////////////////////////////////////
		// Tool 에러. 리커버리
		// 작업 NC파일의 작업 위치를 툴 교체 위치로 변경 한다 - 20151121
		//////////////////////////////////////////////////////////////////////////
		// 에러난 툴을 갔다 놓는다 
		SEND_CMD_MDA( step, 20000, 20010, "M149" )		// 툴 리턴 
		MOVE_DNE_MDA( step, 20010, 20020 )
		SEND_CMD_MDA( step, 20020, 20030, "M139" )		// 툴 번호 리셋 
		MOVE_DNE_MDA( step, 20030, 21000 )

	case 21000: 
		switch( nToolErrorHandlingCode_ )
		{
		case 0: // *Stop
			step = 22000;
			break;
		case 1: // *Restart from tool changed line
			step = 23000;
			break;
		case 2: // Restart from beginning 
			step = 24000;
			break;
		case 3: // *Start from next nc-file 
			step = 25000;
			break;
		default: // Stop 으로 처리 
			step = 22000;
			break;
		}
		break;

		//////////////////////////////////////////////////////////////////////////
		// Stop 
		// 현재 작업을 ERROR로 만들고, 블록의 상태도 ERROR로 만든다. 
		// 작업을 멈춘다. 
		// 블록을 AutoLoader에 갔다 놓지는 않는다 
	case 22000:
		// PState->SetNCFileState( NCFILE_STATE_ERROR, TRUE );
		if( PAutoLoader->IsUsingAutoLoader() && bIsNeedBlockLoading_ ) {
			PAutoLoader->SetBlockState( PAutoLoader->GetWorkIndex(), BLOCK_STATE_ERROR );
		}
		PPAStatus->SetNCFileState( NCFILE_STATE_ERROR, TRUE );
		// NC 파일 리스트를 업데이트 한다 
		pa::PPAStatus->GetThreadState()->bUpdateNcFileList_ = TRUE;
		step = 22010;
		break;
	case 22010:
		bIsPressStopButton_ = FALSE;	
		// 2016.09.26. 툴에러의 경우, TOSTOP으로 전환될 필요없을거 같음. 그래서 수정 
		// changeRunMode( pa::RUNMODE_TOSTOP, TRUE );		// 집진기, 스핀들... 등을 끄기 위해...
		changeRunMode( pa::RUNMODE_STOP, TRUE );
		step = 0;
		break;

		//////////////////////////////////////////////////////////////////////////
		// Restart from tool changed line 
		// 현재 작업중 dwLastUsedToolChangeLineNo_ 라인부터 다시 시작한다 
		/*
	case 23000:
		// 현재 작업라인과 가장 근접한 Tool 교체 라인을 찾아서 사용한다 
		// 에러 툴 처음부터 실행일 경우, 에러 툴 교체 라이 -1로 설정 해야 한다. 
		// 왜냐 하면 실행할때 GetNextLine() 함수에서 다음 라인을 읽어 오기 때문인다 
		{
			PAMotion->StopStreamMode();

			int start_line = nErrorLineNo_;

			int nccode_stepno = PPAStatus->GetThreadState()->SEARCH_LAST_USED_TOOL_LINENO( start_line );
// 			if( nccode_stepno > 0 ) {
// 				nccode_stepno -= 1;
// 			}
// 			PNCFile->SetWorkLine( nccode_stepno );
// 			PPAStatus->SetNCFileMachiningLine( nccode_stepno, TRUE );
			if( nccode_stepno <= 1 ) {
				nccode_stepno = 1;
			} else {
				nccode_stepno -= 1;
			}
			PPAStatus->GetThreadState()->nStartingNCCodeStepNo = nccode_stepno;
			PPAStatus->GetThreadState()->nCurrentNCCodeStepNo  = nccode_stepno;
			PPAStatus->GetThreadState()->nNumberOfPreparingStep= 0;
			nStartLineNo_ = nccode_stepno;

			PPAStatus->GetThreadState()->RESET_LAST_USED_TOOL_CHANGED_LINENO();

			if( nStartLineNo_ == 1 ) {
				// 시작라인이 1이면, PNCFile의 WorkLine를 초기화 한다 
				PNCFile->ResetWorkLine();
			} else {
				PNCFile->SetWorkLine( nStartLineNo_ );
			}
		}
		step = 23010;
		break;
	case 23010:
		PPAStatus->SetNCFileState( NCFILE_STATE_RUNNING, TRUE );
		// NC 파일 리스트를 업데이트 한다 
		PPAStatus->GetThreadState()->bUpdateNcFileList_ = TRUE;
		PAMotion->StartStreamMode();
		PAMotion->SendStreamCommand( "profile 11", FALSE );
		step = 900;
		break;
		*/
	case 23000:
		{
			PAMotion->StopStreamMode();
			int start_line_no = nErrorLineNo_;
			start_line_no = PPAStatus->GetThreadState()->SEARCH_LAST_USED_TOOL_LINENO( start_line_no );
			if( start_line_no <= 1 ) {
				start_line_no = 1;
			} else {
				start_line_no -= 0; //1;
			}
			changeRunMode( RUNMODE_STOP, TRUE );
			DoRun( start_line_no, TRUE ); //FALSE );
		}
		break;

		//////////////////////////////////////////////////////////////////////////
		// Restart from beginning 
		// 처음부터 다시 가공 
	case 24000:
		SET_ERROR_LINENO( 0 );
		PAMotion->StopStreamMode();
	//	PNCFile->SetWorkLine( 0 );
		PNCFile->ResetWorkLine();
		PPAStatus->SetNCFileMachiningLine( 0, TRUE );
		PPAStatus->GetThreadState()->RESET_LAST_USED_TOOL_CHANGED_LINENO();
		step = 24010;
		break;
	case 24010:
		PPAStatus->SetNCFileState( NCFILE_STATE_RUNNING, TRUE );
		// NC 파일 리스트를 업데이트 한다 
		PPAStatus->GetThreadState()->bUpdateNcFileList_ = TRUE;
		step = 24020;
		break;
	case 24020:
		PAMotion->StartStreamMode();
		step = 900;	// 900 라인에서 StartRotaryBuffer() 함수를 호출한다
		break;

		//////////////////////////////////////////////////////////////////////////
		// Start from next nc-file
		// 현재 작업을 ERROR로 만들고, 불록의 상태도 ERROR로 만든다 
		// 다음 NC 파일 부터 시작 한다 
	case 25000:
		if( PAutoLoader->IsUsingAutoLoader() && bIsNeedBlockLoading_ ) 
		{
			PAutoLoader->SetBlockState( PAutoLoader->GetWorkIndex(), BLOCK_STATE_ERROR );
		}
		{
			int nStartLineNo = PPAStatus->GetThreadState()->SEARCH_LAST_USED_TOOL_LINENO( PPAStatus->GetThreadState()->nCurrentNCCodeStepNo );
			PPAStatus->GetThreadState()->nStartingNCCodeStepNo	= nStartLineNo - 1;
			PPAStatus->GetThreadState()->nCurrentNCCodeStepNo	= nStartLineNo - 1;
			PPAStatus->GetThreadState()->nNumberOfPreparingStep = 0;
			nStartLineNo_ = nStartLineNo;
		}
		PPAStatus->SetNCFileState( NCFILE_STATE_ERROR, TRUE );
		// NC 파일 리스트를 업데이트 한다 
		PPAStatus->GetThreadState()->bUpdateNcFileList_ = TRUE;
		step = 25010;
		break;
		// 현재 작업을 종료 하고, 다음 작업부터 다시 시작하도록 한다 
		// 2016.09.27. Start...()하면 -750 에러 (Thread 재시작)
		//	StopStreamMode()로 수정 해서 테스트 한다 
	case 25010:
	//	PAMotion->StartStreamMode();
		PAMotion->StopStreamMode();
		step = 5000;
		break;
	}
}

//////////////////////////////////////////////////////////////////////////
// Block이 없을 경우, 
//	TRUE를 리턴 하고 
//	PBlockLoaderState->GetWorkIndex()가 -1로 설정된다 
BOOL pa::CPThread::doItemLoading( BOOL bResetStep )
{
	static int step = 0;
	static int toDoItemNumber;

	step = bResetStep ? 100 : step;

	switch( step ) 
	{
	case 100:
		PAMotion->PAUSE_MCODE_THREAD();
		toDoItemNumber = PAutoLoader->GetToDoItemNumber();
		GetItem( TRUE, toDoItemNumber );
		step = 101;
		break;
	case 101:
		if ( GetItem( FALSE, toDoItemNumber ) ) {
			PAMotion->RESUME_MCODE_THREAD();
			step = 99999;
		}
		break;

	case 99999:
		step = 0;
		break;
	}

	return (BOOL)( step == 0 );
}

BOOL pa::CPThread::doAutoloaderRescan( BOOL bResetStep )
{
	static int step = 0;
	static int scanIndex = 0;

	step = bResetStep ? 1 : step;

	switch( step )
	{
	case 1: step = 100; break;
	case 100:
		scanIndex = 0;
		PAutoLoader->RefreshBlockStateStruct();
		step = 110;
		break;

		// 1->20 번까지, 블럭 유무 확인 
	case 110:
		PAMotion->AL_MoveBlockSensingPosition_M753( FALSE, scanIndex );
		step = 120;
		break;
		MOVE_DNE_Mxxx( step, 120, 130, CPAAsyncComm::CMD_M753 )
	case 130:
		PAutoLoader->RecordSlotExistance( scanIndex );	// 블록 유/무를 기록한다 
		step = 140;
		break;
	case 140:
		scanIndex += 1;
		if( scanIndex < PAutoLoader->GetNumBlock() ) {
			step = 110;
		} else {
			step = 200;
		}
		break;

		// 20->1 번까지, 바코드 확인 
	case 200:
		step = (PAutoLoader->IsThereSlotData() == TRUE) ? 210 : 400;
		break;
	case 210:
		scanIndex -= 1;
		step = ( PAutoLoader->GetBlockState(scanIndex) == BLOCK_STATE_BEFORE ) ? 220 : 300; 
		break;
	case 220:
		PAMotion->AL_MoveDiskBarcodeReadingPosition_M754( FALSE, scanIndex );
		step = 230;
		break;
		MOVE_DNE_Mxxx( step, 230, 240, CPAAsyncComm::CMD_M754 )
	case 240:
		PAutoLoader->RecordSlotData( scanIndex );
		step = 300;
		break;
	case 300:
		step = ( scanIndex <= 0 ) ? 310 : 210;
		break;
	case 310:
		if (PAutoLoader->IsThereDuplicateItemNumber()) {
			throw CPException( ERR_PNC, PNC_ERR_AL_DUPLICATE_ITEM_DETECTED, _T("Duplicate barcode item detected. Please remove the duplicate item and rescan.") );
		}
		step = 400;
		break;

		//////////////////////////////////////////////////////////////////////////
	case 400:
		step = 0;
		break;
	}

	return (BOOL)( step == 0 );
}

BOOL pa::CPThread::doAutoloaderExistanceScan( BOOL bResetStep )
{
	static int step = 0;
	static int scanIndex = 0;

	step = bResetStep ? 1 : step;

	switch( step )
	{
	case 1: step = 100; break;
	case 100:
		scanIndex = 0;
		PAutoLoader->RefreshBlockStateStruct();
		step = 110;
		break;

		// 1->20 번까지, 블럭 유무 확인 
	case 110:
		PAMotion->AL_MoveBlockSensingPosition_M753( FALSE, scanIndex );
		step = 120;
		break;
		MOVE_DNE_Mxxx( step, 120, 130, CPAAsyncComm::CMD_M753 )
	case 130:
		PAutoLoader->RecordSlotExistance( scanIndex );	// 블록 유/무를 기록한다 
		step = 140;
		break;
	case 140:
		scanIndex += 1;
		if( scanIndex < PAutoLoader->GetNumBlock() ) {
			step = 110;
		} else {
			step = 99999;
		}
		break;

	case 99999:
		step = 0;
		break;
	}

	return (BOOL)( step == 0 );
}

BOOL pa::CPThread::doAutoloaderBarcodeScan( BOOL bResetStep )
{
	static int step = 0;
	static int scanIndex = 0;

	step = bResetStep ? 1 : step;

	switch( step )
	{
	case 1: step = 100; break;
	case 100:
		scanIndex = PAutoLoader->GetNumBlock();
		PAutoLoader->ResetBlockNumbers();
		step = 101;
		break;

	case 101:
		scanIndex -= 1;
		step = ( PAutoLoader->GetBlockState(scanIndex) == BLOCK_STATE_BEFORE ) ? 102 : 200; 
		break;

	case 102:
		PAMotion->AL_MoveDiskBarcodeReadingPosition_M754( FALSE, scanIndex );
		step = 103;
		break;
	MOVE_DNE_Mxxx( step, 103, 104, CPAAsyncComm::CMD_M754 )

	case 104:
		PAutoLoader->RecordSlotData( scanIndex );
		step = 200;
		break;

	case 200:
		step = ( scanIndex <= 0 ) ? 99999 : 101;
		break;

	case 99999:
		step = 0;
		break;
	}

	return (BOOL)( step == 0 );
}

// 작업이 끝난 블록을 갔다 놓는다 
BOOL pa::CPThread::doItemUnloading( BOOL bResetStep )
{
	static int step = 0;
	static int itemNumber = 0;

	step = bResetStep ? 100 : step;

	switch( step )
	{
	case 100:
		if ( !PPAStatus->GetThreadState()->bIsDemoMode_ ) {
			PAMotion->workSpaceClean_787( 1 );
			step = 101;
		} else {
			step = 102;
		}
		break;
	MOVE_DNE_Mxxx( step, 101, 102, CPAAsyncComm::CMD_M787 )

	case 102:
		// PAMotion->PAUSE_MCODE_THREAD();
		itemNumber = PAutoLoader->GetWorkSpaceItemNumber();
		ReturnItem( TRUE );
		step = 103;
		break;

	case 103:
		if ( ReturnItem( FALSE ) ) {
			step = 104;
		}
		break;

	case 104:
		// PAMotion->RESUME_MCODE_THREAD();
		// TODO: bottom handle might be helpful but currently not necessary.
		// PAutoLoader->WorkDoneHandler( PAutoLoader->GetSlotIndexFromItemNumber( itemNumber ) );
		step = 99999;
		break;

	case 99999:
		step = 0;
		break;
	}

	return (BOOL)( step == 0 );
}

//////////////////////////////////////////////////////////////////////////

void pa::CPThread::writeLog_OpPanel( LPCTSTR logMsg )
{
	P_LOG->WriteLog( CLog::TYPE_OPER, 8, logMsg );
}

void pa::CPThread::writeLog_Door( LPCTSTR logMsg )
{
	P_LOG->WriteLog( CLog::TYPE_OPER, 9, logMsg );
}

void pa::CPThread::writeLog_EXT( LPCTSTR logMsg )
{
	P_LOG->WriteLog_EXT( logMsg );
}

void pa::CPThread::writeLog_Error( LPCTSTR type, LPCTSTR message, LPCTSTR solution )
{
	SYSTEMTIME stm;
	CString header;

	GetLocalTime( &stm );
	header.Format(
		_T("[%04d-%02d-%02d %02d:%02d:%02d] Error Raised!"),
		stm.wYear, stm.wMonth, stm.wDay, 
		stm.wHour, stm.wMinute, stm.wSecond );

	P_LOG->WriteLog_PLAIN( header, _T("err") );
	P_LOG->WriteLog_EXT( type, _T("err") );
	P_LOG->WriteLog_EXT( message, _T("err") );
	P_LOG->WriteLog_EXT( solution, _T("err") );
	P_LOG->WriteLog_PLAIN( _T(""), _T("err") );
}

void pa::CPThread::writeLog_ChangeRunMode( LPCTSTR logMsg )
{
	P_LOG->WriteLog( CLog::TYPE_THREAD, 1, logMsg );
}

void pa::CPThread::writeLog_AutoCal( LPCTSTR logMsg, BOOL bExt )
{
	if( !bExt ) {
		P_LOG->WriteLog( CLog::TYPE_OPER, 99, logMsg );
	}
	else {
		P_LOG->WriteLog_EXT( logMsg );
	}	
}

void pa::CPThread::writeLog_UploadData( LPCTSTR logMsg )
{
	P_LOG->WriteLog_EXT( logMsg );
}

//////////////////////////////////////////////////////////////////////////

void pa::CPThread::change_external_button_led( pa::EN_RUNMODE runMode )
{
// 	int	nCurrSpindleAirPurge = 0;

#ifdef _PA_G2400_
	switch( runMode )
	{
	case pa::RUNMODE_INIT:
		PAMotion->IOT( pa::OUT113_RUN_LAMP, 1 );
		PAMotion->IOT( pa::OUT114_STOP_LAMP, 1 );
		PAMotion->IOT( pa::OUT115_ALARM_CLEAR_LAMP, 1 );
		nCurrSpindleAirPurge_ = 1;
		break;

	case pa::RUNMODE_TORUN:
	case pa::RUNMODE_RUN:
	case pa::RUNMODE_PAUSE:
	case pa::RUNMODE_TOSTOP:
		PAMotion->IOT( pa::OUT113_RUN_LAMP, 1 );
		PAMotion->IOT( pa::OUT114_STOP_LAMP, 0 );
		PAMotion->IOT( pa::OUT115_ALARM_CLEAR_LAMP, 0 );
		nCurrSpindleAirPurge_ = 1;
		break;

	case pa::RUNMODE_STOP:
		PAMotion->IOT( pa::OUT113_RUN_LAMP, 0 );
		PAMotion->IOT( pa::OUT114_STOP_LAMP, 1 );
		PAMotion->IOT( pa::OUT115_ALARM_CLEAR_LAMP, 0 );
		nCurrSpindleAirPurge_ = 0;
		break;

	case pa::RUNMODE_ERROR:
		PAMotion->IOT( pa::OUT113_RUN_LAMP, 0 );
		PAMotion->IOT( pa::OUT114_STOP_LAMP, 0 );
		PAMotion->IOT( pa::OUT115_ALARM_CLEAR_LAMP, 1 );
		nCurrSpindleAirPurge_ = 0;
		break;
	}
#endif 
#ifdef _PA_G1600_
	switch( runMode )
	{
	case pa::RUNMODE_INIT:
		PAMotion->IOT( pa::OUT20044_LampGreen, 1 );
		PAMotion->IOT( pa::OUT20045_LampBlue, 1 );
		PAMotion->IOT( pa::OUT20046_LampRed, 1 );
// 		nCurrSpindleAirPurge_ = 1;
// 		PREV_SPINDLE_AIR_PURGE_ = -1;
		break;

	case pa::RUNMODE_TORUN:
	case pa::RUNMODE_RUN:
	case pa::RUNMODE_PAUSE:
	case pa::RUNMODE_TOSTOP:
		PAMotion->IOT( pa::OUT20044_LampGreen, 1 );
		PAMotion->IOT( pa::OUT20045_LampBlue, 0 );
		PAMotion->IOT( pa::OUT20046_LampRed, 0 );
// 		nCurrSpindleAirPurge_ = 1;
// 		PREV_SPINDLE_AIR_PURGE_ = -1;
		break;

	case pa::RUNMODE_STOP:
		PAMotion->IOT( pa::OUT20044_LampGreen, 0 );
		PAMotion->IOT( pa::OUT20045_LampBlue, 1 );
		PAMotion->IOT( pa::OUT20046_LampRed, 0 );
// 		nCurrSpindleAirPurge_ = 0;
// 		dwSpindleAirPurgeOffTime_ = GetTickCount() + ( 3 * 1000 );	// 시간이 넘어가면 바로 꺼질 수 있다 24일 마다 한번씩...)
// 		PREV_SPINDLE_AIR_PURGE_ = -1;
		break;

	case pa::RUNMODE_ERROR:
		PAMotion->IOT( pa::OUT20044_LampGreen, 0 );
		PAMotion->IOT( pa::OUT20045_LampBlue, 0 );
		PAMotion->IOT( pa::OUT20046_LampRed, 1 );
// 		nCurrSpindleAirPurge_ = 0;									// ERROR 모드에서도 Purge Air를 끈다 
// 		dwSpindleAirPurgeOffTime_ = GetTickCount() + ( 3 * 1000 );	// 
// 		PREV_SPINDLE_AIR_PURGE_ = -1;
		break;
	}

	//////////////////////////////////////////////////////////////////////////
// 	if( pa::PConfig->pConfig_->bUsingSpindleAirPurge == FALSE )
// 	{
// 		// Spindle Air Purge를 자동으로 끄는 모드가 아니라면, 
// 		// 계속 켜놓는다 
// 		nCurrSpindleAirPurge_ = 1;
// 		dwSpindleAirPurgeOffTime_ = 0;
// 		PREV_SPINDLE_AIR_PURGE_ = -1;
// 	}
	//////////////////////////////////////////////////////////////////////////

#endif

// 	//////////////////////////////////////////////////////////////////////////
// 	// 모드에 따라 spindle air purge 조정 
// 	nCurrSpindleAirPurge = pa::PConfig->pConfig_->bUsingSpindleAirPurge ? nCurrSpindleAirPurge : 1;
// 
// 	if( PREV_SPINDLE_AIR_PURGE_ != nCurrSpindleAirPurge )
// 	{
// 		PREV_SPINDLE_AIR_PURGE_ = nCurrSpindleAirPurge;
// 		
// 		if( PREV_SPINDLE_AIR_PURGE_ == 0 )
// 		{
// 			TRACE( _T("Spindle Air Purge -> OFF\n") );
// #ifdef _PA_G2400_
// 			PAMotion->IOT( pa::OUT110_SPINDLE_AIR_BLOW, 0 );
// #endif 
// #ifdef _PA_G1600_
// // 			PAMotion->IOT( pa::OUT20035_PurgeAirOpen, 0 );
// // 			PAMotion->IOT( pa::OUT20036_PurgeAirClose, 1 );
// 			// 2016.08.01. Air Purge를 바로 끄지 않고, 30초 후에 끄도록 한다 
// 
// #endif
// 		}
// 		else 
// 		{
// 			TRACE( _T("Spindle Air Purge -> ON\n") );
// #ifdef _PA_G2400_
// 			PAMotion->IOT( pa::OUT110_SPINDLE_AIR_BLOW, 1 );
// #endif 
// #ifdef _PA_G1600_
// 			PAMotion->IOT( pa::OUT20035_PurgeAirOpen, 1 );
// 			PAMotion->IOT( pa::OUT20036_PurgeAirClose, 0 );
// #endif 
// 		}
// 	}
// 	/////////////////////////////////////////////////////////////////////////
}

// void pa::CPThread::checkSpindleAirPurge()
// {
// 	//////////////////////////////////////////////////////////////////////////
// 	// STOP 모드에서만 동작 
// 	// ERROR 모드에서도 동작 (2016.08.01)
// 	if( PPAStatus->GetRunMode() == pa::RUNMODE_STOP || PPAStatus->GetRunMode() == pa::RUNMODE_ERROR )
// 	{
// 		int nCurrSpindleAirPurge = 0;
// 
// 		nCurrSpindleAirPurge = pa::PConfig->pConfig_->bUsingSpindleAirPurge ? nCurrSpindleAirPurge : 1;
// 
// 		if( PREV_SPINDLE_AIR_PURGE_ != nCurrSpindleAirPurge )
// 		{
// 			PREV_SPINDLE_AIR_PURGE_ = nCurrSpindleAirPurge;
// 
// 			if( PREV_SPINDLE_AIR_PURGE_ == 0 )
// 			{
// 				TRACE( _T("Spindle Air Purge -> OFF\n") );
// #ifdef _PA_G2400_
// 				PAMotion->IOT( pa::OUT110_SPINDLE_AIR_BLOW, 0 );
// #endif 
// #ifdef _PA_G1600_
// 				PAMotion->IOT( pa::OUT20035_PurgeAirOpen,  0 );
// 				PAMotion->IOT( pa::OUT20036_PurgeAirClose, 1 );
// #endif 
// 			}
// 			else 
// 			{
// 				TRACE( _T("Spindle Air Purge -> ON\n") );
// #ifdef _PA_G2400_
// 				PAMotion->IOT( pa::OUT110_SPINDLE_AIR_BLOW, 1 );
// #endif 
// #ifdef _PA_G1600_
// 				PAMotion->IOT( pa::OUT20035_PurgeAirOpen,  1 );
// 				PAMotion->IOT( pa::OUT20036_PurgeAirClose, 0 );
// #endif 
// 			}
// 		}
// 	}
// 	/////////////////////////////////////////////////////////////////////////
// }

// Stop/Error 모드에서 일정시간이 지나면, Air Purge가 꺼지도록 수정 
void pa::CPThread::checkSpindleAirPurge()
{
	static pa::EN_RUNMODE hPREV_RUNMODE = pa::RUNMODE_NUM;
	static int nPREV_IS_SHOW_USER_CONFIRM_DLG = -1;
	static int nPREV_SPINDLE_RUN = -1;		// spindle stop:0 run:1
	static int nPREV_M28 = -1;				// water pump/vacuum 상태 off:0 on:1
	static int nPREV_AUTO_AIR_PURGE = 0;	// 0으로 초기화 
	int d18 = PConfig->pConfig_->nAirPurge_AutoOff_Time_Minute;	// SW Config에서 설정
// 	int d18 = 3;	// 3분 => 테스트용으로 시간을 3분으로 줄였음  

	//////////////////////////////////////////////////////////////////////////
	// 
	if( pa::PConfig->pConfig_->bUsingSpindleAirPurge == FALSE )
	{
		// Spindle Air Purge를 자동으로 끄는 모드가 아니라면, 
		// 계속 켜놓는다 
		// air purge on
		if( nPREV_AUTO_AIR_PURGE != 1 )
		{
			nPREV_AUTO_AIR_PURGE = 1;
			PREV_SPINDLE_AIR_PURGE_ = nCurrSpindleAirPurge_;
			tmSpindleAirPurgeOffTime_ = 0;
// 			PAMotion->IOT( pa::OUT20035_PurgeAirOpen,  1 );
// 			PAMotion->IOT( pa::OUT20036_PurgeAirClose, 0 );
// 			TRACE( _T("===>>> AIR PURGE ON \n") );
// 			Sleep( 250 );
// 			PAMotion->IOT( pa::OUT20035_PurgeAirOpen,  0 );

			TRACE( _T("===>>> AIR PURGE ON \n") );
			PAMotion->SendMotionCommand(pa::CPAAsyncComm::CMD_M131, TRUE);
		}
		hPREV_RUNMODE = pa::RUNMODE_NUM;
		return ;
	}
	else 
	{
		nPREV_AUTO_AIR_PURGE = 0;

		if( hPREV_RUNMODE != pa::PPAStatus->GetRunMode() )
		{
			hPREV_RUNMODE = pa::PPAStatus->GetRunMode();

			switch( pa::PPAStatus->GetRunMode() )
			{
			case pa::RUNMODE_INIT:
				nCurrSpindleAirPurge_ = 1;
				tmSpindleAirPurgeOffTime_ = 0;
				PREV_SPINDLE_AIR_PURGE_ = -1;
				break;
			case pa::RUNMODE_TORUN:
			case pa::RUNMODE_RUN:
			case pa::RUNMODE_PAUSE:
			case pa::RUNMODE_TOSTOP:
				nCurrSpindleAirPurge_ = 1;
				tmSpindleAirPurgeOffTime_ = 0;
				PREV_SPINDLE_AIR_PURGE_ = -1;
				break;
			case pa::RUNMODE_STOP:
				nCurrSpindleAirPurge_ = 0;
				tmSpindleAirPurgeOffTime_ = CTime::GetCurrentTime() + CTimeSpan(0, 0, d18, 0);	// 30분 
				PREV_SPINDLE_AIR_PURGE_ = -1;
				break;
			case pa::RUNMODE_ERROR:
				nCurrSpindleAirPurge_ = 0;									// ERROR 모드에서도 Purge Air를 끈다 
				tmSpindleAirPurgeOffTime_ = CTime::GetCurrentTime() + CTimeSpan(0, 0, d18, 0);	// 30분
				PREV_SPINDLE_AIR_PURGE_ = -1;
				break;
			}
		}

		// 2016.10.07. UserConfirm 다이얼로그가 떴을 경우도 Purge air를 멈추도록 수정 
		if( nPREV_IS_SHOW_USER_CONFIRM_DLG != CUserConfirmDlg::IS_SHOW_DLG() )
		{
			nPREV_IS_SHOW_USER_CONFIRM_DLG = CUserConfirmDlg::IS_SHOW_DLG();
			if( nPREV_IS_SHOW_USER_CONFIRM_DLG != 0 )
			{
				nCurrSpindleAirPurge_ = 0;
				tmSpindleAirPurgeOffTime_ = CTime::GetCurrentTime() + CTimeSpan(0, 0, d18, 0);	// 30분 
				PREV_SPINDLE_AIR_PURGE_ = -1;
				TRACE( _T("AIR PURGE OFF becase SHOW USER_CONFIRM_DLG\n") );
			}
			else 
			{
			}
		}

		//////////////////////////////////////////////////////////////////////////
		// 2016.12.24. spindle run/stop 상태와 m28/m29 상태 반영 
		// 테스트 해보고 별 문제 없으면 픽스 
		{
			pa::EN_RUNMODE run_mode = pa::PPAStatus->GetRunMode();
			if(  run_mode == pa::RUNMODE_STOP || run_mode == pa::RUNMODE_ERROR )
			{
				int curr_spindle_run = pa::PPAStatus->GetPAStatus()->nSpindleRun;
				int curr_m28 = ( pa::PPAStatus->GetPAStatus()->bOutput[pa::OUT20047_VacuumPumpOnSignal] || 
								 pa::PPAStatus->GetPAStatus()->bOutput[pa::OUT20048_WaterPumpOnSignal] ) ? 1 : 0;
				
				if( (nPREV_SPINDLE_RUN != curr_spindle_run) ||
					(nPREV_M28 != curr_m28) )
				{
					nPREV_SPINDLE_RUN = curr_spindle_run;
					nPREV_M28 = curr_m28;

					if( curr_spindle_run == 1 || curr_m28 == 1 )
					{
						// spindle run 
						nCurrSpindleAirPurge_ = 1;
						tmSpindleAirPurgeOffTime_ = 0;
						PREV_SPINDLE_AIR_PURGE_ = -1;
					}
					else 
					{
						// spindle stop 
						nCurrSpindleAirPurge_ = 0;									// ERROR 모드에서도 Purge Air를 끈다 
						tmSpindleAirPurgeOffTime_ = CTime::GetCurrentTime() + CTimeSpan(0, 0, d18, 0);	//30분 
						PREV_SPINDLE_AIR_PURGE_ = -1;
					}
				}
			}
		}
		//////////////////////////////////////////////////////////////////////////
	}

	//////////////////////////////////////////////////////////////////////////
	//
	if( PREV_SPINDLE_AIR_PURGE_ != nCurrSpindleAirPurge_ )
	{
		if( nCurrSpindleAirPurge_ == 1 )
		{
			// air purge on
			PREV_SPINDLE_AIR_PURGE_ = nCurrSpindleAirPurge_;
			tmSpindleAirPurgeOffTime_ = 0;
// 			PAMotion->IOT( pa::OUT20035_PurgeAirOpen,  1 );
// 			PAMotion->IOT( pa::OUT20036_PurgeAirClose, 0 );
// 			TRACE( _T("===>>> AIR PURGE ON \n") );
// 			Sleep( 250 );
// 			PAMotion->IOT( pa::OUT20035_PurgeAirOpen,  0 );

 			TRACE( _T("===>>> AIR PURGE ON \n") );
			PAMotion->SendMotionCommand(pa::CPAAsyncComm::CMD_M131, TRUE);
		}
		else if( nCurrSpindleAirPurge_ == 0 && tmSpindleAirPurgeOffTime_ != 0 )
		{
			// air purge off 
			CTime curr_time = CTime::GetCurrentTime();
			if( curr_time > tmSpindleAirPurgeOffTime_ )
			{
				PREV_SPINDLE_AIR_PURGE_	= nCurrSpindleAirPurge_;
				tmSpindleAirPurgeOffTime_ = 0;
// 				PAMotion->IOT( pa::OUT20035_PurgeAirOpen,  0 );
// 				PAMotion->IOT( pa::OUT20036_PurgeAirClose, 1 );
// 				TRACE( _T("===>>> AIR PURGE OFF \n") );
// 				Sleep( 250 );
// 				PAMotion->IOT( pa::OUT20036_PurgeAirClose, 0 );

 				TRACE( _T("===>>> AIR PURGE OFF \n") );
				PAMotion->SendMotionCommand(pa::CPAAsyncComm::CMD_M132, TRUE);
			}
		}
	}
}

//////////////////////////////////////////////////////////////////////////
// step : 50000 ~ 52000 까지 사용 
//////////////////////////////////////////////////////////////////////////

#include "AutoCalDlg.h"

void pa::CPThread::doAutoCal_CoordinateOffset()
{
	static int TOOL_NO = 0;
	int&	step = nStep_[RUNMODE_RUN];

	switch( step )
	{
	case 50000:
		TOOL_NO = 0;
		pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable = 0;
		step = 50010; 
		break;

		//////////////////////////////////////////////////////////////////////////
		// 통전용 툴을 잡는다
	case 50010:
		TOOL_NO = (int)( pa::PPAStatus->GetAutoCalCoordinateOffsetParam()->fParam[SAutoCalCoordinateOffsetParam::PARAM_TOOL_NO] );
		step = ( TOOL_NO == pa::PPAStatus->GetPAStatus()->nCurrentToolNo ) ? 50040 : 50020;
		break;

	case 50020:
		doAutoCal_Prepare( TRUE, TOOL_NO );
		step = 50030;
		break;
	case 50030:
		if( doAutoCal_Prepare( FALSE, TOOL_NO ) == TRUE ) {
			step = 50050;
		}
		break;

		//////////////////////////////////////////////////////////////////////////
		// 2017.08.22. 툴 길이 보정이 안되어 있을 경우, M207 매크로를 사용해서 길이 보정을 한다 
	case 50040:
		if( pa::PPAStatus->GetPAStatus()->nToolLengthUpdateFlag == 0 ) {
			step = 50042;
		} else {
			step = 50050;
		}
		break;
		SEND_CMD_MDA( step, 50042, 50044, "M207" ) 
		MOVE_DNE_MDA( step, 50044, 50050 )

		//////////////////////////////////////////////////////////////////////////
		// XYZAB 초기 위치로 이동 한다 
	case 50050:
		doAutlCal_MoveReadyPos( TRUE );
		step = 50060;
		break;
	case 50060:
		if( doAutlCal_MoveReadyPos( FALSE ) == TRUE ) {
			step = 50070;
		}
		break;

		//////////////////////////////////////////////////////////////////////////
		// 케이블 연결 메시지 박스를 띄운다. 모달로 띄워서 어떨지...확인 ! 
		//////////////////////////////////////////////////////////////////////////
	case 50070:
		step = 50071;
		break;
// 		{
// 			CAutoCalDlg::SHOW_DLG();
// 			int sel = CAutoCalDlg::WAIT_FOR_SELECT();
// 			CAutoCalDlg::HIDE_DLG();
// 			if( sel == IDOK ) {
// 				pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable = 1;
// 			}
// 			else {
// 				pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable = 2;
// 			}
// 		}
// 		step = 50080;
// 		break;

	case 50071:
		CAutoCalDlg::SHOW_DLG();
		step = 50072;
		break;
	case 50072:
		{
			int sel = CAutoCalDlg::WAIT_FOR_SELECT2();
			if (sel == -1) break;
			else {
				if (sel == IDOK) {
					pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable = 1;
				}
				else {
					pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable = 2;
				}
				CAutoCalDlg::HIDE_DLG();
				step = 50073;
			}
		}
		break;
	case 50073:
		step = 50080;
		break;

		//////////////////////////////////////////////////////////////////////////
		// 통전 케이블 연결을 기다 린다 
	case 50080:
		if( pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable != 0 ) {
			if( pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable == 1 ) {
				step = 50100;	// 작업 진행  
			} else {
				step = 0;		// 작업 취소 
				changeRunMode( RUNMODE_STOP, TRUE );
			}
		}
		break;

		//////////////////////////////////////////////////////////////////////////
		// 측정 시작
		// 1. Dummy
	case 50100:
		if( pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[0] != 0 ) {
			doAutoCal_Dummy( TRUE );
			step = 50110;
		} else {
			step = 50200;
		}
		break;
	case 50110:
		if( doAutoCal_Dummy( FALSE ) == TRUE ) {
			step = 50200;
			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[0] = 0;		// 작업이 끝났으면, 0으로 리셋
		}
		break;

		// 2. A축 수평 
	case 50200:
		if( pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[1] != 0 ) {
			doAutoCal_AXBY( TRUE, pa::AXIS_A );
			step = 50210;
		} else {
			step = 50300;
		}
		break;
	case 50210:
		if( doAutoCal_AXBY( FALSE, pa::AXIS_A ) == TRUE ) {
			step = 50300;
			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[1] = 0;		// 작업이 끝났으면, 0으로 리셋			
		}
		break;

// 		// 3. X축 센터 
// 	case 50300:
// 		if( pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[2] != 0 ) {
// 			doAutoCal_AXBY( TRUE, pa::AXIS_X );
// 			step = 50310;
// 		} else {
// 			step = 50400;
// 		}
// 		break;
// 	case 50310:
// 		if( doAutoCal_AXBY( FALSE, pa::AXIS_X ) == TRUE ) {
// 			step = 50400;
// 			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[2] = 0;		// 작업이 끝났으면, 0으로 리셋
// 		}
// 		break;

		// 4. B축 수평 
	case 50300:
		if( pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[3] != 0 ) {
			doAutoCal_AXBY( TRUE, pa::AXIS_B );
			step = 50310;
		} else {
			step = 50400;
		}
		break;
	case 50310:
		if( doAutoCal_AXBY( FALSE, pa::AXIS_B ) == TRUE ) {
			step = 50400;
			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[3] = 0;		// 작업이 끝났으면, 0으로 리셋
		}
		break;

		// 3. X축 센터 
	case 50400:
		if( pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[2] != 0 ) {
			doAutoCal_AXBY( TRUE, pa::AXIS_X );
			step = 50410;
		} else {
			step = 50500;
		}
		break;
	case 50410:
		if( doAutoCal_AXBY( FALSE, pa::AXIS_X ) == TRUE ) {
			step = 50500;
			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[2] = 0;		// 작업이 끝났으면, 0으로 리셋
		}
		break;

		// 5. Y축 센터 
	case 50500:
		if( pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[4] != 0 ) {
			doAutoCal_AXBY( TRUE, pa::AXIS_Y );
			step = 50510;
		} else {
			step = 50600;
		}
		break;
	case 50510:
		if( doAutoCal_AXBY( FALSE, pa::AXIS_Y ) == TRUE ) {
			step = 50600;
			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[4] = 0;		// 작업이 끝났으면, 0으로 리셋
		}
		break;

		// 6. Z축 Origin Offset 
	case 50600:
		if( pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[5] != 0 ) {
			doAutoCal_ZOrgOffset( TRUE );
			step = 50610;
		} else {
			step = 50700;
		}
		break;
	case 50610:
		if( doAutoCal_ZOrgOffset( FALSE ) == TRUE ) {
			step = 50700;
			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[5] = 0;		// 작업이 끝났으면, 0으로 리셋
		}
		break;

		// 7. A,B축간 거리 측정 
	case 50700:
		if( pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[6] != 0 ) {
			doAutoCal_AB_Distance( TRUE );
			step = 50710;
		} else {
			step = 50800;
		}
		step = 50800;	// 사용 안함 
		break;
	case 50710:
		if( doAutoCal_AB_Distance( FALSE ) == TRUE ) {
			step = 50800;
			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[6] = 0;		// 작업이 끝났으면, 0으로 리셋
		}
		break;

		// 종료 
	case 50800:
		changeRunMode( RUNMODE_STOP, TRUE );
		step = 0;
		break;
	}
}

// 툴을 잡고 대기 
BOOL pa::CPThread::doAutoCal_Prepare( BOOL bResetStep, int tool_no )
{
	static int	step;

	step = bResetStep ? 1 : step;

	switch( step )
	{
	case 0: break;
	case 1:
		sprintf_s( szCommandBuffer_, 256, "M%d", 140 + tool_no - 1 );
		step = 10;
		break;

		SEND_CMD_MDA( step, 10, 20, szCommandBuffer_ );
		MOVE_DNE_MDA( step, 20, 30 )

	case 30:
		step = 0;
		break;
	}

	return (BOOL)( step == 0 );
}

// 
BOOL pa::CPThread::doAutoCal_Dummy( BOOL bResetStep )
{
	static int step = 0;
	pa::SAutoCalCoordinateOffsetParam* pSCCOP = pa::PPAStatus->GetAutoCalCoordinateOffsetParam();
	double	fVal[100];
	CString strLog;

	step = bResetStep ? 1 : step;

	switch( step )
	{
	case 0: break;
	case 1:
		writeLog_AutoCal( _T("start measure. dummy"), FALSE );
		step = 10;
		break;

		// Z-UP, A0, B0
		SEND_CMD_MDA( step, 10, 20, "G00 G90 G53 Z0 A0 B0" )
		MOVE_DNE_MDA( step, 20, 100 )

	case 100:
		// X, Y축을 측정 위치로 이동 
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 X%.3f Y%.3f", 
			pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_DUMMY_POS_X],
			pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_DUMMY_POS_Y] );
		step = 110;
		break;
		SEND_CMD_MDA( step, 110, 120, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 120, 130 )

		// A, B축을 측정 위치로 이동 
		SEND_CMD_MDA( step, 130, 140, "G00 G90 G54 A0 B0" )
		MOVE_DNE_MDA( step, 140, 150 )

	case 150:
		// Z축을 측정 위치로 이동 
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 Z%.3f", pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_Z_AB0] );
		step = 160;
		break;
		SEND_CMD_MDA( step, 160, 170, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 170, 180 )

	case 180:
		// 측정 
		PAMotion->DO_MEASURE( FALSE, 
			pa::AXIS_Z,
			-0.01, 0.001, 
 			(int)(pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MOVESPEED_FOR_MEAS_POS]), 
			(int)(pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_COUNT]), 
			(pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_ZAXIS_1ST_MAX_DISTANCE])*-1.0,
			(pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_ZAXIS_2ST_MEASURE_OFFSET]) );
		Sleep( 300 );
		step = 190;
		break;
	case 190:
		if( PAMotion->MotionDone( CPAAsyncComm::CMD_RND_DO_MEASURE, TRUE ) == TRUE ) {
			step = 200;
		}
		break;
			
	case 200:
		// 측정 결과 
		PAMotion->GET_MEASURE_RESULT();
		fVal[0] = TO_G54( pa::AXIS_Z, CPAAsyncComm::F_TEMP_MEASURE_RESULT );
		strLog.Format( _T("result : %.5f"), fVal[0] );
		writeLog_AutoCal( strLog, TRUE );
		step = 210;

		// Z축 Up
		SEND_CMD_MDA( step, 210, 220, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 220, 230 )
		
	case 230:
		writeLog_AutoCal( _T("stop measure. dummy"), FALSE );
		step = 0;
		break;
	}

	return (BOOL)( step == 0 );
}

// A,X,B,Y 축 측정 
BOOL pa::CPThread::doAutoCal_AXBY( BOOL bResetStep, pa::EN_AXIS hAxis )
{
	static int step = 0;
	static int measure_count = 0;
	static double fResult[2];
	static double AXIS_OFFSET;
	pa::SAutoCalCoordinateOffsetParam* pSCCOP = pa::PPAStatus->GetAutoCalCoordinateOffsetParam();
	CString strLog;

	step = ( bResetStep ) ? 1 : step;

	switch( step )
	{
	case 0: break;
	case 1:
		switch( hAxis )
		{
		case pa::AXIS_X: strLog.Format( _T("start measure. x-axis") ); break;
		case pa::AXIS_Y: strLog.Format( _T("start measure. y-axis") ); break;
		case pa::AXIS_A: strLog.Format( _T("start measure. a-axis") ); break;
		case pa::AXIS_B: strLog.Format( _T("start measure. b-axis") ); break;
		default: strLog.Format( _T("start XXXX measure") ); break;
		}
		writeLog_AutoCal( strLog, FALSE );
		measure_count = 1;
		step = 10;
		break;

	case 10:
		fResult[0] = fResult[1] = AXIS_OFFSET = 0.0;
		for( int i = 0; i<pa::COORD_NUM; i++ ) 
		{
			pa::PAMotion->RCFG( (pa::EN_COORDINATE)i );
			Sleep(10);
		}
		step = 20;
		break;

		// Z-UP A0, B0
		SEND_CMD_MDA( step, 20, 30, "G00 G90 G53 Z0 A0 B0" )
		MOVE_DNE_MDA( step, 30, 100 )

		//////////////////////////////////////////////////////////////////////////
		// 첫번째 측정 위치에서 측정 
		// 측정 위치 : fAMeasureZPos
		// 첫번째 측정 위치로 X, Y축 이동 -> A, B축 이동 -> Z축 이동 -> 측정 
	case 100:
		// X, Y축 이동 
// 		switch( hAxis )
// 		{
// 		case pa::AXIS_A:
// 		case pa::AXIS_X:
// 			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 X%.3f Y0.0", pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_X]*-1.0 );
// 			break;
// 		case pa::AXIS_B:
// 		case pa::AXIS_Y:
// 			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 X0.0 Y%.3f", pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_Y]*-1.0 );
// 			break;
// 		}
		switch( hAxis )
		{
		case pa::AXIS_A:
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 X%.3f Y0.0", pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_XPOS_FOR_AAXIS_MEAS]*-1.0 );
			break;
		case pa::AXIS_X:
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 X%.3f Y0.0", pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_XPOS_FOR_XAXIS_MEAS]*-1.0 );
			break;
		case pa::AXIS_B:
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 X0.0 Y%.3f", pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_YPOS_FOR_BAXIS_MEAS]*-1.0 );
			break;
		case pa::AXIS_Y:
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 X0.0 Y%.3f", pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_YPOS_FOR_YAXIS_MEAS]*-1.0 );
			break;
		}
		step = 110;
		break;

		SEND_CMD_MDA( step, 110, 120, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 120, 130 )

	case 130:
		// A, B축 이동 
		switch( hAxis )
		{
		case pa::AXIS_X:
		//	sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 A%.3f B0", pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_A] );
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 A%.3f B0", pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_APOS_FOR_XAXIS_MEAS] );
			step = 140;
			break;
		case pa::AXIS_Y:
		//	sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 A0 B%.3f", pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_B]*-1.0 );
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 A0 B%.3f", pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_BPOS_FOR_YAXIS_MEAS]*-1.0 );
			step = 140;
			break;
		case pa::AXIS_A:
		case pa::AXIS_B:
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 A0 B0" );
			step = 140;
			break;
		default:
			step = 160;
			break;
		}
		break;

		SEND_CMD_MDA( step, 140, 150, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 150, 160 )

	case 160:
		// Z축 이동 
		switch( hAxis )
		{
		case pa::AXIS_A:
		case pa::AXIS_B:
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 Z%.3f", pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_Z_AB0] );
			break;
		case pa::AXIS_X:
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 Z%.3f", pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_Z_An] );
			break;
		case pa::AXIS_Y:
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 Z%.3f", pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_Z_Bn] );
			break;
		}
		step = 170;
		break;

		SEND_CMD_MDA( step, 170, 180, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 180, 190 )

	case 190:
		// 측정 
		PAMotion->DO_MEASURE( FALSE, 
			pa::AXIS_Z, 
			-0.01, 0.001, 
			(int)(pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MOVESPEED_FOR_MEAS_POS]), 
			(int)(pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_COUNT]), 
			(pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_ZAXIS_1ST_MAX_DISTANCE])*-1.0,
			(pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_ZAXIS_2ST_MEASURE_OFFSET]) );
		Sleep( 300 );
		step = 200;
		break;
	case 200:
		if( PAMotion->MotionDone( CPAAsyncComm::CMD_RND_DO_MEASURE, TRUE ) == TRUE ) {
			step = 210;
		}
		break;

	case 210:
		// 측정 결과 저장 
		PAMotion->GET_MEASURE_RESULT();
		fResult[0] = TO_G54( pa::AXIS_Z, CPAAsyncComm::F_TEMP_MEASURE_RESULT );
		strLog.Format( _T("result : %.5f"), fResult[0] );
		writeLog_AutoCal( strLog, TRUE );
		if( fabs( fResult[0] ) < 0.001 ) {
			step = 160;	// 다시 측정 (측정 오류)
		} else {
			step = 212;
		}
		break;

		// Z-UP
		SEND_CMD_MDA( step, 212, 220, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 220, 230 )

		// A0 B0
		SEND_CMD_MDA( step, 230, 240, "G00 G90 G54 A0 B0" )
		MOVE_DNE_MDA( step, 240, 250 )

		//////////////////////////////////////////////////////////////////////////
		// 두번째 위치에서 측정 
	case 250:
		// X, Y축 이동 
// 		switch( hAxis )
// 		{
// 		case pa::AXIS_A:
// 		case pa::AXIS_X:
// 			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 X%.3f Y0.0", pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_X] );
// 			break;
// 		case pa::AXIS_B:
// 		case pa::AXIS_Y:
// 			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 X0.0 Y%.3f", pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_Y] );
// 			break;
// 		}
		switch( hAxis )
		{
		case pa::AXIS_A:
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 X%.3f Y0.0", pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_XPOS_FOR_AAXIS_MEAS] );
			break;
		case pa::AXIS_X:
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 X%.3f Y0.0", pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_XPOS_FOR_XAXIS_MEAS] );
			break;
		case pa::AXIS_B:
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 X0.0 Y%.3f", pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_YPOS_FOR_BAXIS_MEAS] );
			break;
		case pa::AXIS_Y:
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 X0.0 Y%.3f", pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_YPOS_FOR_YAXIS_MEAS] );
			break;
		}
		step = 260;
		break;

		SEND_CMD_MDA( step, 260, 270, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 270, 280 )
		
	case 280:
		// A, B축 이동 
		switch( hAxis )
		{
		case pa::AXIS_X:
//			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 A%.3f B0.0", pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_A]*-1.0 );
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 A%.3f B0.0", pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_APOS_FOR_XAXIS_MEAS]*-1.0 );
			step = 290;
			break;
		case pa::AXIS_Y:
// 			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 A0.0 B%.3f", pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_B] );
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 A0.0 B%.3f", pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_BPOS_FOR_YAXIS_MEAS] );
			step = 290;
			break;
		case pa::AXIS_A:
		case pa::AXIS_B:
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 A0 B0" );
			step = 290;
			break;
		default:
			step = 310;
			break;
		}
		break;

		SEND_CMD_MDA( step, 290, 300, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 300, 310 )

	case 310:
		// Z축 이동 
		switch( hAxis )
		{
		case pa::AXIS_A:
		case pa::AXIS_B:
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 Z%.3f", pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_Z_AB0] );
			break;
		case pa::AXIS_X:
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 Z%.3f", pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_Z_An] );
			break;
		case pa::AXIS_Y:
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 Z%.3f", pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_Z_Bn] );
			break;
		}
		step = 320;
		break;

		SEND_CMD_MDA( step, 320, 330, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 330, 340 )

	case 340:
		// 측정 
		PAMotion->DO_MEASURE( FALSE, 
			pa::AXIS_Z, -0.01, 0.001, 
			(int)(pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MOVESPEED_FOR_MEAS_POS]), 
			(int)(pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_COUNT]), 
			(pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_ZAXIS_1ST_MAX_DISTANCE])*-1.0,
			(pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_ZAXIS_2ST_MEASURE_OFFSET]) );
		Sleep( 300 );
		step = 350;
		break;
	case 350:
		if( PAMotion->MotionDone( CPAAsyncComm::CMD_RND_DO_MEASURE, TRUE ) == TRUE ) {
			step = 360;
		}
		break;

	case 360:
		// 축정 결과 저장 
		PAMotion->GET_MEASURE_RESULT();
		fResult[1] = TO_G54( pa::AXIS_Z, CPAAsyncComm::F_TEMP_MEASURE_RESULT );
		strLog.Format( _T("result : %.5f"), fResult[1] );
		writeLog_AutoCal( strLog, TRUE );
		if( fabs( fResult[1] ) < 0.001 ) {
			step = 310;	// 다시 측정 
		} else {
			step = 370;
		}
		break;

		// Z-Up
		SEND_CMD_MDA( step, 370, 380, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 380, 400 )

		// A0 B0
		SEND_CMD_MDA( step, 400, 410, "G00 G90 G54 A0 B0" )
		MOVE_DNE_MDA( step, 410, 500 )

		//////////////////////////////////////////////////////////////////////////
		// 측정 결과를 사용해서 A, X, B, Y 값 계산 
	case 500:
		{
			if( hAxis == pa::AXIS_A ) {
				double E23 = fResult[1];
				double D23 = fResult[0];
				if( fabs(E23-D23) > 0.0001 ) {	// 2016.11.18
// 					double E5  = pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_X];
					double E5  = pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_XPOS_FOR_AAXIS_MEAS];
					double D5  = E5*-1.0; //fAMeasureXPos_*-1.0;
					AXIS_OFFSET= atan((E23-D23) / (E5-D5)) * 180.0 / 3.14159265358979;
				}
				else {
					AXIS_OFFSET= 0.0;
				}
			}
			else if( hAxis == pa::AXIS_X ) {
				double G23 = fResult[1];
				double F23 = fResult[0];
				if( fabs(G23-F23) > 0.0001 ) {	// 2016.11.18
// 					double F8  = pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_A];
					double F8  = pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_APOS_FOR_XAXIS_MEAS];
					AXIS_OFFSET= -((G23 - F23) / 2.0) / tan( F8 * 3.14159265358979 / 180.0 );
				}
				else {
					AXIS_OFFSET= 0.0;
				}
			}
			else if( hAxis == pa::AXIS_B ) {
				double K23 = fResult[1];
				double J23 = fResult[0];
				if( fabs(K23-J23) > 0.0001 ) {	// 2016.11.18
// 					double K6  = pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_Y];
					double K6  = pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_YPOS_FOR_BAXIS_MEAS];
					double J6  = K6*-1.0; //fBMeasureYPos_*-1.0;
					AXIS_OFFSET= -(atan((K23-J23)/(K6-J6)) * 180.0 / 3.14159265358979 );
				}
				else {
					AXIS_OFFSET= 0.0;
				}
			}
			else if( hAxis == pa::AXIS_Y ) {
				double M23 = fResult[1];
				double L23 = fResult[0];
				if( fabs(M23-L23) > 0.0001 ) {	// 2016.11.18
// 					double M9  = pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_B];
					double M9  = pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_BPOS_FOR_YAXIS_MEAS];
					AXIS_OFFSET= -((M23 - L23)/2.0) / tan(M9 * 3.14159265358979 / 180.0);
				}
				else {
					AXIS_OFFSET= 0.0;
				}
			}
			else {
				//ASSERT( FALSE );
				//AfxMessageBox( _T("Invalid parameter (3)"), MB_OK|MB_ICONERROR );
				CString strErrMsg;
				strErrMsg.Format( _T("Auto calibration. axis no fail(%d)"), (int)hAxis );
				throw CPException( ERR_PNC, PNC_ERR_AUTOCAL_INVALID_PARAM, (LPCTSTR)strErrMsg );
				step = 0;
				break;
			}

			if( hAxis == pa::AXIS_A || hAxis == pa::AXIS_B ) {
				pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G53][hAxis] += AXIS_OFFSET;
				PAMotion->WCFG( pa::COORD_G53, pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G53] );
			}

			strLog.Format( _T("offset : %.5f"), AXIS_OFFSET );
			writeLog_AutoCal( strLog, TRUE );

			double ftemp = pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G54][hAxis] + AXIS_OFFSET;

			//////////////////////////////////////////////////////////////////////////
			// 2017.04.27 
			// X,Y축의 경우, Min~Max 값을 비교 한다 
			if( (hAxis == pa::AXIS_X) || (hAxis == pa::AXIS_Y) )
			{
				double fMin = pa::PPAStatus->GetCoordinateOffsetDataRange()->fMin[hAxis];
				double fMax = pa::PPAStatus->GetCoordinateOffsetDataRange()->fMax[hAxis];
				if( ftemp < fMin || ftemp > fMax )
				{
					// 측정 에러. 측정을 멈추고 에러 메시지 박스를 띄운다 
					// 에러 모드 사용 
					CString strErrMsg;
					strErrMsg.Format( _T("AXIS(%d) Result(%.3f) Range(%.3f ~ %.3f)"), (int)hAxis, ftemp, fMin, fMax );
					throw CPException( ERR_PNC, PNC_ERR_AUTOCAL_RESULT_OUTOFRANGE, (LPCTSTR)strErrMsg );
				}
			}
			//////////////////////////////////////////////////////////////////////////

			pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G54][hAxis] = ftemp; // += AXIS_OFFSET;
			pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G55][hAxis] = ftemp; // += AXIS_OFFSET;
			pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G56][hAxis] = ftemp; // += AXIS_OFFSET;
			pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G57][hAxis] = ftemp; // += AXIS_OFFSET;
			pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G58][hAxis] = ftemp; // += AXIS_OFFSET;
			pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G59][hAxis] = ftemp; // += AXIS_OFFSET;

			PAMotion->WCFG( pa::COORD_G54, pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G54] );
			PAMotion->WCFG( pa::COORD_G55, pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G55] );
			PAMotion->WCFG( pa::COORD_G56, pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G56] );
			PAMotion->WCFG( pa::COORD_G57, pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G57] );
			PAMotion->WCFG( pa::COORD_G58, pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G58] );
			PAMotion->WCFG( pa::COORD_G59, pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G59] );
		}
		step = 600;
		break;

		//////////////////////////////////////////////////////////////////////////
		//
	case 600:
	//	if( fabs(AXIS_OFFSET) < 0.005 ) {
	//	if( fabs(AXIS_OFFSET) < 0.002 ) {	// 2016.11.18
		if( fabs(AXIS_OFFSET) < 0.004 ) {	// 2020.03.24
			writeLog_AutoCal( _T("stop measure"), FALSE );
			step = 700;	// complete 
		} 
		else {
			measure_count += 1;
			strLog.Format( _T("retry measure : count is %d"), measure_count );
			writeLog_AutoCal( strLog, FALSE );
			if( measure_count >= 10 ) {
				// 10회 이상 측정해도 수렴하지 않으면 에러 !
				strLog.Format( _T("measure error !!!") );
				//AfxMessageBox( strLog, MB_OK|MB_ICONERROR );
				writeLog_AutoCal( strLog, TRUE );

				CString strErrMsg;
				strErrMsg.Format( _T("Auto calibration. measure fail.") );
				throw CPException( ERR_PNC, PNC_ERR_AUTOCAL_MEASURE_FAIL, (LPCTSTR)strErrMsg );
				step = 0;
			}
			else {
				step = 10;	// retry 
				strLog.Format( _T("retry measure : %d"), measure_count );
				writeLog_AutoCal( strLog, TRUE );
			}
		}
		break;

		//////////////////////////////////////////////////////////////////////////
		// x, y, z 축을 회피 하고, 회전축을 원래대로...
		SEND_CMD_MDA( step, 700, 710, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 710, 720 )

		SEND_CMD_MDA( step, 720, 730, "G00 G90 G53 X0 Y0" )
		MOVE_DNE_MDA( step, 730, 740 )

		SEND_CMD_MDA( step, 740, 750, "G00 G90 G54 A0 B0" )
		MOVE_DNE_MDA( step, 750, 1000 )

		//////////////////////////////////////////////////////////////////////////
	case 1000:
		switch( hAxis )
		{
		case pa::AXIS_X: strLog.Format( _T("stop measure. x-axis") ); break;
		case pa::AXIS_Y: strLog.Format( _T("stop measyre. y-axis") ); break;
		case pa::AXIS_A: strLog.Format( _T("stop measure. a-axis") ); break;
		case pa::AXIS_B: strLog.Format( _T("stop measure. b-axis") ); break;
		default: strLog.Format( _T("stop XXXX measure") ); break;
		}
		writeLog_AutoCal( strLog, FALSE );
		step = 0;
		break;
	}

	return (BOOL)(step == 0);
}

BOOL pa::CPThread::doAutoCal_ZOrgOffset( BOOL bResetStep )
{
	static int step = 0;
	static double fResult[2][2];
	static double ORG_OFFSET = 0.0;
	static int MEASURE_COUNT = 0;
	static BOOL B_REMEASURE = TRUE;

	pa::SAutoCalCoordinateOffsetParam* pSCCOP = pa::PPAStatus->GetAutoCalCoordinateOffsetParam();

	CString strLog;
	double fTempXPos, fTempYPos;
	double fTempAPos, fTempBPos;

	step = bResetStep ? 1 : step;

	switch( step )
	{
	case 0: break;
	case 1:
		writeLog_AutoCal( _T("start measure. z-axis origin offset"), FALSE );
		step = 10;
		break;
		
	case 10:
		// upload g54 coordinate offset 
		for( int i = 0; i<pa::COORD_NUM; i++ ) 
		{
			pa::PAMotion->RCFG( (pa::EN_COORDINATE)i );
			Sleep(10);
		}
		step = 15;
		break;

	case 15:
		memset((void*)fResult, 0, sizeof(double)*2*2);
		ORG_OFFSET = 0.0;
		MEASURE_COUNT = 0;
		B_REMEASURE = FALSE;
		step = 20;
		break;
		
		// Z-UP
		SEND_CMD_MDA( step, 20, 30, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 30, 40 )
		// A0 B0
		SEND_CMD_MDA( step, 40, 50, "G00 G90 G54 A0 B0" )
		MOVE_DNE_MDA( step, 50, 60 )
		// X0 Y0
		SEND_CMD_MDA( step, 60, 70, "G00 G90 G54 X0 Y0" )
		MOVE_DNE_MDA( step, 70, 100 )

		//////////////////////////////////////////////////////////////////////////
		// 첫번째 측정 위치
		//////////////////////////////////////////////////////////////////////////
	case 100:
		step = 110;
		break;
	case 110:
		if( pa::MODEL_INFO.GetNumAxis() == 4 )
		{
			// 12시
			fTempXPos = 0.0;
			fTempYPos = pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_YPOS_FOR_BAXIS_MEAS] * ((MEASURE_COUNT==0) ? -1.0 : 1.0);
		}
		else 		
		{
			// 3시 
			fTempXPos = pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_XPOS_FOR_AAXIS_MEAS] * ((MEASURE_COUNT==0) ? -1.0 : 1.0);
			fTempYPos = 0.0;
		}
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 X%.3f Y%.3f", fTempXPos, fTempYPos );
		step = 120;
		break;

		SEND_CMD_MDA( step, 120, 130, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 130, 140 )

		SEND_CMD_MDA( step, 140, 150, "G00 G90 G54 A0.0 B0.0" )
		MOVE_DNE_MDA( step, 150, 160 )

	case 160:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 Z%.3f", pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_Z_AB0] );
		step = 170;
		break;

		SEND_CMD_MDA( step, 170, 180, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 180, 200 )

		// 측정 
	case 200:
		PAMotion->DO_MEASURE( FALSE, 
			pa::AXIS_Z, -0.01, 0.001, 
			(int)(pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MOVESPEED_FOR_MEAS_POS]), 
			(int)(pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_COUNT]), 
			(pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_ZAXIS_1ST_MAX_DISTANCE])*-1.0,
			(pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_ZAXIS_2ST_MEASURE_OFFSET]) );
		Sleep( 300 );
		step = 210;
		break;
	case 210:
		if( PAMotion->MotionDone( CPAAsyncComm::CMD_RND_DO_MEASURE, TRUE ) == TRUE ) {
			step = 220;
		}
		break;

		// 첫번째 측정 결과 저장 
	case 220:
		PAMotion->GET_MEASURE_RESULT();
		fResult[0][MEASURE_COUNT] = TO_G54( pa::AXIS_Z, CPAAsyncComm::F_TEMP_MEASURE_RESULT );
		strLog.Format( _T("result[0][%d] = %.5f"), MEASURE_COUNT, fResult[0][MEASURE_COUNT] );
		writeLog_AutoCal( strLog, TRUE );

		if( fabs(fResult[0][MEASURE_COUNT]) < 0.001 ) {
			step = 160;	// 재 측정 
		}
		else {
			step = 230;
		}
		break;

		SEND_CMD_MDA( step, 230, 240, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 240, 250 )

	case 250:
		MEASURE_COUNT++;
		if( MEASURE_COUNT < 2 ) {
			step = 100;
		} else {
			step = 300;
		}
		break;

		//////////////////////////////////////////////////////////////////////////
		// x, y, z 축을 회피 하고, 회전 축을 회전 시킨다 
		//////////////////////////////////////////////////////////////////////////
		SEND_CMD_MDA( step, 300, 310, "G00 G90 G53 X0 Y0" )
		MOVE_DNE_MDA( step, 310, 320 )

	case 320:
		if( pa::PPAStatus->GetThreadState()->hAutoCal_RotateAxis == pa::AXIS_A ) {
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 A180 B0" );
		} else {
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 A0 B180" );
		}
		step = 330;
		break;

		SEND_CMD_MDA( step, 330, 340, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 340, 400 )

		//////////////////////////////////////////////////////////////////////////
		// 두번째 위치에서 측정 
		//////////////////////////////////////////////////////////////////////////
	case 400:
		MEASURE_COUNT = 0;
		step = 500;
		break;

	case 500:
		step = 510;
		break;
	case 510:
		if( pa::MODEL_INFO.GetNumAxis() == 4 )
		{
			fTempXPos = 0.0;
			fTempYPos = pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_YPOS_FOR_BAXIS_MEAS] * ((MEASURE_COUNT==0) ? -1.0 : 1.0);
		}
		else 
		{
			fTempXPos = pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_XPOS_FOR_AAXIS_MEAS] * ((MEASURE_COUNT==0) ? -1.0 : 1.0);
			fTempYPos = 0.0;
		}
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 X%.3f Y%.3f", fTempXPos, fTempYPos );
		step = 520;
		break;

		SEND_CMD_MDA( step, 520, 530, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 530, 540 )
		
	case 540:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 Z%.3f", pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_Z_AB0] );
		step = 550;
		break;

		SEND_CMD_MDA( step, 550, 560, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 560, 570 )

		// 측정 
	case 570:
		PAMotion->DO_MEASURE( FALSE, 
			pa::AXIS_Z, -0.01, 0.001, 
			(int)(pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MOVESPEED_FOR_MEAS_POS]), 
			(int)(pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_COUNT]), 
			(pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_ZAXIS_1ST_MAX_DISTANCE])*-1.0,
			(pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_ZAXIS_2ST_MEASURE_OFFSET]) );
		Sleep( 300 );
		step = 580;
		break;
	case 580:
		if( PAMotion->MotionDone( CPAAsyncComm::CMD_RND_DO_MEASURE, TRUE ) == TRUE ) {
			step = 590;
		}
		break;

		// 첫번째 측정 결과 저장 
	case 590:
		PAMotion->GET_MEASURE_RESULT();

		fResult[1][MEASURE_COUNT] = TO_G54( pa::AXIS_Z, CPAAsyncComm::F_TEMP_MEASURE_RESULT );
		strLog.Format( _T("result[1][%d] = %.5f"), MEASURE_COUNT, fResult[1][MEASURE_COUNT] );
		writeLog_AutoCal( strLog, TRUE );

		if( fabs(fResult[1][MEASURE_COUNT]) < 0.001 ) {
			step = 540;	// 재 측정 
		} else {
			step = 600;
		}
		break;

		SEND_CMD_MDA( step, 600, 610, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 610, 620 )

	case 620:
		MEASURE_COUNT++;
		if( MEASURE_COUNT < 2 ) {
			step = 500;
		} else {
			step = 700;
		}
		break;

		//////////////////////////////////////////////////////////////////////////
		// x, y, z 축을 회피 하고, 회전축을 원래대로...
		SEND_CMD_MDA( step, 700, 710, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 710, 720 )

		SEND_CMD_MDA( step, 720, 730, "G00 G90 G53 X0 Y0" )
		MOVE_DNE_MDA( step, 730, 740 )

		SEND_CMD_MDA( step, 740, 750, "G00 G90 G54 A0 B0" )
		MOVE_DNE_MDA( step, 750, 800 )

		//////////////////////////////////////////////////////////////////////////
		// 결과 저장 
	case 800:
		{
			// 결과 계산 
			double	PI = 3.14159265358979;

			//	double	F13 = fZOrgOffsetDiskThick_;		// 디스크 두께
			double	F13 = pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_DISK_THICK];
			double	O25 = 0.0;		//-0.0016;		// A(orB)축 보정 각도 

			double	N5  = -34.0;	//-35.0;		// A0에서 3시 측정하기 위한 X축 위치 (-35.0)
			double	O5  = 34.0;		//35.0;			// A0에서 9시 측정하기 위한 X축 위치 (35.0)
			double	N23 = 5.0138;	//4.9260;		// A0에서 3시의 Z축 측정 결과	
			double	O23 = 5.0101;	//4.863;		// A0에서 9시의 Z축 측정 결과 

			double	P5  = -34.0;	//-35.0;		// A180에서 3시 측정하기 위한 X축 위치 (-35.0)
			double	Q5  = 34.0;		//35;			// A180에서 9시 측정하기 위한 X축 위치 (35.0)
			double	P23 = 4.7255;	//5.103;		// A180에서 3시의 Z축 측정 결과 
			double	Q23 = 4.7780;	//5.162;		// A180에서 9시의 Z축 측정 결과 

			//	N5 = fZOrgOffsetXPos_ * -1.0;	// 3시 측정 위치
			//	O5 = fZOrgOffsetXPos_;			// 9시 측정 위치
// 			N5 = pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_X] * -1.0;		// -35.0
// 			O5 = pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_X];			// 35.0
			N5 = pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_XPOS_FOR_AAXIS_MEAS] * -1.0;		// -35.0
			O5 = pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_XPOS_FOR_AAXIS_MEAS];				// 35.0
			N23= fResult[0][0];				// 3시 측정 결과 
			O23= fResult[0][1];				// 9시 측정 결과 

			//	P5 = fZOrgOffsetXPos_ * -1.0;	// 3시 측정 위치
			//	Q5 = fZOrgOffsetXPos_;			// 9시 측정 위치
// 			P5 = pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_X] * -1.0;		// -35.0
// 			Q5 = pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_X];			// 35.0
			P5 = pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_XPOS_FOR_AAXIS_MEAS] * -1.0;		// -35.0
			Q5 = pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_XPOS_FOR_AAXIS_MEAS];				// 35.0
			P23= fResult[1][0];				// 3시 측정 결과 
			Q23= fResult[1][1];				// 9시 측정 결과 

			double f1 = (atan((P23-Q23)/(Q5-P5)))*180.0/PI;	// 180도 
			double f2 = (atan((N23-O23)/(O5-N5)))*180.0/PI;	// 0도 
			strLog.Format( _T("0 degree's tilt  : %.5f"), f2 );
			writeLog_AutoCal( strLog, TRUE );
			strLog.Format( _T("180 degree's tilt : %.5f"), f1 );
			writeLog_AutoCal( strLog, TRUE );
			O25 = ( f1 + f2 ) / 2.0;		
			O25 *= -1.0;

			/*
// 			double f0 = (tan((O25*-1.0)*PI/180.0))*(-35-(35-((N23-((F13/2)/(cos((atan((N23-O23)/(O5-N5))*180.0/PI)*PI/180.0)))) - 
// 				(P23-((F13/2)/(cos(((atan((P23-Q23)/(Q5-P5)))*180.0/PI)*PI/180.0)))))/((N23-O23)/(O5-N5)-(P23-Q23)/(Q5-P5)))) + 
// 				(((N23-O23)/(O5-N5))*((35-((N23-((F13/2)/(cos((atan((N23-O23)/(O5-N5))*180.0/PI)*PI/180.0)))) - 
// 				(P23-((F13/2)/(cos(((atan((P23-Q23)/(Q5-P5)))*180.0/PI)*PI/180.0)))))/((N23-O23)/(O5-N5)-(P23-Q23)/(Q5-P5)))-35) + 
// 				(N23-((F13/2)/(cos((atan((N23-O23)/(O5-N5))*180.0/PI)*PI/180.0)))));
			double f0 = (tan((O25*-1.0)*PI/180.0))*(N5-(O5-((N23-((F13/2)/(cos((atan((N23-O23)/(O5-N5))*180.0/PI)*PI/180.0)))) - 
				(P23-((F13/2)/(cos(((atan((P23-Q23)/(Q5-P5)))*180.0/PI)*PI/180.0)))))/((N23-O23)/(O5-N5)-(P23-Q23)/(Q5-P5)))) + 
				(((N23-O23)/(O5-N5))*((O5-((N23-((F13/2)/(cos((atan((N23-O23)/(O5-N5))*180.0/PI)*PI/180.0)))) - 
				(P23-((F13/2)/(cos(((atan((P23-Q23)/(Q5-P5)))*180.0/PI)*PI/180.0)))))/((N23-O23)/(O5-N5)-(P23-Q23)/(Q5-P5)))-O5) + 
				(N23-((F13/2)/(cos((atan((N23-O23)/(O5-N5))*180.0/PI)*PI/180.0)))));

// 			double f180 = (tan((O25*-1.0)*PI/180))*(35-(35-((N23-((F13/2)/(cos((atan((N23-O23)/(O5-N5))*180/PI)*PI/180)))) -
// 				(P23-((F13/2)/(cos(((atan((P23-Q23)/(Q5-P5)))*180/PI)*PI/180)))))/((N23-O23)/(O5-N5)-(P23-Q23)/(Q5-P5)))) +
// 				(((N23-O23)/(O5-N5))*((35-((N23-((F13/2)/(cos((atan((N23-O23)/(O5-N5))*180/PI)*PI/180)))) -
// 				(P23-((F13/2)/(cos(((atan((P23-Q23)/(Q5-P5)))*180/PI)*PI/180)))))/((N23-O23)/(O5-N5)-(P23-Q23)/(Q5-P5)))-35) +
// 				(N23-((F13/2)/(cos((atan((N23-O23)/(O5-N5))*180/PI)*PI/180)))));
			double f180 = (tan((O25*-1.0)*PI/180.0))*(Q5-(Q5-((N23-((F13/2)/(cos((atan((N23-O23)/(O5-N5))*180.0/PI)*PI/180.0)))) -
				(P23-((F13/2)/(cos(((atan((P23-Q23)/(Q5-P5)))*180.0/PI)*PI/180.0)))))/((N23-O23)/(O5-N5)-(P23-Q23)/(Q5-P5)))) +
				(((N23-O23)/(O5-N5))*((Q5-((N23-((F13/2)/(cos((atan((N23-O23)/(O5-N5))*180.0/PI)*PI/180.0)))) -
				(P23-((F13/2)/(cos(((atan((P23-Q23)/(Q5-P5)))*180.0/PI)*PI/180.0)))))/((N23-O23)/(O5-N5)-(P23-Q23)/(Q5-P5)))-Q5) +
				(N23-((F13/2)/(cos((atan((N23-O23)/(O5-N5))*180.0/PI)*PI/180.0)))));
			*/

// 			N5 = pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_X] * -1.0;		// -35.0
// 			O5 = pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_X];			// 35.0
			// 원래것
			/*
			double f0 = (tan((O25*-1.0)*PI/180.0))*(-35-(35-((N23-((F13/2)/(cos((atan((N23-O23)/(O5-N5))*180.0/PI)*PI/180.0)))) - 
				(P23-((F13/2)/(cos(((atan((P23-Q23)/(Q5-P5)))*180.0/PI)*PI/180.0)))))/((N23-O23)/(O5-N5)-(P23-Q23)/(Q5-P5)))) + 
				(((N23-O23)/(O5-N5))*((35-((N23-((F13/2)/(cos((atan((N23-O23)/(O5-N5))*180.0/PI)*PI/180.0)))) - 
				(P23-((F13/2)/(cos(((atan((P23-Q23)/(Q5-P5)))*180.0/PI)*PI/180.0)))))/((N23-O23)/(O5-N5)-(P23-Q23)/(Q5-P5)))-35) + 
				(N23-((F13/2)/(cos((atan((N23-O23)/(O5-N5))*180.0/PI)*PI/180.0)))));
			*/
			double f0 = (tan((O25*-1.0)*PI/180.0))*(N5-(O5-((N23-((F13/2)/(cos((atan((N23-O23)/(O5-N5))*180.0/PI)*PI/180.0)))) - 
				(P23-((F13/2)/(cos(((atan((P23-Q23)/(Q5-P5)))*180.0/PI)*PI/180.0)))))/((N23-O23)/(O5-N5)-(P23-Q23)/(Q5-P5)))) + 
				(((N23-O23)/(O5-N5))*((O5-((N23-((F13/2)/(cos((atan((N23-O23)/(O5-N5))*180.0/PI)*PI/180.0)))) - 
				(P23-((F13/2)/(cos(((atan((P23-Q23)/(Q5-P5)))*180.0/PI)*PI/180.0)))))/((N23-O23)/(O5-N5)-(P23-Q23)/(Q5-P5)))-O5) + 
				(N23-((F13/2)/(cos((atan((N23-O23)/(O5-N5))*180.0/PI)*PI/180.0)))));

// 			P5 = pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_X] * -1.0;		// -35.0
// 			Q5 = pSCCOP->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_X];			// 35.0
			// 원래것
			/*
			double f180 = (tan((O25*-1.0)*PI/180))*(35-(35-((N23-((F13/2)/(cos((atan((N23-O23)/(O5-N5))*180/PI)*PI/180)))) -
				(P23-((F13/2)/(cos(((atan((P23-Q23)/(Q5-P5)))*180/PI)*PI/180)))))/((N23-O23)/(O5-N5)-(P23-Q23)/(Q5-P5)))) +
				(((N23-O23)/(O5-N5))*((35-((N23-((F13/2)/(cos((atan((N23-O23)/(O5-N5))*180/PI)*PI/180)))) -
				(P23-((F13/2)/(cos(((atan((P23-Q23)/(Q5-P5)))*180/PI)*PI/180)))))/((N23-O23)/(O5-N5)-(P23-Q23)/(Q5-P5)))-35) +
				(N23-((F13/2)/(cos((atan((N23-O23)/(O5-N5))*180/PI)*PI/180)))));
			*/
			double f180 = (tan((O25*-1.0)*PI/180))*(Q5-(Q5-((N23-((F13/2)/(cos((atan((N23-O23)/(O5-N5))*180/PI)*PI/180)))) -
				(P23-((F13/2)/(cos(((atan((P23-Q23)/(Q5-P5)))*180/PI)*PI/180)))))/((N23-O23)/(O5-N5)-(P23-Q23)/(Q5-P5)))) +
				(((N23-O23)/(O5-N5))*((Q5-((N23-((F13/2)/(cos((atan((N23-O23)/(O5-N5))*180/PI)*PI/180)))) -
				(P23-((F13/2)/(cos(((atan((P23-Q23)/(Q5-P5)))*180/PI)*PI/180)))))/((N23-O23)/(O5-N5)-(P23-Q23)/(Q5-P5)))-Q5) +
				(N23-((F13/2)/(cos((atan((N23-O23)/(O5-N5))*180/PI)*PI/180)))));

			double fZOrgOffset = (f0 + f180) / 2.0;                                                                                                                                                                                                                                                          
			double fABOffset = O25;

			//////////////////////////////////////////////////////////////////////////
			// 2017.04.27 
			// Z축 Origin Offset이 Min-Max 값을 비교 한다 
			{
 				double ftemp = pa::PConfig->pConfig_->fOptionData[pa::OPTION_ZAXIS_ORIGIN_OFFSET] + fZOrgOffset;
				double fMin = pa::PPAStatus->GetCoordinateOffsetDataRange()->fMin[pa::AXIS_Z];
				double fMax = pa::PPAStatus->GetCoordinateOffsetDataRange()->fMax[pa::AXIS_Z];
				if( ftemp < fMin || ftemp > fMax ) 
				{
					// 측정 에러. 측정을 멈추고 에러 메시지 박스를 띄운다 
					// 에러 모드 사용 
					CString strErrMsg;
					strErrMsg.Format( _T("AXIS(%d) Result(%.3f) Range(%.3f ~ %.3f)"), (int)pa::AXIS_Z, ftemp, fMin, fMax );
					throw CPException( ERR_PNC, PNC_ERR_AUTOCAL_RESULT_OUTOFRANGE, (LPCTSTR)strErrMsg );
				}
			}
			//////////////////////////////////////////////////////////////////////////

			//////////////////////////////////////////////////////////////////////////
			// A(or B)축 Offset 적용
			if( pa::MODEL_INFO.GetNumAxis() != 4 )
			{
				pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G53][pa::AXIS_A] += fABOffset;
				pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G54][pa::AXIS_A] += fABOffset;	
				pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G55][pa::AXIS_A] += fABOffset;
				pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G56][pa::AXIS_A] += fABOffset;
				pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G57][pa::AXIS_A] += fABOffset;
				pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G58][pa::AXIS_A] += fABOffset;
				pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G59][pa::AXIS_A] += fABOffset;

				PAMotion->WCFG( pa::COORD_G53, pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G53] );
				PAMotion->WCFG( pa::COORD_G54, pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G54] );
				PAMotion->WCFG( pa::COORD_G55, pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G55] );
				PAMotion->WCFG( pa::COORD_G56, pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G56] );
				PAMotion->WCFG( pa::COORD_G57, pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G57] );
				PAMotion->WCFG( pa::COORD_G58, pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G58] );
				PAMotion->WCFG( pa::COORD_G59, pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G59] );
			}

//			if( fabs(fABOffset) > 0.005 ) {
		//	if( fabs(fZOrgOffset) > 0.005 ) {
		//	if( fabs(fZOrgOffset) > 0.002 ) {	// 2016.11.18
			if( fabs(fZOrgOffset) > 0.004 ) {	// 2020.03.24
				B_REMEASURE = TRUE;
			} else {
				B_REMEASURE = FALSE;
			}

			// Z-Origin Offset 적용
			double fNewZOrgOffset = pa::PConfig->pConfig_->fOptionData[pa::OPTION_ZAXIS_ORIGIN_OFFSET] + fZOrgOffset;
			pa::PConfig->pConfig_->fOptionData[pa::OPTION_ZAXIS_ORIGIN_OFFSET] = fNewZOrgOffset;
			PAMotion->WZOO( fNewZOrgOffset );

			// 결과 출력 
			strLog.Format( _T("a-axis offset : %.5f"), fABOffset );
			writeLog_AutoCal( strLog, TRUE );
			strLog.Format( _T("z-axis origin offset : %.5f"), fZOrgOffset );
			writeLog_AutoCal( strLog, TRUE );
			strLog.Format( _T("new z-axis origin offset : %.5f"), fNewZOrgOffset );
			writeLog_AutoCal( strLog, TRUE );		
		}
		step = 810;
		break;

	case 810:
		step = 1000;
		break;

		// A축 Offset이 0.005 이상이면, 재 측정 
	case 1000:
		if( B_REMEASURE == FALSE ) {
			step = 5000;
		} else {
			step = 1200;
		}
		break;

		//////////////////////////////////////////////////////////////////////////
		// 현재 들고있는 툴의 길이보정을 한다 
	case 1200:
		step = 1210;
		break;

		SEND_CMD_MDA( step, 1210, 1220, "M207" )
		MOVE_DNE_MDA( step, 1220, 1230 )

	case 1230:
		strLog.Format( _T("re-start measure z-axis origin offset") );
		writeLog_AutoCal( strLog, TRUE );
		step = 10;
		break;
		//////////////////////////////////////////////////////////////////////////

	case 5000:
		writeLog_AutoCal( _T("stop measure. z-axis origin offset"), FALSE );
		step = 0;
		break;
	}

	return (BOOL)( step == 0 );
}

BOOL pa::CPThread::doAutoCal_AB_Distance( BOOL bResetStep )
{
	static int step = 0;
	static double	fRESULT[2];				// 측정한 점의 좌표 
	pa::SAutoCalCoordinateOffsetParam* pSCCOP = pa::PPAStatus->GetAutoCalCoordinateOffsetParam();

	CString strLog;

	step = bResetStep ? 1 : step;

	switch( step )
	{
	case 0: break;
	case 1:
		writeLog_AutoCal( _T("start measure. a/b axis distance"), FALSE );
		step = 10;
		break;

	case 10:
		// upload g54 coorinate offset 
		for( int i = 0; i<pa::COORD_NUM; i++ ) {
			pa::PAMotion->RCFG( (pa::EN_COORDINATE)i );
			Sleep( 10 );
		}
		fRESULT[0] = fRESULT[1] = 0.0;
		step = 100;
		break;

		// Z-Up
		SEND_CMD_MDA( step, 100, 110, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 110, 120 )
		// A0 B0
		SEND_CMD_MDA( step, 120, 130, "G00 G90 G54 A0 B0" )
		MOVE_DNE_MDA( step, 130, 140 )
		// X0 Y0
		SEND_CMD_MDA( step, 140, 150, "G00 G90 G54 X0 Y0" )
		MOVE_DNE_MDA( step, 150, 500 )

		//////////////////////////////////////////////////////////////////////////
		// 첫번째 측정 
		//////////////////////////////////////////////////////////////////////////
	case 500:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 Z%.3f", 
			pSCCOP->fParam[SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_Z_AB0] );
		step = 510;
		break;
		SEND_CMD_MDA( step, 510, 520, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 520, 530 )

	case 530:
		PAMotion->DO_MEASURE( FALSE,
			pa::AXIS_Z, -0.01, 0.001,
			(int)(pSCCOP->fParam[SAutoCalCoordinateOffsetParam::PARAM_MOVESPEED_FOR_MEAS_POS]),
			(int)(pSCCOP->fParam[SAutoCalCoordinateOffsetParam::PARAM_MEASURE_COUNT]),
			(pSCCOP->fParam[SAutoCalCoordinateOffsetParam::PARAM_ZAXIS_1ST_MAX_DISTANCE])*-1.0,
			(pSCCOP->fParam[SAutoCalCoordinateOffsetParam::PARAM_ZAXIS_2ST_MEASURE_OFFSET]) );
		Sleep(300);
		step = 540;
		break;
	case 540:
		if( PAMotion->MotionDone( CPAAsyncComm::CMD_RND_DO_MEASURE, TRUE ) == TRUE ) {
			step = 550;
		}
		break;
		// 측정 결과 저장 
	case 550:
		PAMotion->GET_MEASURE_RESULT();
		strLog.Format( _T("result : %.5f"), CPAAsyncComm::F_TEMP_MEASURE_RESULT );
		writeLog_AutoCal( strLog, TRUE );
		fRESULT[0] = TO_G54( pa::AXIS_Z, CPAAsyncComm::F_TEMP_MEASURE_RESULT );
		step = 560;
		break;

		SEND_CMD_MDA( step, 560, 570, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 570, 600 )

		//////////////////////////////////////////////////////////////////////////
		// 두번째 측정 
		//////////////////////////////////////////////////////////////////////////
	case 600:
// 		sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 B%.3f", 
// 			pSCCOP->fParam[SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_B] );
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 B%.3f", 
			pSCCOP->fParam[SAutoCalCoordinateOffsetParam::PARAM_BPOS_FOR_YAXIS_MEAS] );
		step = 610;
		break;
		SEND_CMD_MDA( step, 610, 620, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 620, 630 )

	case 630:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 Z%.3f", 
			pSCCOP->fParam[SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_Z_AB0] );
		step = 640;
		break;
		SEND_CMD_MDA( step, 640, 650, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 650, 660 )

	case 660:
		PAMotion->DO_MEASURE( FALSE,
			pa::AXIS_Z, -0.01, 0.001,
			(int)(pSCCOP->fParam[SAutoCalCoordinateOffsetParam::PARAM_MOVESPEED_FOR_MEAS_POS]),
			(int)(pSCCOP->fParam[SAutoCalCoordinateOffsetParam::PARAM_MEASURE_COUNT]),
			(pSCCOP->fParam[SAutoCalCoordinateOffsetParam::PARAM_ZAXIS_1ST_MAX_DISTANCE])*-1.0,
			(pSCCOP->fParam[SAutoCalCoordinateOffsetParam::PARAM_ZAXIS_2ST_MEASURE_OFFSET]) );
		Sleep(300);
		step = 670;
		break;

	case 670:
		if( PAMotion->MotionDone( CPAAsyncComm::CMD_RND_DO_MEASURE, TRUE ) == TRUE ) {
			step = 680;
		}
		break;
		// 측정 결과 저장 
	case 680:
		PAMotion->GET_MEASURE_RESULT();
		strLog.Format( _T("result : %.5f"), CPAAsyncComm::F_TEMP_MEASURE_RESULT );
		writeLog_AutoCal( strLog, TRUE );
		fRESULT[1] = TO_G54( pa::AXIS_Z, CPAAsyncComm::F_TEMP_MEASURE_RESULT );
		step = 690;
		break;

		SEND_CMD_MDA( step, 690, 700, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 700, 710 )
		
		SEND_CMD_MDA( step, 710, 720, "G00 G90 G53 X0 Y0" )
		MOVE_DNE_MDA( step, 720, 800 )

		//////////////////////////////////////////////////////////////////////////
		// 측정 결과 저장
		//////////////////////////////////////////////////////////////////////////
	case 800:
		{
			double z0 = fRESULT[0];
			double h2 = fRESULT[1];
			double r  = pSCCOP->fParam[SAutoCalCoordinateOffsetParam::PARAM_TOOL_DIAMETER] / 2.0;
//			double theta_radian = pSCCOP->fParam[SAutoCalCoordinateOffsetParam::PARAM_MEASURE_POS_B] * (3.1415926535 / 180.0);
			double theta_radian = pSCCOP->fParam[SAutoCalCoordinateOffsetParam::PARAM_BPOS_FOR_YAXIS_MEAS] * (3.1415926535 / 180.0);
			double result = 0.0;
			result = ( h2 + r ) * cos( theta_radian ) - ( z0 + r );

			strLog.Format( _T("a/b axis distance : %.5f"), result );
			writeLog_AutoCal( strLog, TRUE );
		}
		step = 810;
		break;

	case 810:
		step = 0;
		break;
	}

	return (BOOL)( step == 0 );
}

// 툴을 잡은 후 대기 위치(G54 X0 Y0)로 이동한다 
BOOL pa::CPThread::doAutlCal_MoveReadyPos( BOOL bResetStep )
{
	static int step = 0;

	step = ( bResetStep ) ? 1 : step;

	switch( step )
	{
	case 1:
		step = 10;
		break;
		
	case 10:
		// Z-UP
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 X%.3f Y%.3f Z%.3f A%.3f B%.3f",
			pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_X],
			pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_Y],
			0.0,
			pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_A],
			pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_B] );
		step = 20;
		break;

		SEND_CMD_MDA( step, 20, 30, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 30, 40 )

	case 40:
		// A0
		if( pa::MODEL_INFO.GetNumAxis() == 5 ) {
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 X%.3f Y%.3f Z%.3f A%.3f B%.3f",
				pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_X],
				pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_Y],
				pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_Z],
				0.0,
				pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_B] );
			step = 60;
		} 
		else if( pa::MODEL_INFO.GetNumAxis() == 4 ) {
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 X%.3f Y%.3f Z%.3f A%.3f",
				pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_X],
				pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_Y],
				pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_Z],
				0.0 );				
			step = 60;
		}
		else {
			step = 80;
		}
		break;

		SEND_CMD_MDA( step, 60, 70, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 70, 80 )

	case 80:
		// X0
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 X%.3f Y%.3f Z%.3f A%.3f B%.3f",
			0.0,
			pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_Y],
			pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_Z],
			pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_A],
			pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_B] );
		step = 90;
		break;

		SEND_CMD_MDA( step, 90, 100, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 100, 110 )

	case 110:
		// Y0 B0 
		{
			BOOL isBAxisMove = (pa::MODEL_INFO.GetNumAxis() >= 5) ? TRUE : FALSE;
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 X%.3f Y%.3f Z%.3f A%.3f B%.3f", 
				pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_X],
				0.0,
				pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_Z],
				pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_A],
				0.0 );
		}
		step = 120;
		break;

		SEND_CMD_MDA( step, 120, 130, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 130, 140 )

	case 140:
//		switch( PConfig->pConfig_->nNumAxis )
		switch( pa::MODEL_INFO.GetNumAxis() )
		{
		case 4:
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 X0 Y0 Z0 A0" );
			break;
		case 5:
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 X0 Y0 Z0 A0 B0" );
			break;
		default:
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 X0 Y0 Z0" );
			break;
		}
		step = 150;
		break;

		SEND_CMD_MDA( step, 150, 160, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 160, 170 )

		SEND_CMD_MDA( step, 170, 180, "G00 G90 G54 X0 Y0" )
		MOVE_DNE_MDA( step, 180, 190 )

	case 190:
		step = 0;
		break;
	}

	return (BOOL)( step == 0 );
}

//////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////

void pa::CPThread::doAutoTeaching_ToolPocket8()
{
	static double	F_MEASURE_RESULT[3][2];
	static int		TOOL_NO = 0;
	static double	F_A_ESCAPE_POS = -10.0;	//
	static double	F_B_ESCAPE_POS = 0.0;	//
	int&	step = nStep_[RUNMODE_RUN];
	int		ntemp= 0;
	CString strLog;

	pa::SAutoTeachToolPocketParam* p = (pa::SAutoTeachToolPocketParam*)(PPAStatus->GetAutoTeachToolPocketParam());

	switch( step )
	{
	case 52000:
		strLog.Format( _T("start. auto teaching for tool pocket") );
		writeLog_AutoCal( strLog, FALSE );

		F_MEASURE_RESULT[0][0] = F_MEASURE_RESULT[0][1] = 0.0;
		F_MEASURE_RESULT[1][0] = F_MEASURE_RESULT[1][1] = 0.0;
		F_MEASURE_RESULT[2][0] = F_MEASURE_RESULT[2][1] = 0.0;
		pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable = 0;
		TOOL_NO = 0;
		step = 52010;
		break;

		//////////////////////////////////////////////////////////////////////////
		// 통전용 툴을 잡는다 
	case 52010:
		TOOL_NO = p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_NO];
		if( TOOL_NO != 0 ) 
		{
			if( TOOL_NO == pa::PPAStatus->GetPAStatus()->nCurrentToolNo ) {
			//	step = 52050; // 툴을 가지고 있음 
				step = 52040;	
			} else {
				step = 52020; // 툴을 바꾼다 
			}
		}
		else 
		{
			// 툴 번호가 0이면, 툴 잡는 동작을 하지 않는다 
			step = 52050;	// 툴을 가지고 있음 
		}
		break;
	case 52020:
		doAutoCal_Prepare( TRUE, TOOL_NO );
		step = 52030;
		break;
	case 52030:
		if( doAutoCal_Prepare( FALSE, TOOL_NO ) == TRUE ) {
		//	step = 52050;
			step = 52040;
		}
		break;

		//////////////////////////////////////////////////////////////////////////
		// 2017.08.22. Tool 번호가 같을 경우, 길이 보정 플래그를 확인 한다 
	case 52040:
		if( TOOL_NO != 0 && pa::PPAStatus->GetPAStatus()->nToolLengthUpdateFlag == 0 ) {
			step = 52042;
		} else {
			step = 52050;
		}
		break;
		SEND_CMD_MDA( step, 52042, 52044, "M207" )
		MOVE_DNE_MDA( step, 52044, 52050 )

		//////////////////////////////////////////////////////////////////////////
		// 케이블 연결 메시지 박스를 띄운다
		//////////////////////////////////////////////////////////////////////////
	case 52050:
		step = 52051;
		break;
// 		{
// 			CAutoCalDlg::SHOW_DLG();
// 			int sel = CAutoCalDlg::WAIT_FOR_SELECT();
// 			CAutoCalDlg::HIDE_DLG();
// 			if( sel == IDOK ) {
// 				pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable = 1;	// 계속 진행 
// 			} else {
// 				pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable = 2;	// 측정 멈춤 
// 			}
// 		}
// 		step = 52060;
//		break;
	case 52051:
		CAutoCalDlg::SHOW_DLG();
		step = 52052;
		break;
	case 52052:
		{
			int sel = CAutoCalDlg::WAIT_FOR_SELECT2();
			if (sel == -1) break;
			else {
				if (sel == IDOK) {
					pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable = 1;
				}
				else {
					pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable = 2;
				}
				CAutoCalDlg::HIDE_DLG();
				step = 52053;
			}
		}
		break;
	case 52053:
		step = 52060;
		break;

		// 통전 케이블 연결을 기다린다 
	case 52060:
		if( pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable != 0 ) {
			if( pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable == 1 ) {
				step = 52070;	// 작업 진행 
			} else {
				step = 52800;	// 작업 취소 
			}
		}
		break;

		// ATC Door를 연다 
	case 52070:
		pa::PAMotion->ATCDoor( CPAMotion::OPEN );	// Blocking 됨 
		Sleep( 300 );
		step = 52080;
		break;

	case 52080:
		step = 52100;
//		step = 52420;	// Y축만 테스트 
		break;

		//////////////////////////////////////////////////////////////////////////
		// 측정 시작
		//////////////////////////////////////////////////////////////////////////
		// Z Up
	case 52100:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 X%.3f Y%.3f Z0 A%.3f B%.3f",
			pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_X],
			pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_Y],
			pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_A],
			pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_B] );
		step = 52110;
		break;
		SEND_CMD_MDA( step, 52110, 52120, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 52120, 52130 )

		// P1 측정 : X축 - 방향 접근 
	case 52130:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 X%.3f Y%.3f Z0 A%.3f B%.3f",
			p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_P1_XPOS],
			p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_P1_YPOS],
			F_A_ESCAPE_POS,		//pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_A],
			F_B_ESCAPE_POS );	//pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_B] );
		step = 52140;
		break;
		SEND_CMD_MDA( step, 52140, 52150, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 52150, 52160 )

	case 52160:
	//	sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 Z%.3f", p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_ZPOS] );
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 Z%.3f", p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_P1_ZPos] );
		step = 52170;
		break;
		SEND_CMD_MDA( step, 52170, 52180, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 52180, 52190 )

		// 측정 
	case 52190:
		{
			int		measure_count = (int)p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_COUNT];
			double	f1st_max_distance	= p->fParam[SAutoTeachToolPocketParam::PARAM_1ST_MAX_DISTANCE] * -1.0;
			double	f2st_measure_offset = p->fParam[SAutoTeachToolPocketParam::PARAM_2ST_MEASURE_OFFSET];
													// + 값을 주면, touch 시 멈추고 무한 루프 
													// - 값을 주면, touch 후 멈추고, 입력 값 만큼 접근 방향으로 이동 후 멈춤 
			PAMotion->DO_MEASURE( FALSE, 
				pa::AXIS_X, 
				-0.01, 0.001,
				(int)p->fParam[SAutoTeachToolPocketParam::PARAM_MOVESPEED_FOR_MEAS_POS],
				measure_count, 
				f1st_max_distance,
				f2st_measure_offset );
		}
		Sleep( 300 );
		step = 52200;
		break;
	case 52200:
		if( PAMotion->MotionDone( CPAAsyncComm::CMD_RND_DO_MEASURE, TRUE ) == TRUE ) {
			step = 52210;
		}
		break;
		// 측정 결과 저장 
	case 52210:
		PAMotion->GET_MEASURE_RESULT();
// 		strLog.Format( _T("result : %.5f"), CPAAsyncComm::F_TEMP_MEASURE_RESULT );
// 		writeLog_AutoCal( strLog, TRUE );
		F_MEASURE_RESULT[0][0] = CPAAsyncComm::F_TEMP_MEASURE_RESULT - (p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_DIAMETER]/2.0); 
		F_MEASURE_RESULT[0][1] = p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_P1_YPOS];	//		PPAStatus->GetPAStatus()->fPosition[pa::AXIS_Y];
		strLog.Format( _T("point 1 = [%.4f, %.4f]"), F_MEASURE_RESULT[0][0], F_MEASURE_RESULT[0][1] );
		writeLog_AutoCal( strLog, TRUE );
		step = 52220;
		break;
		
		// Z Up
		SEND_CMD_MDA( step, 52220, 52230, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 52230, 52300 )

	case 52300:
		step = 52330;
		break;

		// P2 측정 : X축 - 방향 접근 
	case 52330:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 X%.3f Y%.3f Z0.0 A%.3f B%.3f",
			p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_P2_XPOS], 
			p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_P2_YPOS], 
			F_A_ESCAPE_POS,		//pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_A],
			F_B_ESCAPE_POS );	//pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_B] );
		step = 52340;
		break;
		SEND_CMD_MDA( step, 52340, 52350, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 52350, 52360 )

	case 52360:
	//	sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 Z%.3f", p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_ZPOS] );
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 Z%.3f", p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_P2_ZPos] );
		step = 52370;
		break;
		SEND_CMD_MDA( step, 52370, 52380, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 52380, 52390 )

		// 측정 
	case 52390:
// 		PAMotion->DO_MEASURE( FALSE, 
// 			pa::AXIS_X, 
// 			-0.01, 0.001,
// 			(int)p->fParam[SAutoTeachToolPocketParam::PARAM_MOVESPEED_FOR_MEAS_POS],
// 			(int)p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_COUNT],
// 			(p->fParam[SAutoTeachToolPocketParam::PARAM_1ST_MAX_DISTANCE]),
// 			(p->fParam[SAutoTeachToolPocketParam::PARAM_2ST_MEASURE_OFFSET]) );
		{
			int		measure_count = (int)p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_COUNT];
			double	f1st_max_distance	= p->fParam[SAutoTeachToolPocketParam::PARAM_1ST_MAX_DISTANCE] * -1.0;
			double	f2st_measure_offset = p->fParam[SAutoTeachToolPocketParam::PARAM_2ST_MEASURE_OFFSET];
													// + 값을 주면, touch 시 멈추고 무한 루프 
													// - 값을 주면, touch 후 멈추고, 입력 값 만큼 접근 방향으로 이동 후 멈춤 
			PAMotion->DO_MEASURE( FALSE, 
				pa::AXIS_X, 
				-0.01, 0.001,
				(int)p->fParam[SAutoTeachToolPocketParam::PARAM_MOVESPEED_FOR_MEAS_POS],
				measure_count, 
				f1st_max_distance,
				f2st_measure_offset );
		}
		Sleep( 300 );
		step = 52400;
		break;
	case 52400:
		if( PAMotion->MotionDone( CPAAsyncComm::CMD_RND_DO_MEASURE, TRUE ) == TRUE ) {
			step = 52410;
		}
		break;
		// 측정 결과 저장 
	case 52410:
		PAMotion->GET_MEASURE_RESULT();
// 		strLog.Format( _T("result : %.5f"), CPAAsyncComm::F_TEMP_MEASURE_RESULT );
// 		writeLog_AutoCal( strLog, TRUE );
		F_MEASURE_RESULT[1][0] = CPAAsyncComm::F_TEMP_MEASURE_RESULT - (p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_DIAMETER]/2.0); 
		F_MEASURE_RESULT[1][1] = p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_P2_YPOS];	// PPAStatus->GetPAStatus()->fPosition[pa::AXIS_Y];
		strLog.Format( _T("point 2 = [%.4f, %.4f]"), F_MEASURE_RESULT[1][0], F_MEASURE_RESULT[1][1] );
		writeLog_AutoCal( strLog, TRUE );
		step = 52420;
		break;

		SEND_CMD_MDA( step, 52420, 52430, "G00 G90 G53 Z0.0" )
		MOVE_DNE_MDA( step, 52430, 52500 )

		// P3 측정 : Y축 + 방향 접근 
	case 52500:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 X%.3f Y%.3f Z0 A%.3f B%.3f",
			p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_P3_XPOS],
			p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_P3_YPOS],
			F_A_ESCAPE_POS, 	//pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_A],
			F_B_ESCAPE_POS );	// pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_B] );
		step = 52510;
		break;
		SEND_CMD_MDA( step, 52510, 52520, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 52520, 52530 )

	case 52530:
	//	sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 Z%.3f", p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_ZPOS] );
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 Z%.3f", p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_P3_ZPos] );
		step = 52540;
		break;
		SEND_CMD_MDA( step, 52540, 52550, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 52550, 52560 )

		// 측정 
	case 52560:
// 		PAMotion->DO_MEASURE( FALSE, 
// 			pa::AXIS_Y, 
// 			0.01, -0.001,
// 			(int)p->fParam[SAutoTeachToolPocketParam::PARAM_MOVESPEED_FOR_MEAS_POS],
// 			(int)p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_COUNT],
// 			(p->fParam[SAutoTeachToolPocketParam::PARAM_1ST_MAX_DISTANCE]),
// 			(p->fParam[SAutoTeachToolPocketParam::PARAM_2ST_MEASURE_OFFSET]) );
		{
			int		measure_count = (int)p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_COUNT];
			double	f1st_max_distance	= p->fParam[SAutoTeachToolPocketParam::PARAM_1ST_MAX_DISTANCE];
			double	f2st_measure_offset = p->fParam[SAutoTeachToolPocketParam::PARAM_2ST_MEASURE_OFFSET] * -1.0;
													// + 값을 주면, touch 시 멈추고 무한 루프 
													// - 값을 주면, touch 후 멈추고, 입력 값 만큼 접근 방향으로 이동 후 멈춤 
													// Y축 방향 측정의 경우, X축 방향이 Y축 측정 결과까지 이동한 후 멈춤 
			PAMotion->DO_MEASURE( FALSE, 
				pa::AXIS_Y, 
				0.01, -0.001,
				(int)p->fParam[SAutoTeachToolPocketParam::PARAM_MOVESPEED_FOR_MEAS_POS],
				measure_count, 
				f1st_max_distance,
				f2st_measure_offset );
		}
		Sleep( 300 );
		step = 52570;
		break;
	case 52570:
		if( PAMotion->MotionDone( CPAAsyncComm::CMD_RND_DO_MEASURE, TRUE ) == TRUE ) {
			step = 52580;
		}
		break;

		// 측정 결과 저장 
	case 52580:
		PAMotion->GET_MEASURE_RESULT();
// 		strLog.Format( _T("result : %.5f"), CPAAsyncComm::F_TEMP_MEASURE_RESULT );
// 		writeLog_AutoCal( strLog, TRUE );
		F_MEASURE_RESULT[2][0] = p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_P3_XPOS];	//PPAStatus->GetPAStatus()->fPosition[pa::AXIS_X];
		F_MEASURE_RESULT[2][1] = CPAAsyncComm::F_TEMP_MEASURE_RESULT + (p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_DIAMETER]/2.0); 
		strLog.Format( _T("point 3 = [%.4f, %.4f]"), F_MEASURE_RESULT[2][0], F_MEASURE_RESULT[2][1] );
		writeLog_AutoCal( strLog, TRUE );
		step = 52590;
		break;

		SEND_CMD_MDA( step, 52590, 52600, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 52600, 52610 )

		// XY-Z-AB 초기 위치로 이동
	case 52610:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 X0 Y0 Z0 A%.3f B%.3f", 
			0.0,	// PPAStatus->GetPAStatus()->fPosition[pa::AXIS_A], 
			0.0 );	// PPAStatus->GetPAStatus()->fPosition[pa::AXIS_B] );
		step = 52620;
		break;
		SEND_CMD_MDA( step, 52620, 52630, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 52630, 52700 )

		//////////////////////////////////////////////////////////////////////////
		// 결과 계산 
		//////////////////////////////////////////////////////////////////////////
	case 52700:
		{
// 			F_MEASURE_RESULT[0][0] = 41.8536;
// 			F_MEASURE_RESULT[0][1] = 30.0;
// 			F_MEASURE_RESULT[1][0] = 41.8180;
// 			F_MEASURE_RESULT[1][1] = 90;
// 			F_MEASURE_RESULT[2][0] = 12.5;
// 			F_MEASURE_RESULT[2][1] = 23.1325;

			// 기준 위치 
			hc3dutil::CVector	vtrToolPos[8];
			hc3dutil::CVector	vtrSensor;
			double fToolPocket1PosX = p->fParam[SAutoTeachToolPocketParam::PARAM_1ST_POCKET_X_DIST];
			double fToolPocket1PosY = p->fParam[SAutoTeachToolPocketParam::PARAM_1ST_POCKET_Y_DIST];
			double fToolPocketDistX = p->fParam[SAutoTeachToolPocketParam::PARAM_POCKET_X_DIST];
			double fToolPocketDistY = p->fParam[SAutoTeachToolPocketParam::PARAM_POCKET_Y_DIST];

			for( int i = 0; i<4; i++ ) {
				vtrToolPos[i+0].f_[0] = fToolPocket1PosX;
				vtrToolPos[i+0].f_[1] = fToolPocket1PosY + ( fToolPocketDistY * i );
				vtrToolPos[i+4].f_[0] = fToolPocket1PosX + ( fToolPocketDistX );
				vtrToolPos[i+4].f_[1] = fToolPocket1PosY + ( fToolPocketDistY * i );
			}
			vtrSensor.f_[0] = p->fParam[SAutoTeachToolPocketParam::PARAM_SENSOR_X_DIST];
			vtrSensor.f_[1] = p->fParam[SAutoTeachToolPocketParam::PARAM_SENSOR_Y_DIST];

			// tool pocket의 left-top 위치 저장 
			double fToolPocketLT[2] = { 0.0, 0.0 };	
			double fAngle = 0.0;

			if( getCrossPoint( F_MEASURE_RESULT[0], F_MEASURE_RESULT[1], F_MEASURE_RESULT[2], fToolPocketLT ) == TRUE ) {
				// 회전 변환을 한다 
				// 				double fdX = ( F_MEASURE_RESULT[0][1] - F_MEASURE_RESULT[1][1] );
				// 				double fdY = ( F_MEASURE_RESULT[0][0] - F_MEASURE_RESULT[1][0] );
				double fdX = ( F_MEASURE_RESULT[0][0] - F_MEASURE_RESULT[1][0] );
				double fdY = ( F_MEASURE_RESULT[0][1] - F_MEASURE_RESULT[1][1] );
				double fRadian = atan( fdX / fdY );
				fAngle  = hc3dutil::MAKE_ANGLE( fRadian );

				fAngle *= -1.0;	// 2016.07.18. 실측 결과와 달라, 측전 결과의 angle 값의 부호 반전 (테스트 해 봐야 함)
			}
			hc3dutil::CMatrix mRotateZ, mTransXY;
			hc3dutil::CMatrix::MATRIX_ROTATE_Z( &mRotateZ, fAngle );
			hc3dutil::CMatrix::MATRIX_TRANSLATE( &mTransXY, fToolPocketLT[0], fToolPocketLT[1], 0.0 );
			hc3dutil::CMatrix mat = mRotateZ;// * mTransXY;
			hc3dutil::CVector vtrOut;

			strLog.Format( _T("   => left-top point = [%.4f, %.4f]"), fToolPocketLT[0], fToolPocketLT[1] );
			writeLog_AutoCal( strLog, TRUE );
			strLog.Format( _T("   => angle = [%.4f]"), fAngle );
			writeLog_AutoCal( strLog, TRUE );

			for( int i = 0; i<8; i++ ) {
				hc3dutil::CMatrix::TRANSFORM( &vtrOut, &vtrToolPos[i], &mat );
				vtrToolPos[i] = vtrOut;
				vtrToolPos[i].f_[0] = fToolPocketLT[0] - vtrToolPos[i].f_[0];
				vtrToolPos[i].f_[1] = fToolPocketLT[1] + vtrToolPos[i].f_[1];

				strLog.Format( _T("   => tool %d = [%.4f, %.4f]"), i+1, vtrToolPos[i].f_[0], vtrToolPos[i].f_[1] );
				writeLog_AutoCal( strLog, TRUE );
			}
			hc3dutil::CMatrix::TRANSFORM( &vtrOut, &vtrSensor, &mat );
			vtrSensor = vtrOut;
			vtrSensor.f_[0] = fToolPocketLT[0] - vtrSensor.f_[0];
			vtrSensor.f_[1] = fToolPocketLT[1] - vtrSensor.f_[1];

			strLog.Format( _T("   => sensor = [%.4f, %.4f]"), vtrSensor.f_[0], vtrSensor.f_[1] );
			writeLog_AutoCal( strLog, TRUE );

			//////////////////////////////////////////////////////////////////////////
			// 데이터 저장 및 다운로드. 디버깅 후 주석문 푼다  
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL1][pa::AXIS_X] = vtrToolPos[0].f_[0];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL1][pa::AXIS_Y] = vtrToolPos[0].f_[1];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL2][pa::AXIS_X] = vtrToolPos[1].f_[0];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL2][pa::AXIS_Y] = vtrToolPos[1].f_[1];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL3][pa::AXIS_X] = vtrToolPos[2].f_[0];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL3][pa::AXIS_Y] = vtrToolPos[2].f_[1];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL4][pa::AXIS_X] = vtrToolPos[3].f_[0];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL4][pa::AXIS_Y] = vtrToolPos[3].f_[1];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL5][pa::AXIS_X] = vtrToolPos[4].f_[0];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL5][pa::AXIS_Y] = vtrToolPos[4].f_[1];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL6][pa::AXIS_X] = vtrToolPos[5].f_[0];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL6][pa::AXIS_Y] = vtrToolPos[5].f_[1];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL7][pa::AXIS_X] = vtrToolPos[6].f_[0];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL7][pa::AXIS_Y] = vtrToolPos[6].f_[1];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL8][pa::AXIS_X] = vtrToolPos[7].f_[0];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL8][pa::AXIS_Y] = vtrToolPos[7].f_[1];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_SENSING_UP][pa::AXIS_X] = vtrSensor.f_[0];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_SENSING_UP][pa::AXIS_Y] = vtrSensor.f_[1];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_SENSING_DN][pa::AXIS_X] = vtrSensor.f_[0];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_SENSING_DN][pa::AXIS_Y] = vtrSensor.f_[1];

			/*
			enum EN_TEACHING_POINT 
			{
			TEACHING_POINT_TOOL1 = 0,		// point no. 1
			TEACHING_POINT_TOOL2,			// point no. 2
			TEACHING_POINT_TOOL3,			// point no. 3
			TEACHING_POINT_TOOL4,			// point no. 4
			TEACHING_POINT_TOOL5,			// point no. 5
			TEACHING_POINT_TOOL6,			// point no. 6
			TEACHING_POINT_TOOL7,			// point no. 7
			TEACHING_POINT_TOOL8,			// point no. 8
			TEACHING_POINT_READYPOS,		// point no. 9

			TEACHING_POINT_BLOCK_LOADER,	// point no. 10	=> autoloader 작업 영역. 추가  
			TEACHING_POINT_BLOCK_WORK,		// point no. 11

			TEACHING_POINT_SENSING_UP,		// point no. 19
			TEACHING_POINT_SENSING_DN,		// point no. 20

			TEACHING_POINT_NUM
			};
			*/
			// tp_no를 사용하는 것이 최신 코드 
		//	int tp_no[20] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 19, 20 };
			int tp_no[20] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 19, 20};
			for( int i = 0; i<pa::TEACHING_POINT_NUM; i++ ) 
			{
				pa::PAMotion->WTCP( i, (pa::EN_TEACHING_POINT)tp_no[i], pa::PConfig->pConfig_->fTeachingPoint[i] );
			}
			// 아래 코드가 autoloader 테스트에 사용했던 코드 
// 			for( int i = 0; i<pa::TEACHING_POINT_NUM; i++ ) 
// 			{
// 				pa::PAMotion->WTCP( i, 
// 					(pa::EN_TEACHING_POINT)pa::N_TEACHING_POINT_NO[i],
// 					pa::PConfig->pConfig_->fTeachingPoint[i] );
// 			}
			//////////////////////////////////////////////////////////////////////////
		}
		step = 52800;
		break;

	case 52800:
		strLog.Format( _T("stop. auto teaching for tool teaching") );
		writeLog_AutoCal( strLog, FALSE );

		changeRunMode( RUNMODE_STOP, TRUE );
		step = 0;
		break;
	}
}

void pa::CPThread::doAutoTeaching_ToolPocket12()
{
	static double	F_MEASURE_RESULT[3][2];
	static int		TOOL_NO = 0;
	static double	F_A_ESCAPE_POS = -10.0;	//
	static double	F_B_ESCAPE_POS = 0.0;	//
	int&	step = nStep_[RUNMODE_RUN];
	int		ntemp= 0;
	CString strLog;

	pa::SAutoTeachToolPocketParam* p = (pa::SAutoTeachToolPocketParam*)(PPAStatus->GetAutoTeachToolPocketParam());

	switch( step )
	{
	case 52000:
		strLog.Format( _T("start. auto teaching for tool pocket") );
		writeLog_AutoCal( strLog, FALSE );

		F_MEASURE_RESULT[0][0] = F_MEASURE_RESULT[0][1] = 0.0;
		F_MEASURE_RESULT[1][0] = F_MEASURE_RESULT[1][1] = 0.0;
		F_MEASURE_RESULT[2][0] = F_MEASURE_RESULT[2][1] = 0.0;
		pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable = 0;
		TOOL_NO = 0;
		step = 52010;
		break;

		//////////////////////////////////////////////////////////////////////////
		// 통전용 툴을 잡는다 
	case 52010:
		TOOL_NO = p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_NO];
		if( TOOL_NO != 0 ) 
		{
			if( TOOL_NO == pa::PPAStatus->GetPAStatus()->nCurrentToolNo ) {
			//	step = 52050; // 툴을 가지고 있음 
				step = 52040;	
			} else {
				step = 52020; // 툴을 바꾼다 
			}
		}
		else 
		{
			// 툴 번호가 0이면, 툴 잡는 동작을 하지 않는다 
			step = 52050;	// 툴을 가지고 있음 
		}
		break;
	case 52020:
		doAutoCal_Prepare( TRUE, TOOL_NO );
		step = 52030;
		break;
	case 52030:
		if( doAutoCal_Prepare( FALSE, TOOL_NO ) == TRUE ) {
		//	step = 52050;
			step = 52040;
		}
		break;

		//////////////////////////////////////////////////////////////////////////
		// 2017.08.22. Tool 번호가 같을 경우, 길이 보정 플래그를 확인 한다 
	case 52040:
		if( TOOL_NO != 0 && pa::PPAStatus->GetPAStatus()->nToolLengthUpdateFlag == 0 ) {
			step = 52042;
		} else {
			step = 52050;
		}
		break;
		SEND_CMD_MDA( step, 52042, 52044, "M207" )
		MOVE_DNE_MDA( step, 52044, 52050 )

		//////////////////////////////////////////////////////////////////////////
		// 케이블 연결 메시지 박스를 띄운다
		//////////////////////////////////////////////////////////////////////////
	case 52050:
		step = 52051;
		break;
// 		{
// 			CAutoCalDlg::SHOW_DLG();
// 			int sel = CAutoCalDlg::WAIT_FOR_SELECT();
// 			CAutoCalDlg::HIDE_DLG();
// 			if( sel == IDOK ) {
// 				pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable = 1;	// 계속 진행 
// 			} else {
// 				pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable = 2;	// 측정 멈춤 
// 			}
// 		}
// 		step = 52060;
// 		break;

	case 52051:
		CAutoCalDlg::SHOW_DLG();
		step = 52052;
		break;
	case 52052:
		{
			int sel = CAutoCalDlg::WAIT_FOR_SELECT2();
			if (sel == -1) break;
			else {
				if (sel == IDOK) {
					pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable = 1;
				}
				else {
					pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable = 2;
				}
				CAutoCalDlg::HIDE_DLG();
				step = 52053;
			}
		}
		break;
	case 52053:
		step = 52060;
		break;

		// 통전 케이블 연결을 기다린다 
	case 52060:
		if( pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable != 0 ) {
			if( pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable == 1 ) {
				step = 52070;	// 작업 진행 
			} else {
				step = 52800;	// 작업 취소 
			}
		}
		break;

		// ATC Door를 연다 
	case 52070:
		pa::PAMotion->ATCDoor( CPAMotion::OPEN );	// Blocking 됨 
		Sleep( 300 );
		step = 52080;
		break;

	case 52080:
		step = 52100;
//		step = 52420;	// Y축만 테스트 
		break;

		//////////////////////////////////////////////////////////////////////////
		// 측정 시작
		//////////////////////////////////////////////////////////////////////////
		// Z Up
	case 52100:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 X%.3f Y%.3f Z0 A%.3f B%.3f",
			pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_X],
			pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_Y],
			pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_A],
			pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_B] );
		step = 52110;
		break;
		SEND_CMD_MDA( step, 52110, 52120, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 52120, 52130 )

		// P1 측정 : X축 - 방향 접근 
	case 52130:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 X%.3f Y%.3f Z0 A%.3f B%.3f",
			p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_P1_XPOS],
			p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_P1_YPOS],
			F_A_ESCAPE_POS,		//pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_A],
			F_B_ESCAPE_POS );	//pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_B] );
		step = 52140;
		break;
		SEND_CMD_MDA( step, 52140, 52150, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 52150, 52160 )

	case 52160:
	//	sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 Z%.3f", p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_ZPOS] );
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 Z%.3f", p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_P1_ZPos] );
		step = 52170;
		break;
		SEND_CMD_MDA( step, 52170, 52180, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 52180, 52190 )

		// 측정 
	case 52190:
		{
			int		measure_count = (int)p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_COUNT];
			double	f1st_max_distance	= p->fParam[SAutoTeachToolPocketParam::PARAM_1ST_MAX_DISTANCE] * -1.0;
			double	f2st_measure_offset = p->fParam[SAutoTeachToolPocketParam::PARAM_2ST_MEASURE_OFFSET];
													// + 값을 주면, touch 시 멈추고 무한 루프 
													// - 값을 주면, touch 후 멈추고, 입력 값 만큼 접근 방향으로 이동 후 멈춤 
			PAMotion->DO_MEASURE( FALSE, 
				pa::AXIS_X, 
				-0.01, 0.001,
				(int)p->fParam[SAutoTeachToolPocketParam::PARAM_MOVESPEED_FOR_MEAS_POS],
				measure_count, 
				f1st_max_distance,
				f2st_measure_offset );
		}
		Sleep( 300 );
		step = 52200;
		break;
	case 52200:
		if( PAMotion->MotionDone( CPAAsyncComm::CMD_RND_DO_MEASURE, TRUE ) == TRUE ) {
			step = 52210;
		}
		break;
		// 측정 결과 저장 
	case 52210:
		PAMotion->GET_MEASURE_RESULT();
// 		strLog.Format( _T("result : %.5f"), CPAAsyncComm::F_TEMP_MEASURE_RESULT );
// 		writeLog_AutoCal( strLog, TRUE );
		F_MEASURE_RESULT[0][0] = CPAAsyncComm::F_TEMP_MEASURE_RESULT;
		F_MEASURE_RESULT[0][1] = p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_P1_YPOS];	//		PPAStatus->GetPAStatus()->fPosition[pa::AXIS_Y];
		strLog.Format( _T("point 1 = [%.4f, %.4f]"), F_MEASURE_RESULT[0][0], F_MEASURE_RESULT[0][1] );
		writeLog_AutoCal( strLog, TRUE );
		step = 52220;
		break;
		
		// Z Up
		SEND_CMD_MDA( step, 52220, 52230, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 52230, 52300 )

	case 52300:
		step = 52330;
		break;

		// P2 측정 : X축 - 방향 접근 
	case 52330:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 X%.3f Y%.3f Z0.0 A%.3f B%.3f",
			p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_P2_XPOS], 
			p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_P2_YPOS], 
			F_A_ESCAPE_POS,		//pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_A],
			F_B_ESCAPE_POS );	//pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_B] );
		step = 52340;
		break;
		SEND_CMD_MDA( step, 52340, 52350, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 52350, 52360 )

	case 52360:
	//	sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 Z%.3f", p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_ZPOS] );
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 Z%.3f", p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_P2_ZPos] );
		step = 52370;
		break;
		SEND_CMD_MDA( step, 52370, 52380, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 52380, 52390 )

		// 측정 
	case 52390:
// 		PAMotion->DO_MEASURE( FALSE, 
// 			pa::AXIS_X, 
// 			-0.01, 0.001,
// 			(int)p->fParam[SAutoTeachToolPocketParam::PARAM_MOVESPEED_FOR_MEAS_POS],
// 			(int)p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_COUNT],
// 			(p->fParam[SAutoTeachToolPocketParam::PARAM_1ST_MAX_DISTANCE]),
// 			(p->fParam[SAutoTeachToolPocketParam::PARAM_2ST_MEASURE_OFFSET]) );
		{
			int		measure_count = (int)p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_COUNT];
			double	f1st_max_distance	= p->fParam[SAutoTeachToolPocketParam::PARAM_1ST_MAX_DISTANCE] * -1.0;
			double	f2st_measure_offset = p->fParam[SAutoTeachToolPocketParam::PARAM_2ST_MEASURE_OFFSET];
													// + 값을 주면, touch 시 멈추고 무한 루프 
													// - 값을 주면, touch 후 멈추고, 입력 값 만큼 접근 방향으로 이동 후 멈춤 
			PAMotion->DO_MEASURE( FALSE, 
				pa::AXIS_X, 
				-0.01, 0.001,
				(int)p->fParam[SAutoTeachToolPocketParam::PARAM_MOVESPEED_FOR_MEAS_POS],
				measure_count, 
				f1st_max_distance,
				f2st_measure_offset );
		}
		Sleep( 300 );
		step = 52400;
		break;
	case 52400:
		if( PAMotion->MotionDone( CPAAsyncComm::CMD_RND_DO_MEASURE, TRUE ) == TRUE ) {
			step = 52410;
		}
		break;
		// 측정 결과 저장 
	case 52410:
		PAMotion->GET_MEASURE_RESULT();
// 		strLog.Format( _T("result : %.5f"), CPAAsyncComm::F_TEMP_MEASURE_RESULT );
// 		writeLog_AutoCal( strLog, TRUE );
		F_MEASURE_RESULT[1][0] = CPAAsyncComm::F_TEMP_MEASURE_RESULT;
		F_MEASURE_RESULT[1][1] = p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_P2_YPOS];
		strLog.Format( _T("point 2 = [%.4f, %.4f]"), F_MEASURE_RESULT[1][0], F_MEASURE_RESULT[1][1] );
		writeLog_AutoCal( strLog, TRUE );
		step = 52420;
		break;

		SEND_CMD_MDA( step, 52420, 52430, "G00 G90 G53 Z0.0" )
		MOVE_DNE_MDA( step, 52430, 52500 )

		// P3 측정 : Y축 + 방향 접근 
	case 52500:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 X%.3f Y%.3f Z0 A%.3f B%.3f",
			p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_P3_XPOS],
			p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_P3_YPOS],
			F_A_ESCAPE_POS, 	//pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_A],
			F_B_ESCAPE_POS );	// pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_B] );
		step = 52510;
		break;
		SEND_CMD_MDA( step, 52510, 52520, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 52520, 52530 )

	case 52530:
	//	sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 Z%.3f", p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_ZPOS] );
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 Z%.3f", p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_P3_ZPos] );
		step = 52540;
		break;
		SEND_CMD_MDA( step, 52540, 52550, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 52550, 52560 )

		// 측정 
	case 52560:
// 		PAMotion->DO_MEASURE( FALSE, 
// 			pa::AXIS_Y, 
// 			0.01, -0.001,
// 			(int)p->fParam[SAutoTeachToolPocketParam::PARAM_MOVESPEED_FOR_MEAS_POS],
// 			(int)p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_COUNT],
// 			(p->fParam[SAutoTeachToolPocketParam::PARAM_1ST_MAX_DISTANCE]),
// 			(p->fParam[SAutoTeachToolPocketParam::PARAM_2ST_MEASURE_OFFSET]) );
		{
			int		measure_count = (int)p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_COUNT];
			double	f1st_max_distance	= p->fParam[SAutoTeachToolPocketParam::PARAM_1ST_MAX_DISTANCE];
			double	f2st_measure_offset = p->fParam[SAutoTeachToolPocketParam::PARAM_2ST_MEASURE_OFFSET] * -1.0;
													// + 값을 주면, touch 시 멈추고 무한 루프 
													// - 값을 주면, touch 후 멈추고, 입력 값 만큼 접근 방향으로 이동 후 멈춤 
													// Y축 방향 측정의 경우, X축 방향이 Y축 측정 결과까지 이동한 후 멈춤 
			PAMotion->DO_MEASURE( FALSE, 
				pa::AXIS_Y, 
				-0.01, 0.001,
				(int)p->fParam[SAutoTeachToolPocketParam::PARAM_MOVESPEED_FOR_MEAS_POS],
				measure_count, 
				f1st_max_distance * -1.0,
				f2st_measure_offset * -1.0 );
		}
		Sleep( 300 );
		step = 52570;
		break;
	case 52570:
		if( PAMotion->MotionDone( CPAAsyncComm::CMD_RND_DO_MEASURE, TRUE ) == TRUE ) {
			step = 52580;
		}
		break;

		// 측정 결과 저장 
	case 52580:
		PAMotion->GET_MEASURE_RESULT();
// 		strLog.Format( _T("result : %.5f"), CPAAsyncComm::F_TEMP_MEASURE_RESULT );
// 		writeLog_AutoCal( strLog, TRUE );
		F_MEASURE_RESULT[2][0] = p->fParam[SAutoTeachToolPocketParam::PARAM_MEASURE_P3_XPOS];
		F_MEASURE_RESULT[2][1] = CPAAsyncComm::F_TEMP_MEASURE_RESULT;
		strLog.Format( _T("point 3 = [%.4f, %.4f]"), F_MEASURE_RESULT[2][0], F_MEASURE_RESULT[2][1] );
		writeLog_AutoCal( strLog, TRUE );
		step = 52590;
		break;

		SEND_CMD_MDA( step, 52590, 52600, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 52600, 52610 )

		// XY-Z-AB 초기 위치로 이동
	case 52610:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 X0 Y0 Z0 A%.3f B%.3f", 
			0.0,	// PPAStatus->GetPAStatus()->fPosition[pa::AXIS_A], 
			0.0 );	// PPAStatus->GetPAStatus()->fPosition[pa::AXIS_B] );
		step = 52620;
		break;
		SEND_CMD_MDA( step, 52620, 52630, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 52630, 52700 )

		//////////////////////////////////////////////////////////////////////////
		// 결과 계산 
		//////////////////////////////////////////////////////////////////////////
	case 52700:
		{
			double x1 = F_MEASURE_RESULT[0][0];
			double y1 = F_MEASURE_RESULT[0][1];
			double x2 = F_MEASURE_RESULT[1][0];
			double y2 = F_MEASURE_RESULT[1][1];
			double x3 = F_MEASURE_RESULT[2][0];
			double y3 = F_MEASURE_RESULT[2][1];

			double p1, q1, p2, q2, p3, q3, p4, q4;
			double ToolPoint[12][2];
			double SensorPoint[2];

			// 틀어진 각도 구하기
			double fdX = x2 - x1;
			double fdY = y2 - y1;

			double fRadian = atan( fdX / fdY );
			double fcos = cos(fRadian);
			double fsin = sin(fRadian);

			if (pa::PConfig->pConfig_->nToolPocket_Shape == 0)
			{
				// 찍힌 점의 위치 구하기
				p1 = x1 - ( p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_DIAMETER] / 2 ) * fcos;
				q1 = y1 + ( p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_DIAMETER] / 2 ) * fsin;

				p2 = x2 - ( p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_DIAMETER] / 2 ) * fcos;
				q2 = y2 + ( p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_DIAMETER] / 2 ) * fsin;

				p3 = x3 - ( p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_DIAMETER] / 2 ) * fsin;
				q3 = y3 + ( p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_DIAMETER] / 2 ) * fcos;

				// 기준점 좌표 구하기
				p4 = ((q2 - q1)*(p1*q2 - p2*q1) + p3*(p2 - p1)*(p2 - p1) + q3*(p2 - p1)*(q2 - q1)) / ((p2 - p1)*(p2 - p1) + (q2 - q1)*(q2 - q1));
				q4 = ((p2 - p1)*(p2*q1 - p1*q2) + q3*(q2 - q1)*(q2 - q1) + p3*(p2 - p1)*(q2 - q1)) / ((p2 - p1)*(p2 - p1) + (q2 - q1)*(q2 - q1));

				// 툴 포켓 좌표 구하기
				double a = p->fParam[SAutoTeachToolPocketParam::PARAM_1ST_POCKET_X_DIST];
				double b = p->fParam[SAutoTeachToolPocketParam::PARAM_1ST_POCKET_Y_DIST];
				double m = p->fParam[SAutoTeachToolPocketParam::PARAM_POCKET_X_DIST];
				double n = p->fParam[SAutoTeachToolPocketParam::PARAM_POCKET_Y_DIST];

				ToolPoint[0][0] = p4 + (-a+m) * fcos + (-b-n) * fsin;
				ToolPoint[0][1] = q4 - (-a+m) * fsin + (-b-n) * fcos;

				ToolPoint[1][0] = p4 + (-a) * fcos + (-b) * fsin;
				ToolPoint[1][1] = q4 - (-a) * fsin + (-b) * fcos;

				ToolPoint[2][0] = p4 + (-a) * fcos + (-b+n) * fsin;
				ToolPoint[2][1] = q4 - (-a) * fsin + (-b+n) * fcos;

				ToolPoint[3][0] = p4 + (-a) * fcos + (-b+2*n) * fsin;
				ToolPoint[3][1] = q4 - (-a) * fsin + (-b+2*n) * fcos;

				ToolPoint[4][0] = p4 + (-a) * fcos + (-b+3*n) * fsin;
				ToolPoint[4][1] = q4 - (-a) * fsin + (-b+3*n) * fcos;

				ToolPoint[5][0] = p4 + (-a) * fcos + (-b+4*n) * fsin;
				ToolPoint[5][1] = q4 - (-a) * fsin + (-b+4*n) * fcos;

				ToolPoint[6][0] = p4 + (-a-m) * fcos + (-b-n) * fsin;
				ToolPoint[6][1] = q4 - (-a-m) * fsin + (-b-n) * fcos;

				ToolPoint[7][0] = p4 + (-a-m) * fcos + (-b) * fsin;
				ToolPoint[7][1] = q4 - (-a-m) * fsin + (-b) * fcos;

				ToolPoint[8][0] = p4 + (-a-m) * fcos + (-b+n) * fsin;
				ToolPoint[8][1] = q4 - (-a-m) * fsin + (-b+n) * fcos;

				ToolPoint[9][0] = p4 + (-a-m) * fcos + (-b+2*n) * fsin;
				ToolPoint[9][1] = q4 - (-a-m) * fsin + (-b+2*n) * fcos;

				ToolPoint[10][0] = p4 + (-a-m) * fcos + (-b+3*n) * fsin;
				ToolPoint[10][1] = q4 - (-a-m) * fsin + (-b+3*n) * fcos;

				ToolPoint[11][0] = p4 + (-a-m) * fcos + (-b+4*n) * fsin;
				ToolPoint[11][1] = q4 - (-a-m) * fsin + (-b+4*n) * fcos;

				SensorPoint[0] = p4 + (-a) * fcos + (-b-n) * fsin;
				SensorPoint[1] = q4 - (-a) * fsin + (-b-n) * fcos;
			}

			else
			{
				// 찍힌 점의 위치 구하기
				p1 = x1 - ( p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_DIAMETER] / 2 ) * fcos;
				q1 = y1 + ( p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_DIAMETER] / 2 ) * fsin;

				p2 = x2 - ( p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_DIAMETER] / 2 ) * fcos;
				q2 = y2 + ( p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_DIAMETER] / 2 ) * fsin;

				p3 = x3 - ( p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_DIAMETER] / 2 ) * fsin;
				q3 = y3 - ( p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_DIAMETER] / 2 ) * fcos;

				// 기준점 좌표 구하기
				p4 = ((q2 - q1)*(p1*q2 - p2*q1) + p3*(p2 - p1)*(p2 - p1) + q3*(p2 - p1)*(q2 - q1)) / ((p2 - p1)*(p2 - p1) + (q2 - q1)*(q2 - q1));
				q4 = ((p2 - p1)*(p2*q1 - p1*q2) + q3*(q2 - q1)*(q2 - q1) + p3*(p2 - p1)*(q2 - q1)) / ((p2 - p1)*(p2 - p1) + (q2 - q1)*(q2 - q1));

				// 툴 포켓 좌표 구하기
				double a = p->fParam[SAutoTeachToolPocketParam::PARAM_1ST_POCKET_X_DIST];
				double b = p->fParam[SAutoTeachToolPocketParam::PARAM_1ST_POCKET_Y_DIST];
				double m = p->fParam[SAutoTeachToolPocketParam::PARAM_POCKET_X_DIST];
				double n = p->fParam[SAutoTeachToolPocketParam::PARAM_POCKET_Y_DIST];
				double c = p->fParam[SAutoTeachToolPocketParam::PARAM_SENSOR_X_DIST];
				double d = p->fParam[SAutoTeachToolPocketParam::PARAM_SENSOR_Y_DIST];

				ToolPoint[0][0] = p4 + (-a) * fcos + (-b) * fsin;
				ToolPoint[0][1] = q4 - (-a) * fsin + (-b) * fcos;

				ToolPoint[1][0] = p4 + (-a) * fcos + (-b+n) * fsin;
				ToolPoint[1][1] = q4 - (-a) * fsin + (-b+n) * fcos;

				ToolPoint[2][0] = p4 + (-a) * fcos + (-b+2*n) * fsin;
				ToolPoint[2][1] = q4 - (-a) * fsin + (-b+2*n) * fcos;

				ToolPoint[3][0] = p4 + (-a) * fcos + (-b+3*n) * fsin;
				ToolPoint[3][1] = q4 - (-a) * fsin + (-b+3*n) * fcos;

				ToolPoint[4][0] = p4 + (-a) * fcos + (-b+4*n) * fsin;
				ToolPoint[4][1] = q4 - (-a) * fsin + (-b+4*n) * fcos;

				ToolPoint[5][0] = p4 + (-a) * fcos + (-b+5*n) * fsin;
				ToolPoint[5][1] = q4 - (-a) * fsin + (-b+5*n) * fcos;

				ToolPoint[6][0] = p4 + (-a-m) * fcos + (-b) * fsin;
				ToolPoint[6][1] = q4 - (-a-m) * fsin + (-b) * fcos;

				ToolPoint[7][0] = p4 + (-a-m) * fcos + (-b+n) * fsin;
				ToolPoint[7][1] = q4 - (-a-m) * fsin + (-b+n) * fcos;

				ToolPoint[8][0] = p4 + (-a-m) * fcos + (-b+2*n) * fsin;
				ToolPoint[8][1] = q4 - (-a-m) * fsin + (-b+2*n) * fcos;

				ToolPoint[9][0] = p4 + (-a-m) * fcos + (-b+3*n) * fsin;
				ToolPoint[9][1] = q4 - (-a-m) * fsin + (-b+3*n) * fcos;

				ToolPoint[10][0] = p4 + (-a-m) * fcos + (-b+4*n) * fsin;
				ToolPoint[10][1] = q4 - (-a-m) * fsin + (-b+4*n) * fcos;

				ToolPoint[11][0] = p4 + (-a-m) * fcos + (-b+5*n) * fsin;
				ToolPoint[11][1] = q4 - (-a-m) * fsin + (-b+5*n) * fcos;

				SensorPoint[0] = p4 + (c) * fcos + (-d) * fsin;
				SensorPoint[1] = q4 - (c) * fsin + (-d) * fcos;
			}

			//////////////////////////////////////////////////////////////////////////
			// 데이터 저장 및 다운로드. 디버깅 후 주석문 푼다  
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL1][pa::AXIS_X] = ToolPoint[0][0];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL1][pa::AXIS_Y] = ToolPoint[0][1];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL2][pa::AXIS_X] = ToolPoint[1][0];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL2][pa::AXIS_Y] = ToolPoint[1][1];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL3][pa::AXIS_X] = ToolPoint[2][0];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL3][pa::AXIS_Y] = ToolPoint[2][1];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL4][pa::AXIS_X] = ToolPoint[3][0];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL4][pa::AXIS_Y] = ToolPoint[3][1];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL5][pa::AXIS_X] = ToolPoint[4][0];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL5][pa::AXIS_Y] = ToolPoint[4][1];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL6][pa::AXIS_X] = ToolPoint[5][0];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL6][pa::AXIS_Y] = ToolPoint[5][1];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL7][pa::AXIS_X] = ToolPoint[6][0];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL7][pa::AXIS_Y] = ToolPoint[6][1];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL8][pa::AXIS_X] = ToolPoint[7][0];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL8][pa::AXIS_Y] = ToolPoint[7][1];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL9][pa::AXIS_X] = ToolPoint[8][0];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL9][pa::AXIS_Y] = ToolPoint[8][1];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL10][pa::AXIS_X] = ToolPoint[9][0];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL10][pa::AXIS_Y] = ToolPoint[9][1];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL11][pa::AXIS_X] = ToolPoint[10][0];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL11][pa::AXIS_Y] = ToolPoint[10][1];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL12][pa::AXIS_X] = ToolPoint[11][0];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL12][pa::AXIS_Y] = ToolPoint[11][1];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_SENSING_UP][pa::AXIS_X] = SensorPoint[0];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_SENSING_UP][pa::AXIS_Y] = SensorPoint[1];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_SENSING_DN][pa::AXIS_X] = SensorPoint[0];
			pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_SENSING_DN][pa::AXIS_Y] = SensorPoint[1];

			// tp_no를 사용하는 것이 최신 코드 
		//	int tp_no[20] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 19, 20 };
			int tp_no[20] = { 1, 2, 3, 4, 5, 6, 7, 8, 29, 30, 31, 32, 9, 10, 11, 12, 19, 20};
			for( int i = 0; i<pa::TEACHING_POINT_NUM; i++ ) 
			{
				pa::PAMotion->WTCP( i, (pa::EN_TEACHING_POINT)tp_no[i], pa::PConfig->pConfig_->fTeachingPoint[i] );
			}
			//////////////////////////////////////////////////////////////////////////
		}
		step = 52800;
		break;

	case 52800:
		strLog.Format( _T("stop. auto teaching for tool teaching") );
		writeLog_AutoCal( strLog, FALSE );

		changeRunMode( RUNMODE_STOP, TRUE );
		step = 0;
		break;
	}
}

BOOL pa::CPThread::getCrossPoint( double A1[2], double A2[2], double B1[2], double Ret[2] )
{
	double B2[2] = { 0.0, 0.0 };
	double m = ( A1[0] - A2[0] ) / ( A1[1] - A2[1] );
	double dx= 10.0;

	B2[0] = B1[0] + dx;
	B2[1] = m * ( B1[0] + dx ) + ( B1[1] - m * B1[0] );

	//////////////////////////////////////////////////////////////////////////

	double t;
	double s;
	double under = (B2[1] - B1[1]) * (A2[0] - A1[0]) - (B2[0] - B1[0]) * (A2[1] - A1[1]);

	if( under == 0.0 ) return FALSE;

	double _t = (B2[0] - B1[0]) * (A1[1] - B1[1]) - (B2[1] - B1[1]) * (A1[0] - B1[0]);
	double _s = (A2[0] - A1[0]) * (A1[1] - B1[1]) - (A2[1] - A1[1]) * (A1[0] - B1[0]);

	t = _t / under;
	s = _s / under;

	// 두선분일 경우, 아래 조건을 포함한다 
	// 직선이기 때문에 아래 조건을 포함하지 않는다 
	// 	if( t<0.0 || t>0.0 || s<0.0 || s>1.0 ) return false;
	if( _t==0.0 && _s==0.0 ) return FALSE;

	Ret[0] = A1[0] + t * (A2[0] - A1[0]);
	Ret[1] = A1[1] + t * (A2[1] - A1[1]);

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////
// 56000 < step < 58000 
void pa::CPThread::doAutoTeaching_MultiOrigin()
{
	static int TOOL_NO = 0;
	static int NUM_OBJECT = 0;
	static int CUR_OBJECT = 0;

	int&	step = nStep_[RUNMODE_RUN];
	int		ntemp=  0;
	CString strLog;

	//////////////////////////////////////////////////////////////////////////
// 	static int PREV_STEP_NO = -1;
// 	if( PREV_STEP_NO != step ) {
// 		PREV_STEP_NO = step;
// 		CString strLog;
// 		strLog.Format( _T("doAutoTeaching_MultiOrigin step = %d"), step );
// 		writeLog_ErrMsg( strLog );
// 	}
	//////////////////////////////////////////////////////////////////////////

	pa::SAutoTeachMultiOrgParam* p = pa::PPAStatus->GetAutoTeachMultiIOrgParam();

	switch( step )
	{
	case 56000:
		strLog.Format( _T("start. auto teaching for multi origin") );
		writeLog_AutoCal( strLog, FALSE );

		NUM_OBJECT = pa::PPAStatus->GetThreadState()->nAutoTeach_MultiOrigin_NumRoundBar;
		CUR_OBJECT = 0;
		TOOL_NO = 0;
		pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable = 0;
		//////////////////////////////////////////////////////////////////////////
		// upload g54 coordinate offset
// 		for( int i = 0; i<pa::COORD_NUM; i++ ) {
// 			pa::PAMotion->RCFG( (pa::EN_COORDINATE)i );
// 			Sleep( 10 );
// 		}
		//////////////////////////////////////////////////////////////////////////
		step = 56010;
		break;

		//////////////////////////////////////////////////////////////////////////
		// 통전용 툴을 잡는다 
		//////////////////////////////////////////////////////////////////////////
	case 56010:
		TOOL_NO = (int)p->fParam[pa::SAutoTeachMultiOrgParam::PARAM_TOOL_NO];
		if( TOOL_NO == pa::PPAStatus->GetPAStatus()->nCurrentToolNo ) {
			step = 56040;	//
		} else {
			step = 56020;	// 툴을 바꾼다 
		}
		break;
	case 56020:
		doAutoCal_Prepare( TRUE, TOOL_NO );
		step = 56030;
		break;
	case 56030:
		if( doAutoCal_Prepare( FALSE, TOOL_NO ) == TRUE ) {
		//	step = 56100;
			step = 56050;
		} 
		break;

		//////////////////////////////////////////////////////////////////////////
		// 2017.08.22. Tool 번호가 같을 경우, 길이 보정 플래그를 확인 한다 
	case 56040:
		if( pa::PPAStatus->GetPAStatus()->nToolLengthUpdateFlag == 0 ) {
			step = 56042;
		} else {
			step = 56050;
		}
		break;
		SEND_CMD_MDA( step, 56042, 56044, "M207" )
		MOVE_DNE_MDA( step, 56044, 56050 )

		//////////////////////////////////////////////////////////////////////////
		// upload coordinate offset 
	case 56050:
		for( int i = 0; i<pa::COORD_NUM; i++ )
		{
			pa::PAMotion->RCFG( (pa::EN_COORDINATE)i );
			Sleep( 100 );
		}
		step = 56100;
		break;
		//////////////////////////////////////////////////////////////////////////

		//////////////////////////////////////////////////////////////////////////
		// 대기 위치로 이동 - G54 원점 
		//////////////////////////////////////////////////////////////////////////

		SEND_CMD_MDA( step, 56100, 56110, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 56110, 56120 )

	case 56120:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 X0 Y0 A0 B0" );
		step = 56130;
		break;

		SEND_CMD_MDA( step, 56130, 56140, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 56140, 56200 )

		//////////////////////////////////////////////////////////////////////////
		// 케이블 연결 메시지 박스를 띄운다 
		//////////////////////////////////////////////////////////////////////////
	case 56200:
		step = 56201;
		break;
// 		{
// #ifdef _WRITE_LOG_PA_COMMAND_
// 			pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable = 1;
// #else 
// 			CAutoCalDlg::SHOW_DLG();
// 			int sel = CAutoCalDlg::WAIT_FOR_SELECT();
// 			CAutoCalDlg::HIDE_DLG();
// 			if( sel == IDOK ) {
// 				pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable = 1;	// 계속 진행 
// 			} else {
// 				pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable = 2;	// 측정 멈춤 
// 			}
// #endif 
// 		}
// 		step = 56210;
// 		break;

	case 56201:
		CAutoCalDlg::SHOW_DLG();
		step = 56202;
		break;
	case 56202:
		{
			int sel = CAutoCalDlg::WAIT_FOR_SELECT2();
			if (sel == -1) break;
			else {
				if (sel == IDOK) {
					pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable = 1;
				}
				else {
					pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable = 2;
				}
				CAutoCalDlg::HIDE_DLG();
				step = 56203;
			}
		}
		break;
	case 56203:
		step = 56210;
		break;

		// 통전 케이블 연결을 기다린다 
	case 56210:
		if( pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable != 0 ) {
			if( pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable == 1 ) {
				step = 56300;	// 작업 진행 
			} else {
				step = 56900;	// 작업 취소 
			}
		}
		break;

		//////////////////////////////////////////////////////////////////////////
		// 측정 시작 
		//////////////////////////////////////////////////////////////////////////
	case 56300:
		if( CUR_OBJECT >= NUM_OBJECT ) {
			step = 56900;	// 종료 
		} else {
			step = 56400;
		}
		break;

	case 56400:
		if( pa::PPAStatus->GetThreadState()->nAutoTeach_MultiOrigin_Sel_RoundBar[CUR_OBJECT] != 0 ) {
			step = 56500;
		} else {
			step = 56600;
		}
		break;

	case 56500:
// 		strLog.Format( _T("start measure : coordinate(%d) - object(%d)"), pa::PPAStatus->GetThreadState()->nAutoTeach_MultiOrigin_CoordinateNo+1, CUR_OBJECT+1 );
// 		writeLog_AutoCal( strLog, FALSE );
// 		measure_RoundBar( TRUE, pa::PPAStatus->GetThreadState()->nAutoTeach_MultiOrigin_CoordinateNo, CUR_OBJECT );
		strLog.Format( _T("start measure : coord_index(%d) - coordinate(%d) - object(%d)"),
			pa::PPAStatus->GetThreadState()->nAutoTeach_MultiOrigin_CoordIndex+1, 
			pa::PPAStatus->GetThreadState()->nAutoTeach_MultiOrigin_CoordinateNo, 
			CUR_OBJECT+1 );
		writeLog_AutoCal( strLog, FALSE );
		measure_RoundBar( 
			TRUE, 
			pa::PPAStatus->GetThreadState()->nAutoTeach_MultiOrigin_CoordIndex,
			pa::PPAStatus->GetThreadState()->nAutoTeach_MultiOrigin_CoordinateNo, 
			CUR_OBJECT );
		step = 56510;
		break;
	case 56510:
		if( measure_RoundBar( 
				FALSE, 
				pa::PPAStatus->GetThreadState()->nAutoTeach_MultiOrigin_CoordIndex,
				pa::PPAStatus->GetThreadState()->nAutoTeach_MultiOrigin_CoordinateNo, 
				CUR_OBJECT ) == TRUE ) 
		{
			strLog.Format( _T("stop measure") );
			writeLog_AutoCal( strLog, FALSE );
			step = 56600;
			pa::PPAStatus->GetThreadState()->nAutoTeach_MultiOrigin_Sel_RoundBar[CUR_OBJECT] = 0;	// 작업이 끝났으면, 0으로 만든다 
		}
		break;

	case 56600:
		CUR_OBJECT += 1;
		if( CUR_OBJECT < NUM_OBJECT ) {
			step = 56300;
		} else {
			step = 56900;
		}
		break;

		//////////////////////////////////////////////////////////////////////////
		// X,Y,Z 축을 원점으로 이동 
		SEND_CMD_MDA( step, 56900, 56910, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 56910, 56920 )

		SEND_CMD_MDA( step, 56920, 56930, "G00 G90 G53 X0 Y0" )
		MOVE_DNE_MDA( step, 56930, 56940 )

		//////////////////////////////////////////////////////////////////////////
		// 종료. 데이터 저장은 사용자가...  
	case 56940:
		strLog.Format( _T("stop. auto teaching for multi origin") );
		writeLog_AutoCal( strLog, FALSE );
		step = 56950;
		break;

		//////////////////////////////////////////////////////////////////////////
		// 2016.12.19 
		//	- 측정 완료 후, 측정 데이터 저장 
	case 56950:
		strLog.Format( _T("save. auto teaching for multi origin result") );
		writeLog_AutoCal( strLog, FALSE );
// 		pa::PPAStatus->GetMultiOriginData()->Save( MULTIORIGIN_FILE_PATH );
		pa::PPAStatus->GetMultiOriginData()->Save( INI_MULTI_ORIGIN_CONFIG_PATH );
		step = 56960;
		break;
		//////////////////////////////////////////////////////////////////////////

	case 56960:
		changeRunMode( RUNMODE_STOP, TRUE );
		step = 0;
		break;
	}
}

// 2018.08.21 
//	- coordno 값으로 넘어오는 데이터에 대해서,
//	- 처리 방법을 나누어 준다 
//	- 57, 56, 55는 기존 방식대로 가로 방향 지그 
//	- 59, 58은 새로 추가되는 세로 방향 지그 

BOOL pa::CPThread::measure_RoundBar( BOOL bResetStep, int coord_index, int coord_no, int objectno )
{
	static int step = 0;
	static double fTemp[2];
	static double fXOffset, fYOffset, fZOffset;
	static double fObjectDiameter;
	pa::SMultiOriginData*			pMultiOriginData = pa::PPAStatus->GetMultiOriginData();
	pa::SAutoTeachMultiOrgParam*	p = pa::PPAStatus->GetAutoTeachMultiOrgParam();
	CString strLog;

	step = ( bResetStep == TRUE ) ? 1 : step;

	//////////////////////////////////////////////////////////////////////////
// 	static int PREV_STEP_NO = -1;
// 	if( PREV_STEP_NO != step ) {
// 		PREV_STEP_NO = step;
// 		CString strLog;
// 		strLog.Format( _T("measure_RoundBar step = %d"), step );
// 		writeLog_ErrMsg( strLog );
// 	}
	//////////////////////////////////////////////////////////////////////////

	switch( step )
	{
	case 0: break;
	case 1:
		fTemp[0] = fTemp[1] = 0.0;
		fXOffset = fYOffset = fZOffset = 0.0;
		step = 10;
		break;

		// Z-Up
		SEND_CMD_MDA( step, 10, 20, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 20, 50 )

		//////////////////////////////////////////////////////////////////////////
		//
		//////////////////////////////////////////////////////////////////////////
	case 50:
		switch( coord_no )
		{
		case 57: // [H] D-Type
		case 56: // [H] R-Type
		case 55: // [H] Single 
			step = 100;
			break;
		case 59: // [V] D-Type
		case 58: // [V] R-Type 
			step = 2000;
			break;
		default:
			step = 0;
			break;
		}
		break;

		//////////////////////////////////////////////////////////////////////////
		// X축 측정 
		//////////////////////////////////////////////////////////////////////////
	case 100:
		{
			strLog.Format( _T("x-axis") );
			writeLog_AutoCal( strLog, TRUE );

			double fXPos = 0.0;
			double fYPos = 0.0;
			fXPos = pMultiOriginData->hMultiOrigin[coord_index].fOffset[objectno][0] 
					+ ( p->fParam[SAutoTeachMultiOrgParam::PARAM_ROUNDBAR_DIAMETER] / 2.0 )
					+ ( p->fParam[SAutoTeachMultiOrgParam::PARAM_H_MEASURE_OFFSET_XAXIS] );
			double fBasePos = pMultiOriginData->hMultiOrigin[coord_index].fOffset[objectno][1];
			double fTempOffset	= 0.0;
		//	switch( coord_index )
		//	{
		//	default:
		//	case 0: fTempOffset = p->fParam[SAutoTeachMultiOrgParam::PARAM_H_YPOS_FOR_XZAXIS_G57]; break;
		//	case 1: fTempOffset = p->fParam[SAutoTeachMultiOrgParam::PARAM_H_YPOS_FOR_XZAXIS_G56]; break;
		//	case 2: fTempOffset = p->fParam[SAutoTeachMultiOrgParam::PARAM_H_YPOS_FOR_XZAXIS_G55]; break;	// 2016.10.12 Single Abutment 기능 추가 
		//	}
			switch( coord_no )
			{
			default:
			case 57: fTempOffset = p->fParam[SAutoTeachMultiOrgParam::PARAM_H_YPOS_FOR_XZAXIS_G57]; break;
			case 56: fTempOffset = p->fParam[SAutoTeachMultiOrgParam::PARAM_H_YPOS_FOR_XZAXIS_G56]; break;
			case 55: fTempOffset = p->fParam[SAutoTeachMultiOrgParam::PARAM_H_YPOS_FOR_XZAXIS_G55]; break;	// 2016.10.12 Single Abutment 기능 추가
			}
			if( pMultiOriginData->hMultiOrigin[coord_index].bReverseXY[objectno] == FALSE ) 
			{
				fYPos = fBasePos + fTempOffset;
			}
			else
			{
				fYPos = fBasePos - fTempOffset; 
			}

			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 X%.3f Y%.3f", fXPos, fYPos );
		}
		step = 110;
		break;
		
		SEND_CMD_MDA( step, 110, 120, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 120, 130 )
	
	case 130:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 Z%.3f", 
			p->fParam[SAutoTeachMultiOrgParam::PARAM_H_ZPOS_FOR_XAXIS] );
		step = 140;
		break;

		SEND_CMD_MDA( step, 140, 150, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 150, 160 )

		// X- 방향으로 측정 
	case 160:
		{
			int		measure_count = (int)p->fParam[SAutoTeachMultiOrgParam::PARAM_MEASURE_COUNT];
			double	f1st_max_distance	= p->fParam[SAutoTeachMultiOrgParam::PARAM_1ST_MAX_DISTANCE] * -1.0;
			double	f2nd_measure_offset	= p->fParam[SAutoTeachMultiOrgParam::PARAM_2ST_MEASURE_OFFSET];
			int		move_spd = (int)p->fParam[SAutoTeachMultiOrgParam::PARAM_MOVESPEED_FOR_MEAS_POS];
			
			PAMotion->DO_MEASURE( FALSE,
				pa::AXIS_X,
				-0.01, 0.001, 
				move_spd, 
				measure_count,
				f1st_max_distance,
				f2nd_measure_offset );
		}
		Sleep( 300 );
		step = 170;
		break;
	case 170:
		if( PAMotion->MotionDone( CPAAsyncComm::CMD_RND_DO_MEASURE, TRUE ) == TRUE ) {
			step = 180;
		}
		break;
		// 측정 결과 저장
	case 180:
		PAMotion->GET_MEASURE_RESULT();
		fTemp[0] = TO_G54( pa::AXIS_X, CPAAsyncComm::F_TEMP_MEASURE_RESULT );
		fTemp[0] -= ( p->fParam[pa::SAutoTeachMultiOrgParam::PARAM_TOOL_DIAMETER] / 2.0 );
		strLog.Format( _T("x-axis result #1 : %.5f"), fTemp[0] );
		writeLog_AutoCal( strLog, TRUE );
		step = 190;
		break;

		SEND_CMD_MDA( step, 190, 200, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 200, 210 )

	case 210:
		{
			double fXPos = 0.0;
			double fYPos = 0.0;
			fXPos = pMultiOriginData->hMultiOrigin[coord_index].fOffset[objectno][0] 
				- ( p->fParam[SAutoTeachMultiOrgParam::PARAM_ROUNDBAR_DIAMETER] / 2.0 )
				- ( p->fParam[SAutoTeachMultiOrgParam::PARAM_H_MEASURE_OFFSET_XAXIS] );

			double fBasePos = pMultiOriginData->hMultiOrigin[coord_index].fOffset[objectno][1];
			double fTempOffset	= 0.0;
// 			switch( coord_index )
// 			{
// 			default:
// 			case 0: fTempOffset = p->fParam[SAutoTeachMultiOrgParam::PARAM_H_YPOS_FOR_XZAXIS_G57]; break;
// 			case 1: fTempOffset = p->fParam[SAutoTeachMultiOrgParam::PARAM_H_YPOS_FOR_XZAXIS_G56]; break;
// 			case 2: fTempOffset = p->fParam[SAutoTeachMultiOrgParam::PARAM_H_YPOS_FOR_XZAXIS_G55]; break;	// 2016.10.12 Single Abutment 기능 추가 
// 			}
			switch( coord_no )
			{
			default:
			case 57: fTempOffset = p->fParam[SAutoTeachMultiOrgParam::PARAM_H_YPOS_FOR_XZAXIS_G57]; break;
			case 56: fTempOffset = p->fParam[SAutoTeachMultiOrgParam::PARAM_H_YPOS_FOR_XZAXIS_G56]; break;
			case 55: fTempOffset = p->fParam[SAutoTeachMultiOrgParam::PARAM_H_YPOS_FOR_XZAXIS_G55]; break;
			}
			if( pMultiOriginData->hMultiOrigin[coord_index].bReverseXY[objectno] == FALSE ) 
			{
				fYPos = fBasePos + fTempOffset;
			}
			else
			{
				fYPos = fBasePos - fTempOffset; 
			}

			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 X%.3f Y%.3f", fXPos, fYPos );
		}
		step = 220;
		break;

		SEND_CMD_MDA( step, 220, 230, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 230, 240 )

	case 240:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 Z%.3f",
			p->fParam[SAutoTeachMultiOrgParam::PARAM_H_ZPOS_FOR_XAXIS] );
		step = 250;
		break;

		SEND_CMD_MDA( step, 250, 260, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 260, 270 )

		// X+ 방향으로 측정 
	case 270:
		{
			int		measure_count = (int)p->fParam[SAutoTeachMultiOrgParam::PARAM_MEASURE_COUNT];
			double	f1st_max_distance	= p->fParam[SAutoTeachMultiOrgParam::PARAM_1ST_MAX_DISTANCE];
			double	f2nd_measure_offset	= p->fParam[SAutoTeachMultiOrgParam::PARAM_2ST_MEASURE_OFFSET] * -1.0;
			int		move_spd = (int)p->fParam[SAutoTeachMultiOrgParam::PARAM_MOVESPEED_FOR_MEAS_POS];

			PAMotion->DO_MEASURE( FALSE,
				pa::AXIS_X,
				0.01, -0.001, 
				move_spd, 
				measure_count,
				f1st_max_distance,
				f2nd_measure_offset );
		}
		Sleep( 300 );
		step = 280;
		break;
	case 280:
		if( PAMotion->MotionDone( CPAAsyncComm::CMD_RND_DO_MEASURE, TRUE ) == TRUE ) {
			step = 290;
		}
		break;
		// 측정 결과 저장
	case 290:
		PAMotion->GET_MEASURE_RESULT();
		fTemp[1] = TO_G54( pa::AXIS_X, CPAAsyncComm::F_TEMP_MEASURE_RESULT );
		fTemp[1] += ( p->fParam[pa::SAutoTeachMultiOrgParam::PARAM_TOOL_DIAMETER] / 2.0 );
		strLog.Format( _T("x-axis result #2 : %.5f"), fTemp[1] );
		writeLog_AutoCal( strLog, TRUE );
		// 환봉의 직경 계산 
		fObjectDiameter = fabs(fTemp[0] - fTemp[1]);
		strLog.Format( _T("round bar's diameter is %.4f"), fObjectDiameter );
		writeLog_AutoCal( strLog, TRUE );
		step = 300;
		break;

		SEND_CMD_MDA( step, 300, 310, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 310, 320 )

	case 320:
		fXOffset = ( fTemp[0] + fTemp[1] ) / 2.0;
		strLog.Format( _T("x-axis result = %.4f"), fXOffset );
		writeLog_AutoCal( strLog, TRUE );
		step = 400;

		//////////////////////////////////////////////////////////////////////////
		// 2016.08.25. 두 값을 비교해서 같은 값이면 에러 
		if( fabs(fTemp[0]-fTemp[1]) < 0.001 )
		{
			throw CPException( ERR_PNC, PNC_ERR_MEASURE_RETURN_SAME_DATA, _T("do_measure return same data") );
		}
		//////////////////////////////////////////////////////////////////////////
		break;

		//////////////////////////////////////////////////////////////////////////
		// Y축 측정 
		//	- X축 측정 위치와 Y축 원점 +Offset 위치, Z축 측정 위치에서 측정한다 
		//////////////////////////////////////////////////////////////////////////
	case 400:
		{
			strLog.Format( _T("y-axis") );
			writeLog_AutoCal( strLog, TRUE );

			double	fYPos = 0.0;

			if( pMultiOriginData->hMultiOrigin[coord_index].bReverseXY[objectno] == FALSE ) {
				fYPos = p->fParam[SAutoTeachMultiOrgParam::PARAM_H_MEASURE_BASEPOS_YAXIS] + p->fParam[SAutoTeachMultiOrgParam::PARAM_H_MEASURE_OFFSET_YAXIS];
			} else {
				fYPos = p->fParam[SAutoTeachMultiOrgParam::PARAM_H_MEASURE_BASEPOS_YAXIS]*-1.0 - p->fParam[SAutoTeachMultiOrgParam::PARAM_H_MEASURE_OFFSET_YAXIS];
			}

			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 X%.3f Y%.3f", fXOffset, fYPos );
		}
		step = 410;
		break;

		SEND_CMD_MDA( step, 410, 420, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 420, 430 )

	case 430:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 Z%.3f", p->fParam[SAutoTeachMultiOrgParam::PARAM_H_ZPOS_FOR_YAXIS] );
		step = 440;
		break;

		SEND_CMD_MDA( step, 440, 450, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 450, 460 )
		
	case 460:
		{
			double	fApproach = 0.0;
			double	fBack = 0.0;
			int		measure_count = (int)p->fParam[SAutoTeachMultiOrgParam::PARAM_MEASURE_COUNT];
			double	f1st_max_distance	= p->fParam[SAutoTeachMultiOrgParam::PARAM_1ST_MAX_DISTANCE];
			double	f2nd_measure_offset	= p->fParam[SAutoTeachMultiOrgParam::PARAM_2ST_MEASURE_OFFSET];
			int		move_spd = (int)p->fParam[SAutoTeachMultiOrgParam::PARAM_MOVESPEED_FOR_MEAS_POS];

			if( pMultiOriginData->hMultiOrigin[coord_index].bReverseXY[objectno] == FALSE ) {
				// - 방향 접근 
				fApproach = -0.01;
				fBack = 0.001;
				f1st_max_distance *= -1.0;
			} else {
				// + 방향 접근 
				fApproach = 0.01;
				fBack = -0.001;
				f2nd_measure_offset *= -1.0;	// 2017.06.17 버그 수정 "="이 빠져 있었음 
			}

			PAMotion->DO_MEASURE( FALSE,
				pa::AXIS_Y, 
				fApproach, 
				fBack, 
				move_spd, 
				measure_count,
				f1st_max_distance, 
				f2nd_measure_offset );
		}
		Sleep( 300 );
		step = 470;
		break;
	case 470:
		if( PAMotion->MotionDone( CPAAsyncComm::CMD_RND_DO_MEASURE, TRUE ) == TRUE ) {
			step = 480;
		}
		break;
		// 측정 결과 저장 
	case 480:
		PAMotion->GET_MEASURE_RESULT();

		fYOffset = TO_G54( pa::AXIS_Y, CPAAsyncComm::F_TEMP_MEASURE_RESULT );

		if( pMultiOriginData->hMultiOrigin[coord_index].bReverseXY[objectno] == FALSE ) {
			fYOffset -= ( p->fParam[SAutoTeachMultiOrgParam::PARAM_TOOL_DIAMETER] / 2.0 );
		} else {
			fYOffset += ( p->fParam[SAutoTeachMultiOrgParam::PARAM_TOOL_DIAMETER] / 2.0 );
		}

		strLog.Format( _T("y-axis result = %.5f"), fYOffset );
		writeLog_AutoCal( strLog, TRUE );
		step = 490;
		break;

		SEND_CMD_MDA( step, 490, 500, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 500, 600 )


		//////////////////////////////////////////////////////////////////////////
		// Z축 측정 
		//	- X축 측정 위치 사용 
		//////////////////////////////////////////////////////////////////////////
	case 600:
		{
			strLog.Format( _T("z-axis") );
			writeLog_AutoCal( strLog, TRUE );

			double fYPos = 0.0;
			double fBasePos = pMultiOriginData->hMultiOrigin[coord_index].fOffset[objectno][1];
			double fTempOffset = 0.0;
// 			switch( coord_index )
// 			{
// 			default:
// 			case 0: fTempOffset = p->fParam[SAutoTeachMultiOrgParam::PARAM_H_YPOS_FOR_XZAXIS_G57]; break;
// 			case 1: fTempOffset = p->fParam[SAutoTeachMultiOrgParam::PARAM_H_YPOS_FOR_XZAXIS_G56]; break;
// 			case 2: fTempOffset = p->fParam[SAutoTeachMultiOrgParam::PARAM_H_YPOS_FOR_XZAXIS_G55]; break;	// 2016.10.12 Single Abutment 기능 추가 
// 			}
			switch( coord_no )
			{
			default:
			case 57: fTempOffset = p->fParam[SAutoTeachMultiOrgParam::PARAM_H_YPOS_FOR_XZAXIS_G57]; break;
			case 56: fTempOffset = p->fParam[SAutoTeachMultiOrgParam::PARAM_H_YPOS_FOR_XZAXIS_G56]; break;
			case 55: fTempOffset = p->fParam[SAutoTeachMultiOrgParam::PARAM_H_YPOS_FOR_XZAXIS_G55]; break;
			}

			if( pMultiOriginData->hMultiOrigin[coord_index].bReverseXY[objectno] == FALSE ) {
				fYPos = fBasePos + fTempOffset;
			} else {
				fYPos = fBasePos - fTempOffset;
			}

			sprintf_s( szCommandBuffer_, 256, 
				"G00 G90 G54 X%.3f Y%.3f", 
				fXOffset, fYPos );
		}
		step = 610;
		break;

		SEND_CMD_MDA( step, 610, 620, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 620, 640 )

	case 640:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 Z%.3f", p->fParam[SAutoTeachMultiOrgParam::PARAM_H_ZPOS_FOR_ZAXIS] );
		step = 650;
		break;

		SEND_CMD_MDA( step, 650, 660, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 660, 670 )

		// Z축 측정 
	case 670:
		{
			double	fApproach = -0.01;
			double	fBack = 0.001;
			int		measure_count = (int)p->fParam[SAutoTeachMultiOrgParam::PARAM_MEASURE_COUNT];
			double	f1st_max_distance	= p->fParam[SAutoTeachMultiOrgParam::PARAM_1ST_MAX_DISTANCE] * -1.0;
			double	f2nd_measure_offset	= p->fParam[SAutoTeachMultiOrgParam::PARAM_2ST_MEASURE_OFFSET];
			int		move_spd = (int)p->fParam[SAutoTeachMultiOrgParam::PARAM_MOVESPEED_FOR_MEAS_POS];

			PAMotion->DO_MEASURE(
				FALSE, pa::AXIS_Z, fApproach, fBack, 
				move_spd, measure_count, f1st_max_distance, f2nd_measure_offset );
		}
		step = 680;
		break;
	case 680:
		if( PAMotion->MotionDone( CPAAsyncComm::CMD_RND_DO_MEASURE, TRUE ) == TRUE ) {
			step = 690;
		}
		break;
		// 측정 결과 저장 
	case 690:
		PAMotion->GET_MEASURE_RESULT();

		fZOffset = TO_G54(pa::AXIS_Z, CPAAsyncComm::F_TEMP_MEASURE_RESULT);

		strLog.Format( _T("z-axis result = %.5f"), fZOffset );
		writeLog_AutoCal( strLog, TRUE );
		step = 700;
		break;

		SEND_CMD_MDA( step, 700, 710, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 710, 1000 )

		//////////////////////////////////////////////////////////////////////////
		// 측정 결과를 hMeasure... 에 저장 
		//////////////////////////////////////////////////////////////////////////
	case 1000:
		{
			double fdX = fXOffset - pMultiOriginData->hMultiOrigin[coord_index].fOffset[objectno][0];
			double fdY = 0.0;
			if( pMultiOriginData->hMultiOrigin[coord_index].bReverseXY[objectno] == FALSE ) {
				fdY = fYOffset - ( p->fParam[SAutoTeachMultiOrgParam::PARAM_H_MEASURE_BASEPOS_YAXIS] );
			} else {
				fdY = fYOffset - ( p->fParam[SAutoTeachMultiOrgParam::PARAM_H_MEASURE_BASEPOS_YAXIS] * -1.0 );
			}
			double fdZ = fZOffset - ( fObjectDiameter / 2.0 );

			strLog.Format( _T("x-offset = %.5f"), fdX ); writeLog_AutoCal( strLog, TRUE );
			strLog.Format( _T("y-offset = %.5f"), fdY ); writeLog_AutoCal( strLog, TRUE );
			strLog.Format( _T("z-offset = %.5f"), fdZ ); writeLog_AutoCal( strLog, TRUE );

			if( pMultiOriginData->hMultiOrigin[coord_index].bReverseXY[objectno] == TRUE ) {
				fdX *= -1.0;
				fdY *= -1.0;
			}

			//////////////////////////////////////////////////////////////////////////
			// 2017.04.27 
			// 각 좌표값의 범위를 확인 한다 
			{
				double	fMin = pMultiOriginData->fOffset_Min_;
				double	fMax = pMultiOriginData->fOffset_Max_;
				BOOL	bError = FALSE;
				CString	strErrMsg;
				CString strTemp;
				strErrMsg.Format( _T("") );
				if( fdX < fMin || fdX > fMax ) {
					bError = TRUE;
					strTemp.Format( _T("X-Axis (%.3f. %.3f~%.3f)\n"), fdX, fMin, fMax );
					strErrMsg += strTemp;
				}
				if( fdY < fMin || fdY > fMax ) {
					bError = TRUE;
					strTemp.Format( _T("Y-Axis (%.3f. %.3f~%.3f)\n"), fdY, fMin, fMax );
					strErrMsg += strTemp;
				}
				if( fdZ < fMin || fdZ > fMax ) {
					bError = TRUE;
					strTemp.Format( _T("Z-Axis (%.3f. %.3f~%.3f)\n"), fdZ, fMin, fMax );
					strErrMsg += strTemp;
				}
				if( bError == TRUE ) {
					strTemp.Format( _T("RB[%d]\n"), objectno+1 ); 
					strErrMsg = strTemp + strErrMsg;
				}
				
				if( bError == TRUE ) 
				{
					throw CPException( ERR_PNC, PNC_ERR_MULTIORG_RESULT_OUTOFRANGE, (LPCTSTR)strErrMsg );
				}
			}
			//////////////////////////////////////////////////////////////////////////

			pMultiOriginData->hMultiOrigin[coord_index].fOffset[objectno][3] = fdX;
			pMultiOriginData->hMultiOrigin[coord_index].fOffset[objectno][4] = fdY;
			pMultiOriginData->hMultiOrigin[coord_index].fOffset[objectno][5] = fdZ;
		}
		// 종료 
		step = 0;
		break;

		//////////////////////////////////////////////////////////////////////////
		// 2018.08.21 
		//	- 세로 타입 지그 측정 기능 추가 
		//	- G59(D-Type), G58(R-Type) 사용 
		//	- 1-5번 측정과 6-10번 측정시 Z축 위치도 ZAxis_Reverse_Offset 을 적용해야 한다 
		//////////////////////////////////////////////////////////////////////////
	case 2000:
		step = 2100;
		//////////////////////////////////////////////////////////////////////////
		// Y축 측정 
		//////////////////////////////////////////////////////////////////////////
	case 2100:
		{
			strLog.Format( _T("y-axis") );
			writeLog_AutoCal( strLog, TRUE );

			double fXPos = 0.0;
			double fYPos = 0.0;
			fYPos = pMultiOriginData->hMultiOrigin[coord_index].fOffset[objectno][1]
				+ ( p->fParam[SAutoTeachMultiOrgParam::PARAM_ROUNDBAR_DIAMETER] / 2.0 )
				+ ( p->fParam[SAutoTeachMultiOrgParam::PARAM_V_MEASURE_OFFSET_YAXIS] );
			double fBasePos = pMultiOriginData->hMultiOrigin[coord_index].fOffset[objectno][0];
			double fTempOffset = 0.0;
// 			switch( coord_index )
// 			{
// 			default:
// 			case 3: fTempOffset = p->fParam[SAutoTeachMultiOrgParam::PARAM_V_XPOS_FOR_YZAXIS_G59]; break;	// 세로 D-Type
// 			case 4: fTempOffset = p->fParam[SAutoTeachMultiOrgParam::PARAM_V_XPOS_FOR_YZAXIS_G58]; break;	// 세로 R-Type 
// 			}
			switch( coord_no )
			{
			default:
			case 59: fTempOffset = p->fParam[SAutoTeachMultiOrgParam::PARAM_V_XPOS_FOR_YZAXIS_G59]; break;	// 세로 D-Type
			case 58: fTempOffset = p->fParam[SAutoTeachMultiOrgParam::PARAM_V_XPOS_FOR_YZAXIS_G58]; break;	// 세로 D-Type
			}
			if( pMultiOriginData->hMultiOrigin[coord_index].bReverseXY[objectno] == FALSE ) 
			{
				fXPos = fBasePos + fTempOffset;
			}
			else 
			{
				fXPos = fBasePos - fTempOffset;
			}

			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 X%.3f Y%.3f", fXPos, fYPos );
		}
		step = 2110;
		break;

		SEND_CMD_MDA( step, 2110, 2120, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 2120, 2130 )

		// Z축 다운 
	case 2130:
		{
			double	fZPos = 0.0;
			if( pMultiOriginData->hMultiOrigin[coord_index].bReverseXY[objectno] == FALSE ) {
				fZPos = p->fParam[SAutoTeachMultiOrgParam::PARAM_V_ZPOS_FOR_YAXIS];
			} else {
				fZPos = p->fParam[SAutoTeachMultiOrgParam::PARAM_V_ZPOS_FOR_YAXIS_REVERSE];
			}
	 		sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 Z%.3f", fZPos );
		}
		step = 2140;
		break;

		SEND_CMD_MDA( step, 2140, 2150, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 2150, 2160 )

		// Y축 - 방향으로 측정 
	case 2160:
		{
			int		measure_count = (int)p->fParam[SAutoTeachMultiOrgParam::PARAM_MEASURE_COUNT];
			double	f1st_max_distabce	= p->fParam[SAutoTeachMultiOrgParam::PARAM_1ST_MAX_DISTANCE] * -1.0;
			double	f2st_measure_offset	= p->fParam[SAutoTeachMultiOrgParam::PARAM_2ST_MEASURE_OFFSET];
			int		move_spd = (int)p->fParam[SAutoTeachMultiOrgParam::PARAM_MOVESPEED_FOR_MEAS_POS];

			PAMotion->DO_MEASURE( FALSE, 
				pa::AXIS_Y, 
				-0.01, 0.001,	// 측정 방향 결정 
				move_spd, 
				measure_count, 
				f1st_max_distabce, 
				f2st_measure_offset );
		}
		Sleep( 300 );
		step = 2170;
		break;
	case 2170:
		if( PAMotion->MotionDone( CPAAsyncComm::CMD_RND_DO_MEASURE, TRUE ) == TRUE ) {
			step = 2180;
		}
		break;
		// 측정 결과 저장 
	case 2180:
		PAMotion->GET_MEASURE_RESULT();
		fTemp[0] = TO_G54( pa::AXIS_Y, CPAAsyncComm::F_TEMP_MEASURE_RESULT );
		fTemp[0] -= ( p->fParam[SAutoTeachMultiOrgParam::PARAM_TOOL_DIAMETER] / 2.0 );
		strLog.Format( _T("y-axis result #1 : %.5f"), fTemp[0] );
		writeLog_AutoCal( strLog, TRUE );
		step = 2190;
		break;

		SEND_CMD_MDA( step, 2190, 2200, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 2200, 2210 )

	case 2210:
		{
			double fXPos = 0.0;
			double fYPos = 0.0;
			fYPos = pMultiOriginData->hMultiOrigin[coord_index].fOffset[objectno][1]
				- ( p->fParam[SAutoTeachMultiOrgParam::PARAM_ROUNDBAR_DIAMETER] / 2.0 )
				- ( p->fParam[SAutoTeachMultiOrgParam::PARAM_V_MEASURE_OFFSET_YAXIS] );
			double fBasePos = pMultiOriginData->hMultiOrigin[coord_index].fOffset[objectno][0];
			double fTempOffset = 0.0;
// 			switch( coord_index )
// 			{
// 			default:
// 			case 3: fTempOffset = p->fParam[SAutoTeachMultiOrgParam::PARAM_V_XPOS_FOR_YZAXIS_G59]; break;	// 세로 D-Type 
// 			case 4: fTempOffset = p->fParam[SAutoTeachMultiOrgParam::PARAM_V_XPOS_FOR_YZAXIS_G58]; break;	// 세로 R-Type 
// 			}
			switch( coord_no )
			{
			default:
			case 59: fTempOffset = p->fParam[SAutoTeachMultiOrgParam::PARAM_V_XPOS_FOR_YZAXIS_G59]; break;	// 세로 D-Type
			case 58: fTempOffset = p->fParam[SAutoTeachMultiOrgParam::PARAM_V_XPOS_FOR_YZAXIS_G58]; break;	// 세로 D-Type
			}
			if( pMultiOriginData->hMultiOrigin[coord_index].bReverseXY[objectno] == FALSE )
			{
				fXPos = fBasePos + fTempOffset;
			}
			else 
			{
				fXPos = fBasePos - fTempOffset;
			}

			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 X%.3f Y%.3f", fXPos, fYPos );
		}
		step = 2220;
		break;

		SEND_CMD_MDA( step, 2220, 2230, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 2230, 2240 )

		// Z축 다운 
	case 2240:
		{
			double	fZPos = 0.0;
			if( pMultiOriginData->hMultiOrigin[coord_index].bReverseXY[objectno] == FALSE ) {
				fZPos = p->fParam[SAutoTeachMultiOrgParam::PARAM_V_ZPOS_FOR_YAXIS];
			} else {
				fZPos = p->fParam[SAutoTeachMultiOrgParam::PARAM_V_ZPOS_FOR_YAXIS_REVERSE];
			}
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 Z%.3f", fZPos );
		}
		step = 2250;
		break;

		SEND_CMD_MDA( step, 2250, 2260, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 2260, 2270 )

		// Y축 + 방향으로 측정 
	case 2270:
		{
			int		measure_count = (int)p->fParam[SAutoTeachMultiOrgParam::PARAM_MEASURE_COUNT];
			double	f1st_max_distance	= p->fParam[SAutoTeachMultiOrgParam::PARAM_1ST_MAX_DISTANCE];
			double	f2st_measure_offset	= p->fParam[SAutoTeachMultiOrgParam::PARAM_2ST_MEASURE_OFFSET] * -1.0;
			int		move_spd = (int)p->fParam[SAutoTeachMultiOrgParam::PARAM_MOVESPEED_FOR_MEAS_POS];

			PAMotion->DO_MEASURE( FALSE, 
				pa::AXIS_Y,
				0.01, -0.001,	// 측정 방향 결정 
				move_spd,
				measure_count,
				f1st_max_distance,
				f2st_measure_offset );
		}
		Sleep( 300 );
		step = 2280;
		break;
	case 2280:
		if( PAMotion->MotionDone( CPAAsyncComm::CMD_RND_DO_MEASURE, TRUE ) == TRUE ) {
			step = 2290;
		}
		break;
		// 축정 결과 저장 
	case 2290:
		PAMotion->GET_MEASURE_RESULT();
		fTemp[1] = TO_G54( pa::AXIS_Y, CPAAsyncComm::F_TEMP_MEASURE_RESULT );
		fTemp[1] += ( p->fParam[SAutoTeachMultiOrgParam::PARAM_TOOL_DIAMETER] / 2.0 );
		strLog.Format( _T("y-axis result #2 : %.5f"), fTemp[1] );
		writeLog_AutoCal( strLog, TRUE );
		// 환봉의 직경 계산 
		fObjectDiameter = fabs( fTemp[0] - fTemp[1] );
		strLog.Format( _T("roundbar's diameter is %.4f"), fObjectDiameter );
		writeLog_AutoCal( strLog, TRUE );
		step = 2300;
		break;

		SEND_CMD_MDA( step, 2300, 2310, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 2310, 2320 )

	case 2320:
		fYOffset = ( fTemp[0] + fTemp[1] ) / 2.0;
		strLog.Format( _T("y-axis result = %.4f"), fYOffset );
		writeLog_AutoCal( strLog, TRUE );
		step = 2400;

		// 데이터 검증 
		if( fabs(fTemp[0] - fTemp[1]) < 0.001 ) 
		{
			throw CPException( ERR_PNC, PNC_ERR_MEASURE_RETURN_SAME_DATA, _T("do_measure return same data") );
		}
		break;

		//////////////////////////////////////////////////////////////////////////
		// X축 측정 
		//	- Y축 측정 결과 위치와, X축 원점 +Offset 위치, Z축 측정 위치에서 측정 한다 
		//////////////////////////////////////////////////////////////////////////
	case 2400:
		{
			strLog.Format( _T("x-axis") );
			writeLog_AutoCal( strLog, TRUE );

			double fXPos = 0.0;
			double fYPos = 0.0;

			if( pMultiOriginData->hMultiOrigin[coord_index].bReverseXY[objectno] == FALSE ) {
				fXPos = p->fParam[SAutoTeachMultiOrgParam::PARAM_V_MEASURE_BASEPOS_XAXIS] + p->fParam[SAutoTeachMultiOrgParam::PARAM_V_MEASURE_OFFSET_XAXIS];
				fYPos = fYOffset - 5.0;
			} else {
				fXPos = p->fParam[SAutoTeachMultiOrgParam::PARAM_V_MEASURE_BASEPOS_XAXIS]*-1.0 - p->fParam[SAutoTeachMultiOrgParam::PARAM_V_MEASURE_OFFSET_XAXIS];
				fYPos = fYOffset + 5.0;
			}

			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 X%.3f Y%.3f", fXPos, fYPos );
		}
		step = 2410;
		break;

		SEND_CMD_MDA( step, 2410, 2420, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 2420, 2430 )

	case 2430:
		// X축은 6-10번 측정할때도 Z축을 ZAxis_Offset의 반피치만 내린다 (기구적으로...)
		{
			double	fZPos = 0.0;
			if( pMultiOriginData->hMultiOrigin[coord_index].bReverseXY[objectno] == FALSE ) {
				fZPos = p->fParam[SAutoTeachMultiOrgParam::PARAM_V_ZPOS_FOR_XAXIS];
			} else {
				fZPos = p->fParam[SAutoTeachMultiOrgParam::PARAM_V_ZPOS_FOR_XAXIS_REVERSE];
			}
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 Z%.3f", fZPos );
		}
		step = 2440;
		break;

		SEND_CMD_MDA( step, 2440, 2450, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 2450, 2460 )

	case 2460:
		{
			double	fApprocah = 0.0;
			double	fBack = 0.0;
			int		measure_count		= (int)p->fParam[SAutoTeachMultiOrgParam::PARAM_MEASURE_COUNT];
			double	f1st_max_distance	= p->fParam[SAutoTeachMultiOrgParam::PARAM_1ST_MAX_DISTANCE];
			double	f2nd_measure_offset	= p->fParam[SAutoTeachMultiOrgParam::PARAM_2ST_MEASURE_OFFSET];
			int		move_spd = (int)p->fParam[SAutoTeachMultiOrgParam::PARAM_MOVESPEED_FOR_MEAS_POS];

			if( pMultiOriginData->hMultiOrigin[coord_index].bReverseXY[objectno] == FALSE ) {
				// - 방향 접근 
				fApprocah = -0.01;
				fBack = 0.001;
				f1st_max_distance *= -1.0;
			} else {
				// + 방향 접근 
				fApprocah = 0.01;
				fBack = -0.001;
				f2nd_measure_offset *= -1.0;
			}

			PAMotion->DO_MEASURE( FALSE,
				pa::AXIS_X,
				fApprocah,
				fBack,
				move_spd,
				measure_count,
				f1st_max_distance,
				f2nd_measure_offset );
		}
		Sleep(300);
		step = 2470;
		break;
	
	case 2470:
		if( PAMotion->MotionDone( CPAAsyncComm::CMD_RND_DO_MEASURE, TRUE ) == TRUE ) {
			step = 2480;
		}
		break;
		
		// 측정 결과 저장 
	case 2480:
		PAMotion->GET_MEASURE_RESULT();

		fXOffset = TO_G54( pa::AXIS_X, CPAAsyncComm::F_TEMP_MEASURE_RESULT );

		if( pMultiOriginData->hMultiOrigin[coord_index].bReverseXY[objectno] == FALSE ) {
			fXOffset -= ( p->fParam[SAutoTeachMultiOrgParam::PARAM_TOOL_DIAMETER] / 2.0 );
		} else {
			fXOffset += ( p->fParam[SAutoTeachMultiOrgParam::PARAM_TOOL_DIAMETER] / 2.0 );
		}

		strLog.Format( _T("x-axis result = %.5f"), fXOffset );
		writeLog_AutoCal( strLog, TRUE );
		step = 2490;
		break;

		SEND_CMD_MDA( step, 2490, 2500, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 2500, 2600 )

		//////////////////////////////////////////////////////////////////////////
		// Z축 측정 
		//	- Y축 측정 위치 사용 
		//////////////////////////////////////////////////////////////////////////
	case 2600:
		{
			strLog.Format( _T("z-axis") );
			writeLog_AutoCal( strLog, TRUE );

			double fXPos = 0.0;
			double fBasePos = pMultiOriginData->hMultiOrigin[coord_index].fOffset[objectno][0];
			double fTempOffset = 0.0;
// 			switch( coord_index )
// 			{
// 			default:
// 			case 3: fTempOffset = p->fParam[SAutoTeachMultiOrgParam::PARAM_V_XPOS_FOR_YZAXIS_G59]; break;
// 			case 4: fTempOffset = p->fParam[SAutoTeachMultiOrgParam::PARAM_V_XPOS_FOR_YZAXIS_G58]; break;
// 			}
			switch( coord_no )
			{
			default:
			case 59: fTempOffset = p->fParam[SAutoTeachMultiOrgParam::PARAM_V_XPOS_FOR_YZAXIS_G59]; break;	// 세로 D-Type
			case 58: fTempOffset = p->fParam[SAutoTeachMultiOrgParam::PARAM_V_XPOS_FOR_YZAXIS_G58]; break;	// 세로 D-Type
			}

			if( pMultiOriginData->hMultiOrigin[coord_index].bReverseXY[objectno] == FALSE ) {
				fXPos = fBasePos + fTempOffset;
			} else {
				fXPos = fBasePos - fTempOffset;
			}

			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 X%.3f Y%.3f", fXPos, fYOffset );
		}
		step = 2610;
		break;

		SEND_CMD_MDA( step, 2610, 2620, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 2620, 2640 )

	case 2640:
		{
			double	fZPos = 0.0;
			if( pMultiOriginData->hMultiOrigin[coord_index].bReverseXY[objectno] == FALSE ) {
				fZPos = p->fParam[SAutoTeachMultiOrgParam::PARAM_V_ZPOS_FOR_ZAXIS];
			} else {
				fZPos = p->fParam[SAutoTeachMultiOrgParam::PARAM_V_ZPOS_FOR_ZAXIS_REVERSE];
			}
			
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 Z%.3f", fZPos );
		}
		step = 2650;
		break;

		SEND_CMD_MDA( step, 2650, 2660, szCommandBuffer_ ) 
		MOVE_DNE_MDA( step, 2660, 2670 )

		// Z축 측정 
	case 2670:
		{
			double	fApproach = -0.01;
			double	fBack = 0.001;
			int		measure_count = (int)p->fParam[SAutoTeachMultiOrgParam::PARAM_MEASURE_COUNT];
			double	f1st_max_distance	= p->fParam[SAutoTeachMultiOrgParam::PARAM_1ST_MAX_DISTANCE] * -1.0;
			double	f2nd_measure_offset	= p->fParam[SAutoTeachMultiOrgParam::PARAM_2ST_MEASURE_OFFSET];
			int		move_spd = (int)p->fParam[SAutoTeachMultiOrgParam::PARAM_MOVESPEED_FOR_MEAS_POS];

			PAMotion->DO_MEASURE( FALSE,
				pa::AXIS_Z, 
				fApproach, 
				fBack,
				move_spd,
				measure_count, 
				f1st_max_distance, 
				f2nd_measure_offset );
		}
		step = 2680;
		break;
	case 2680:
		if( PAMotion->MotionDone( CPAAsyncComm::CMD_RND_DO_MEASURE, TRUE ) == TRUE ) {
			step = 2690;
		}
		break;
		// 측정 결과 저장 
	case 2690:
		PAMotion->GET_MEASURE_RESULT();

		fZOffset = TO_G54(pa::AXIS_Z, CPAAsyncComm::F_TEMP_MEASURE_RESULT);

		strLog.Format( _T("z-axis result : %.5f"), fXOffset );
		writeLog_AutoCal( strLog, TRUE );
		step = 2700;
		break;

		SEND_CMD_MDA( step, 2700, 2710, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 2710, 3000 )

		//////////////////////////////////////////////////////////////////////////
		// 측정 결과를 hMeasure... 에 저장 
		//////////////////////////////////////////////////////////////////////////
	case 3000:
		{
			double fdX = 0.0;
			double fdY = fYOffset - pMultiOriginData->hMultiOrigin[coord_index].fOffset[objectno][1];
			if( pMultiOriginData->hMultiOrigin[coord_index].bReverseXY[objectno] == FALSE ) {
				fdX = fXOffset - ( p->fParam[SAutoTeachMultiOrgParam::PARAM_V_MEASURE_BASEPOS_XAXIS] );
			} else {
				fdX = fXOffset - ( p->fParam[SAutoTeachMultiOrgParam::PARAM_V_MEASURE_BASEPOS_XAXIS] * -1.0 );
			}
			double fdZ = (fZOffset - ( fObjectDiameter / 2.0 )) - pMultiOriginData->hMultiOrigin[coord_index].fOffset[objectno][2];

			strLog.Format( _T("x-offset = %.5f"), fdX ); writeLog_AutoCal( strLog, TRUE );
			strLog.Format( _T("y-offset = %.5f"), fdY ); writeLog_AutoCal( strLog, TRUE );
			strLog.Format( _T("z-offset = %.5f"), fdZ ); writeLog_AutoCal( strLog, TRUE );

			//////////////////////////////////////////////////////////////////////////
			//
			//////////////////////////////////////////////////////////////////////////
			if( pMultiOriginData->hMultiOrigin[coord_index].bReverseXY[objectno] == TRUE ) {
				fdX *= -1.0;
				fdY *= -1.0;
			}

			//////////////////////////////////////////////////////////////////////////
			// 2017.04.27 
			// 각 좌표값의 범위를 확인 한다 
			//////////////////////////////////////////////////////////////////////////
			{
				double	fMin = pMultiOriginData->fOffset_Min_;
				double	fMax = pMultiOriginData->fOffset_Max_;
				BOOL	bError = FALSE;
				CString	strErrMsg;
				CString strTemp;
				strErrMsg.Format( _T("") );
				if( fdX < fMin || fdX > fMax ) {
					bError = TRUE;
					strTemp.Format( _T("X-Axis (%.3f. %.3f~%.3f)\n"), fdX, fMin, fMax );
					strErrMsg += strTemp;
				}
				if( fdY < fMin || fdY > fMax ) {
					bError = TRUE;
					strTemp.Format( _T("Y-Axis (%.3f. %.3f~%.3f)\n"), fdY, fMin, fMax );
					strErrMsg += strTemp;
				}
				if( fdZ < fMin || fdZ > fMax ) {
					bError = TRUE;
					strTemp.Format( _T("Z-Axis (%.3f. %.3f~%.3f)\n"), fdZ, fMin, fMax );
					strErrMsg += strTemp;
				}
				if( bError == TRUE ) {
					strTemp.Format( _T("RB[%d]\n"), objectno+1 ); 
					strErrMsg = strTemp + strErrMsg;
				}

				if( bError == TRUE ) 
				{
					throw CPException( ERR_PNC, PNC_ERR_MULTIORG_RESULT_OUTOFRANGE, (LPCTSTR)strErrMsg );
				}
			}
			//////////////////////////////////////////////////////////////////////////

			pMultiOriginData->hMultiOrigin[coord_index].fOffset[objectno][3] = fdX;
			pMultiOriginData->hMultiOrigin[coord_index].fOffset[objectno][4] = fdY;
			pMultiOriginData->hMultiOrigin[coord_index].fOffset[objectno][5] = fdZ;
		}

		// 종료 
		step = 0;
		break;
	}

	return (BOOL)( step == 0 ? TRUE : FALSE );
}

//////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////
// step : 58000 ~ 59999
void pa::CPThread::doAutoCal_SingleAbutmentCoordinateOffset()
{
	static int		TOOL_NO = 0;
	static double	F_RESULT_XL[100];
	static double	F_RESULT_XR[100];
	static double	F_X_CENTER;
	static double	F_RESULT_Z[100];
	static double	F_RESULT_Y[100];
	static int		MEASURE_COUNT = 0;
	static double	AAXIS_POS = 0.0;
	pa::SAutoCalSingleAbutmentCoordinateOffsetParam* pPARAM = pa::PPAStatus->GetAutoCalSingleAbutmentCoordOffsetParam();
	int& step = nStep_[RUNMODE_RUN];
	int	 ntemp = 0;
	CString strLog;

	ASSERT( pPARAM );

	switch( step )
	{
	case 58000:
		strLog.Format( _T("start. single abntment auto cal. x,y,z-axis") );
		writeLog_AutoCal( strLog, FALSE );

		TOOL_NO = 0;
		F_X_CENTER = 0.0;
		pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable = 0;
		step = 58010;
		break;

	case 58010:
		for( int i = 0; i<pa::COORD_NUM; i++ ) {
			pa::PAMotion->RCFG( (pa::EN_COORDINATE)i );
			Sleep( 10 );
		}
		step = 58020;
		break;

		//////////////////////////////////////////////////////////////////////////
		// 통전용 툴을 잡는다
	case 58020:
		TOOL_NO = (int)( pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_TOOL_NO] );
		step = ( TOOL_NO == pa::PPAStatus->GetPAStatus()->nCurrentToolNo ) ? 58090 : 58030;
		break;

	case 58030:
		doAutoCal_Prepare( TRUE, TOOL_NO );
		step = 58040;
		break;
	case 58040:
		if( doAutoCal_Prepare( FALSE, TOOL_NO ) == TRUE ) {
			step = 58090;
		}
		break;

		//////////////////////////////////////////////////////////////////////////
		// 2017.08.22. 툴 길이 보정 여부를 확인해서, 안되어 있을 경우 M207 매크로를 호출 한다 
	case 58090:
		if( pa::PPAStatus->GetPAStatus()->nToolLengthUpdateFlag == 0 ) {
			step = 58092;
		} else {
			step = 58100;
		}
		break;
		SEND_CMD_MDA( step, 58092, 58094, "M207" )
		MOVE_DNE_MDA( step, 58094, 58100 )

		//////////////////////////////////////////////////////////////////////////
		// XYZAB 축을 대기 위치로 이동한다 
	case 58100:
		doAutlCal_MoveReadyPos( TRUE );
		step = 58110;
		break;
	case 58110:
		if( doAutlCal_MoveReadyPos( FALSE ) == TRUE ) {
			step = 58120;
		}
		break;

		//////////////////////////////////////////////////////////////////////////
		// 케이블 연결 메시지 박스를 띄운다. 
	case 58120:
		{
			CAutoCalDlg::SHOW_DLG();
			int sel = CAutoCalDlg::WAIT_FOR_SELECT();
			CAutoCalDlg::HIDE_DLG();
			if( sel == IDOK ) {
				pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable = 1;
			}
			else {
				pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable = 2;
			}
		}
		step = 58130;
		break;

		//////////////////////////////////////////////////////////////////////////
		// 통전 케이블 연결을 기다 린다 
	case 58130:
		if( pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable != 0 ) {
			if( pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable == 1 ) {
				step = 58200;	// 작업 진행  
			} else {
				step = 0;		// 작업 취소 
				changeRunMode( RUNMODE_STOP, TRUE );
			}
		}
		break;

	case 58200:
		step = 58300;
		break;

		//////////////////////////////////////////////////////////////////////////
		// X축 왼편. A축을 0-360까지 회전하면서 측정후 평균을 구한다 
		//////////////////////////////////////////////////////////////////////////
	case 58300:
		MEASURE_COUNT = 0;
		AAXIS_POS = 0.0;
		step = 58310;
		break;
	case 58310:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 X%.3f Y%.3f",
			pPARAM[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_XPOS_FOR_XAXIS_MEAS], 
			pPARAM[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_YPOS_FOR_XAXIS_MEAS] );
		step = 58320;
		break;
		SEND_CMD_MDA( step, 58320, 58330, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 58330, 58340 )
	case 58340:
		{
			double f = pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_ZPOS_FOR_XAXIS_MEAS];
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 Z%.3f", f );
		}
		step = 58350;
		break;
		SEND_CMD_MDA( step, 58350, 58360, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 58360, 58370 )
	case 58370:
		{
			int		measure_count = (int)(pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_MEASURE_COUNT]);
			double	f1st_max_distance = (pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_1ST_MAX_DISTANCE])*-1.0;
			double	f2st_measure_offset = (pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_2ST_MEASURE_OFFSET]);
			int		move_spd = (pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_MOVESPEED_FOR_MEAS_POS]);

			PAMotion->DO_MEASURE( FALSE,
				pa::AXIS_X,
				-0.01, 0.001, 
				move_spd,
				measure_count,
				f1st_max_distance,
				f2st_measure_offset );
		}
		Sleep( 500 );
		step = 58380;
		break;
	case 58380:
		if( PAMotion->MotionDone( CPAAsyncComm::CMD_RND_DO_MEASURE, TRUE ) == TRUE ) {
			step = 58390;
		}
		break;
		// 측정 결과 저장 
	case 58390:
		PAMotion->GET_MEASURE_RESULT();
		F_RESULT_XL[MEASURE_COUNT] = CPAAsyncComm::F_TEMP_MEASURE_RESULT;
		step = 58400;
		break;
	case 58400:
		MEASURE_COUNT += 1;
		AAXIS_POS += pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_ROTATION_ANGLE];
	//	if( AAXIS_POS > 360.0 ) {
		if( AAXIS_POS > 359.999 ) {
			//////////////////////////////////////////////////////////////////////////
			// 결과 저장. 평균 값을 0번째 index에 저장한다 
			double fAvg = 0.0;
			for( int i = 0; i<MEASURE_COUNT; i++ ) {
				fAvg += F_RESULT_XL[i];
			}
			fAvg = fAvg / MEASURE_COUNT;
			F_RESULT_XL[0] = fAvg;	
			//////////////////////////////////////////////////////////////////////////
			step = 58500;
		} else {
			step = 58410;
		}
		break;
	case 58410:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 A%.3f", AAXIS_POS );
		step = 58420;
		break;
		SEND_CMD_MDA( step, 58420, 58430, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 58430, 58440 )
	case 58440:
		step = 58370;
		break;
	
		//////////////////////////////////////////////////////////////////////////
		// X축 오른편. A축을 0-360까지 회전하면서 측정후 평균을 구한다 
		//////////////////////////////////////////////////////////////////////////
		// 측정 시작. 대기 위치로 이동 
		SEND_CMD_MDA( step, 58500, 58510, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 58510, 58520 )
		SEND_CMD_MDA( step, 58520, 58530, "G00 G90 G53 A0" )
		MOVE_DNE_MDA( step, 58530, 58540 )

	case 58540:
		MEASURE_COUNT = 0;
		AAXIS_POS = 0;
		step = 58600;
		break;

	case 58600:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 X%.3f Y%.3f",
			pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_XPOS_FOR_XAXIS_MEAS] * -1.0,
			pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_YPOS_FOR_XAXIS_MEAS] );
		step = 58610;
		break;
		SEND_CMD_MDA( step, 58610, 58620, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 58620, 58630 )
	case 58630:
		{
			double f = pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_ZPOS_FOR_XAXIS_MEAS];
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 Z%.3f", f );
		}
		step = 58640;
		break;
		SEND_CMD_MDA( step, 58640, 58650, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 58650, 58660 )
	case 58660:
		{
			int		measure_count = (int)(pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_MEASURE_COUNT]);				//1; //5;
			double	f1st_max_distance = (pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_1ST_MAX_DISTANCE]);		//10.0;
			double	f2st_measure_offset = (pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_2ST_MEASURE_OFFSET]) * -1.0;	//-1.0;
			int		move_spd = (pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_MOVESPEED_FOR_MEAS_POS]);

			PAMotion->DO_MEASURE( FALSE,
				pa::AXIS_X,
				0.01, -0.001,
				move_spd,
				measure_count,
				f1st_max_distance,
				f2st_measure_offset );
		}
		Sleep( 500 );
		step = 58662;
		break;
	case 58662:
		if( PAMotion->MotionDone( CPAAsyncComm::CMD_RND_DO_MEASURE, TRUE ) == TRUE ) {
			step = 58670;
		}
		break;
		// 측정 결과 저장 
	case 58670:
		PAMotion->GET_MEASURE_RESULT();
		F_RESULT_XR[MEASURE_COUNT] = CPAAsyncComm::F_TEMP_MEASURE_RESULT;
		step = 58700;
		break;
	case 58700:
		MEASURE_COUNT += 1;
		AAXIS_POS += pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_ROTATION_ANGLE];
	//	if( AAXIS_POS > 360.0 ) {
		if( AAXIS_POS > 359.999 ) {
			//////////////////////////////////////////////////////////////////////////
			// 결과 저장. 평균 값을 0번째 index에 저장한다 
			double fAvg = 0.0;
			for( int i = 0; i<MEASURE_COUNT; i++ ) {
				fAvg += F_RESULT_XR[i];
			}
			fAvg = fAvg / MEASURE_COUNT;
			F_RESULT_XR[0] = fAvg;

			F_X_CENTER = (F_RESULT_XL[0] + F_RESULT_XR[0]) / 2.0;
			//////////////////////////////////////////////////////////////////////////
			step = 58800;
		} else {
			step = 58710;
		}
		break;
	case 58710:
		sprintf_s( szCommandBuffer_, 256, "F00 G90 G53 A%.3f", AAXIS_POS );
		step = 58720;
		break;
		SEND_CMD_MDA( step, 58720, 58730, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 58730, 58740 )
	case 58740:
		step = 58660;
		break;

		//////////////////////////////////////////////////////////////////////////
		// Y축 측정 
		//////////////////////////////////////////////////////////////////////////
//	case 58800:
		SEND_CMD_MDA( step, 58800, 58810, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 58810, 58820 )
		SEND_CMD_MDA( step, 58820, 58830, "G00 G90 G53 A0" )
		MOVE_DNE_MDA( step, 58830, 58840 )

	case 58840:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 X%.3f Y%.3f",
			F_X_CENTER,
			pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_YPOS_FOR_YAXIS_MEAS_G53] );
		step = 58850;
		break;
		SEND_CMD_MDA( step, 58850, 58860, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 58860, 58870 )
	case 58870:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 Z%.3f", 
			pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_ZPOS_FOR_YAXIS_MEAS] );
		step = 58880;
		break;
		SEND_CMD_MDA( step, 58880, 58890, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 58890, 58900 )
	case 58900:
		{
			int		measure_count = (int)(pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_MEASURE_COUNT]);				//1; //5;
			double	f1st_max_distance = (pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_1ST_MAX_DISTANCE])*-1.0;			//-10.0;
			double	f2st_measure_offset = (pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_2ST_MEASURE_OFFSET]);			//1.0;
			int		move_spd = (pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_MOVESPEED_FOR_MEAS_POS]);

			if( measure_count < 5 ) {
				measure_count = 5;
			}

			PAMotion->DO_MEASURE( FALSE,
				pa::AXIS_Y,
				-0.01, 0.001,
				move_spd,
				measure_count,
				f1st_max_distance,
				f2st_measure_offset );
		}
		Sleep( 500 );
		step = 58902;
		break;
	case 58902:
		if( PAMotion->MotionDone( CPAAsyncComm::CMD_RND_DO_MEASURE, TRUE ) == TRUE ) {
			step = 58910;
		}
		break;
	case 58910:
		PAMotion->GET_MEASURE_RESULT();
		F_RESULT_Y[0] = CPAAsyncComm::F_TEMP_MEASURE_RESULT;
		step = 58920;
		break;

		SEND_CMD_MDA( step, 58920, 58930, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 58930, 58940 )
		SEND_CMD_MDA( step, 58940, 58950, "G00 G90 G53 A0" )
		MOVE_DNE_MDA( step, 58950, 59000 )

		//////////////////////////////////////////////////////////////////////////
		// Z축 측정 
		//////////////////////////////////////////////////////////////////////////
	case 59000:
		MEASURE_COUNT = 0;
		AAXIS_POS = 0;
		step = 59010;
		break;
	case 59010:
		{
// 			double y = pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_YPOS_FOR_ZAXIS_MEAS];
// 			sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 X%.3f Y%.3f",
// 				F_X_CENTER,
// 				y );
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 X%.3f", F_X_CENTER );
		}
		step = 59012;
		break;
		SEND_CMD_MDA( step, 59012, 59014, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 59014, 59020 )

	case 59020:
		{
 			double y = pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_YPOS_FOR_ZAXIS_MEAS];
			sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 Y%.3f", y );
		}
		step = 59022;
		break;
		SEND_CMD_MDA( step, 59022, 59024, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 59024, 59040 )

	case 59040:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 Z%.3f",
			pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_ZPOS_FOR_ZAXIS_MEAS] );
		step = 59050;
		break;
		SEND_CMD_MDA( step, 59050, 59060, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 59060, 59070 )
	case 59070:
		{
			int		measure_count = (int)(pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_MEASURE_COUNT]);				//1; //5;
			double	f1st_max_distance = (pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_1ST_MAX_DISTANCE])*-1.0; //-10.0;
			double	f2st_measure_offset = (pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_2ST_MEASURE_OFFSET]);	//1.0;
			int		move_spd = (pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_MOVESPEED_FOR_MEAS_POS]);

			PAMotion->DO_MEASURE( FALSE,
				pa::AXIS_Z,
				-0.01, 0.001,
				move_spd,
				measure_count,
				f1st_max_distance,
				f2st_measure_offset );
		}
		Sleep( 500 );
		step = 59080;
		break;
	case 59080:
		if( PAMotion->MotionDone( CPAAsyncComm::CMD_RND_DO_MEASURE, TRUE ) == TRUE ) {
			step = 59090;
		}
		break;
		// 측정 결과 저장 
	case 59090:
		PAMotion->GET_MEASURE_RESULT();
		F_RESULT_Z[MEASURE_COUNT] = CPAAsyncComm::F_TEMP_MEASURE_RESULT;
		step = 59100;
		break;
	case 59100:
		MEASURE_COUNT += 1;
		AAXIS_POS += pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_ROTATION_ANGLE];
		if( AAXIS_POS > 359.999 ) {
			//////////////////////////////////////////////////////////////////////////
			// 결과 저장. 평균 값을 0번째 index에 저장한다 
			double fAvg = 0.0;
			for( int i = 0; i<MEASURE_COUNT; i++ ) {
				fAvg += F_RESULT_Z[i];
			}
			fAvg = fAvg / MEASURE_COUNT;
			F_RESULT_Z[0] = fAvg;
			//////////////////////////////////////////////////////////////////////////
			step = 59200; 
		} else {
			step = 59110;
		}
		break;

	case 59110:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G53 A%.3f", AAXIS_POS );
		step = 59120;
		break;
		SEND_CMD_MDA( step, 59120, 59130, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 59130, 59140 )
	case 59140:
		step = 59070;
		break;

		SEND_CMD_MDA( step, 59200, 59210, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 59210, 59220 )
		SEND_CMD_MDA( step, 59220, 59230, "G00 G90 G53 X0 Y0" )
		MOVE_DNE_MDA( step, 59230, 59240 )
		SEND_CMD_MDA( step, 59240, 59250, "G00 G90 G53 A0" )
		MOVE_DNE_MDA( step, 59250, 59300 )

	case 59300:
		{
			// X축 Coordinate Offset 적용
			double fTempX = ( F_RESULT_XL[0] + F_RESULT_XR[0] ) / 2.0;
			double fTempY = ( F_RESULT_Y[0] - (pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_TOOL_DIAMETER]/2.0) ) + 28.0;	// Y축 원점위치를 28만큼 이동 

			pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G54][pa::AXIS_X] = fTempX;
			pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G55][pa::AXIS_X] = fTempX;
			pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G56][pa::AXIS_X] = fTempX;
			pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G57][pa::AXIS_X] = fTempX;
			pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G58][pa::AXIS_X] = fTempX;
			pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G59][pa::AXIS_X] = fTempX;

			pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G54][pa::AXIS_Y] = fTempY;
			pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G55][pa::AXIS_Y] = fTempY;
			pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G56][pa::AXIS_Y] = fTempY;
			pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G57][pa::AXIS_Y] = fTempY;
			pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G58][pa::AXIS_Y] = fTempY;
			pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G59][pa::AXIS_Y] = fTempY;

			PAMotion->WCFG( pa::COORD_G54, pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G54] );
			PAMotion->WCFG( pa::COORD_G55, pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G55] );
			PAMotion->WCFG( pa::COORD_G56, pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G56] );
			PAMotion->WCFG( pa::COORD_G57, pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G57] );
			PAMotion->WCFG( pa::COORD_G58, pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G58] );
			PAMotion->WCFG( pa::COORD_G59, pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G59] );

			// Z축 Origin Offset 적용 
			double ROUND_BAR = ( F_RESULT_XL[1] - F_RESULT_XR[1] ) - pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_TOOL_DIAMETER];
			double fTempZ = F_RESULT_Z[0] - (ROUND_BAR / 2.0);	// F_RESULT_Z[0]는 G53 기준. 측정된 가공물 센터 위치 
			double fCoordinateG54Z = pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G54][pa::AXIS_Z];
			double fTempZOffset	= fTempZ - pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G54][pa::AXIS_Z];
			double fNewZOffset	= pa::PConfig->pConfig_->fOptionData[pa::OPTION_ZAXIS_ORIGIN_OFFSET] + fTempZOffset;
			pa::PConfig->pConfig_->fOptionData[pa::OPTION_ZAXIS_ORIGIN_OFFSET] = fNewZOffset;
			PAMotion->WZOO( fNewZOffset );
		}
		step = 59310;
		break;
		
	case 59310:
		strLog.Format( _T("stop measure. x,y,z-axis") );
		writeLog_AutoCal( strLog, FALSE );
		changeRunMode( RUNMODE_STOP, TRUE );
		step = 0;
		break;
	}
}

// DS200-4WAS 모델의 A축 수평 측정 
void pa::CPThread::doAutoCal_SingleAbutmentCoordinateOffset_A()
{
	static int		TOOL_NO = 0;
	static double	F_RESULT[2];
	static double	AXIS_OFFSET;
	static int		MEASURE_COUNT = 0;
	pa::SAutoCalSingleAbutmentCoordinateOffsetParam* pPARAM = pa::PPAStatus->GetAutoCalSingleAbutmentCoordOffsetParam();
	int& step = nStep_[RUNMODE_RUN];
	CString strLog;

	ASSERT( pPARAM );

	switch( step )
	{
	case 60000:
		strLog.Format( _T("start. single abntment auto cal. a-axis") );
		writeLog_AutoCal( strLog, FALSE );

		TOOL_NO = 0;
		F_RESULT[0] = F_RESULT[1] = 0.0;
		AXIS_OFFSET = 0.0;
		MEASURE_COUNT = 0;
		pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable = 0;
		step = 60010;
		break;

	case 60010:
		for( int i = 0; i<pa::COORD_NUM; i++ ) {
			pa::PAMotion->RCFG( (pa::EN_COORDINATE)i );
			Sleep( 10 );
		}
		step = 60020;
		break;

		//////////////////////////////////////////////////////////////////////////
		// 통전용 툴을 잡는다
	case 60020:
		TOOL_NO = (int)( pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_TOOL_NO] );
		step = ( TOOL_NO == pa::PPAStatus->GetPAStatus()->nCurrentToolNo ) ? 60090 : 60030;
		break;

	case 60030:
		doAutoCal_Prepare( TRUE, TOOL_NO );
		step = 60040;
		break;
	case 60040:
		if( doAutoCal_Prepare( FALSE, TOOL_NO ) == TRUE ) {
		//	step = 60100;
			step = 60090;
		}
		break;

		//////////////////////////////////////////////////////////////////////////
		// 2017.08.22. 툴 길이 보정 여부를 확인해서, 안되어 있을 경우 M207 매크로를 호출 한다 
	case 60090:
		if( pa::PPAStatus->GetPAStatus()->nToolLengthUpdateFlag == 0 ) {
			step = 60092;
		} else {
			step = 60100;
		}
		break;
		SEND_CMD_MDA( step, 60092, 60094, "M207" )
		MOVE_DNE_MDA( step, 60094, 60100 )

		//////////////////////////////////////////////////////////////////////////
		// XYZAB 축을 대기 위치로 이동한다 
	case 60100:
		doAutlCal_MoveReadyPos( TRUE );
		step = 60110;
		break;
	case 60110:
		if( doAutlCal_MoveReadyPos( FALSE ) == TRUE ) {
			step = 60120;
		}
		break;

		//////////////////////////////////////////////////////////////////////////
		// 케이블 연결 메시지 박스를 띄운다 
	case 60120:
		{
			CAutoCalDlg::SHOW_DLG();
			int sel = CAutoCalDlg::WAIT_FOR_SELECT();
			CAutoCalDlg::HIDE_DLG();
			if( sel == IDOK ) {
				pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable = 1;
			}
			else {
				pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable = 2;
			}
		}
		step = 60130;
		break;

		//////////////////////////////////////////////////////////////////////////
		// 통전 케이블 연결을 기다 린다 
	case 60130:
		if( pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable != 0 ) {
			if( pa::PPAStatus->GetThreadState()->nAutoCal_ConnectedCable == 1 ) {
				step = 60200;	// 작업 진행  
			} else {
				step = 0;		// 작업 취소 
				changeRunMode( RUNMODE_STOP, TRUE );
			}
		}
		break;

		//////////////////////////////////////////////////////////////////////////
		// 측정 시작. 대기 위치로 이동 
		//////////////////////////////////////////////////////////////////////////
		SEND_CMD_MDA( step, 60200, 60210, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 60210, 60220 )
		SEND_CMD_MDA( step, 60220, 60230, "G00 G90 G54 A0" )
		MOVE_DNE_MDA( step, 60230, 60300 )
// 		SEND_CMD_MDA( step, 60240, 60250, "G00 G90 G54 X0 Y0" )
// 		MOVE_DNE_MDA( step, 60250, 60300 )

		// 첫번째 측정 X- 위치 (오른쪽)
	case 60300:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 X%.3f Y%.3f", 
			pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_XPOS_FOR_AAXIS_MEAS]*-1.0,
			pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_YPOS_FOR_AAXIS_MEAS] );
		step = 60310;
		break;
		SEND_CMD_MDA( step, 60310, 60320, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 60320, 60330 )
	case 60330:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 Z%.3f",
			pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_ZPOS_FOR_AAXIS_MEAS] );
		step = 60340;
		break;
		SEND_CMD_MDA( step, 60340, 60350, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 60350, 60360 )
	case 60360:
		// 측정 
		{
			int		measure_count = (int)(pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_MEASURE_COUNT]);				//1; //5;
			if( measure_count < 5 ) {
				measure_count = 5;
			}

			PAMotion->DO_MEASURE( FALSE, 
				pa::AXIS_Z, 
				-0.01, 0.001, 
				(int)(pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_MOVESPEED_FOR_MEAS_POS]), 
				measure_count, //(int)(pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_MEASURE_COUNT]), 
				(pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_1ST_MAX_DISTANCE])*-1.0,
				(pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_2ST_MEASURE_OFFSET]) );
			Sleep( 300 );
		}
		step = 60370;
		break;
	case 60370:
		if( PAMotion->MotionDone( CPAAsyncComm::CMD_RND_DO_MEASURE, TRUE ) == TRUE ) {
			step = 60380;
		}
		break;
	case 60380:
		// 측정 결과 저장 
		PAMotion->GET_MEASURE_RESULT();
		F_RESULT[0] = TO_G54( pa::AXIS_Z, CPAAsyncComm::F_TEMP_MEASURE_RESULT );
		strLog.Format( _T("result : %.5f"), F_RESULT[0] );
		writeLog_AutoCal( strLog, TRUE );
		if( fabs( F_RESULT[0] ) < 0.001 ) {
			step = 60330;	// 다시 측정 (측정 오류)
		} else {
			step = 60390;
		}
		break;
		
		// Z-Up
		SEND_CMD_MDA( step, 60390, 60400, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 60400, 60420 )

		// 두번째 측정 X+ (왼쪽)
	case 60420:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 X%.3f Y%.3f", 
			pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_XPOS_FOR_AAXIS_MEAS],
			pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_YPOS_FOR_AAXIS_MEAS] );
		step = 60430;
		break;
		SEND_CMD_MDA( step, 60430, 60440, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 60440, 60450 )
	case 60450:
		sprintf_s( szCommandBuffer_, 256, "G00 G90 G54 Z%.3f",
			pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_ZPOS_FOR_AAXIS_MEAS] );
		step = 60460;
		break;
		SEND_CMD_MDA( step, 60460, 60470, szCommandBuffer_ )
		MOVE_DNE_MDA( step, 60470, 60480 )
	case 60480:
		// 측정 
		{
			int		measure_count = (int)(pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_MEASURE_COUNT]);				//1; //5;
			if( measure_count < 5 ) {
				measure_count = 5;
			}

			PAMotion->DO_MEASURE( FALSE, 
				pa::AXIS_Z, 
				-0.01, 0.001, 
				(int)(pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_MOVESPEED_FOR_MEAS_POS]), 
				measure_count, //(int)(pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_MEASURE_COUNT]), 
				(pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_1ST_MAX_DISTANCE])*-1.0,
				(pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_2ST_MEASURE_OFFSET]) );
			Sleep( 300 );
		}
		step = 60490;
		break;
	case 60490:
		if( PAMotion->MotionDone( CPAAsyncComm::CMD_RND_DO_MEASURE, TRUE ) == TRUE ) {
			step = 60500;
		}
		break;
	case 60500:
		// 측정 결과 저장 
		PAMotion->GET_MEASURE_RESULT();
		F_RESULT[1] = TO_G54( pa::AXIS_Z, CPAAsyncComm::F_TEMP_MEASURE_RESULT );
		strLog.Format( _T("result : %.5f"), F_RESULT[1] );
		writeLog_AutoCal( strLog, TRUE );
		if( fabs( F_RESULT[1] ) < 0.001 ) {
			step = 60480;	// 다시 측정 (측정 오류)
		} else {
			step = 60510;
		}
		break;

		// Z-Up
		SEND_CMD_MDA( step, 60510, 60520, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 60520, 60600 )

		//////////////////////////////////////////////////////////////////////////
		// 측정 결과 저장 
	case 60600:
		{
			double E23 = F_RESULT[1];
			double D23 = F_RESULT[0];
			if( fabs(E23-D23) > 0.0001 ) {	// 2016.11.18
				double E5  = pPARAM->fParam[pa::SAutoCalSingleAbutmentCoordinateOffsetParam::PARAM_XPOS_FOR_AAXIS_MEAS];
				double D5  = E5*-1.0; //fAMeasureXPos_*-1.0;
				AXIS_OFFSET= atan((E23-D23) / (E5-D5)) * 180.0 / 3.14159265358979;
			}
			else {
				AXIS_OFFSET= 0.0;
			}

			strLog.Format( _T("offset : %.5f"), AXIS_OFFSET );
			writeLog_AutoCal( strLog, TRUE );

			double ftemp = pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G54][pa::AXIS_A] + AXIS_OFFSET;
			pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G54][pa::AXIS_A] = ftemp;
			pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G55][pa::AXIS_A] = ftemp;
			pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G56][pa::AXIS_A] = ftemp;
			pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G57][pa::AXIS_A] = ftemp;
			pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G58][pa::AXIS_A] = ftemp;
			pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G59][pa::AXIS_A] = ftemp;

			PAMotion->WCFG( pa::COORD_G54, pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G54] );
			PAMotion->WCFG( pa::COORD_G55, pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G55] );
			PAMotion->WCFG( pa::COORD_G56, pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G56] );
			PAMotion->WCFG( pa::COORD_G57, pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G57] );
			PAMotion->WCFG( pa::COORD_G58, pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G58] );
			PAMotion->WCFG( pa::COORD_G59, pa::PConfig->pConfig_->fCoordOffset[pa::COORD_G59] );
		}
		step = 60610;
		break;

	case 60610:
		if( fabs(AXIS_OFFSET) < 0.002 ) {
			writeLog_AutoCal( _T("stop measure"), FALSE );
			step = 60700; // complete
		}
		else {
			MEASURE_COUNT += 1;
			strLog.Format( _T("retry measure : count is %d"), MEASURE_COUNT );
			writeLog_AutoCal( strLog, FALSE );
			if( MEASURE_COUNT >= 10 ) {
				// 10회 이상 측정해도 수렴하지 않으면 에러 !
// 				strLog.Format( _T("measure error !!!") );
// 				AfxMessageBox( strLog, MB_OK|MB_ICONERROR );
// 				writeLog_AutoCal( strLog, TRUE );
// 				step = 0;
// 				changeRunMode( RUNMODE_STOP, TRUE );

				// 10회 이상 측정해도 수렴하지 않으면 에러 !
				strLog.Format( _T("measure error !!!") );
				//AfxMessageBox( strLog, MB_OK|MB_ICONERROR );
				writeLog_AutoCal( strLog, TRUE );

				CString strErrMsg;
				strErrMsg.Format( _T("Auto calibration. measure fail.") );
				throw CPException( ERR_PNC, PNC_ERR_AUTOCAL_MEASURE_FAIL, (LPCTSTR)strErrMsg );
				step = 0;
			}
			else {
				strLog.Format( _T("retry measure : %d"), MEASURE_COUNT );
				writeLog_AutoCal( strLog, TRUE );
				step = 60200;	// retry 
			}

		}
		break;

		//////////////////////////////////////////////////////////////////////////
		// x, y, z 축을 회피 하고, 회전축을 원래대로...
		SEND_CMD_MDA( step, 60700, 60710, "G00 G90 G53 Z0" )
		MOVE_DNE_MDA( step, 60710, 60720 )

		SEND_CMD_MDA( step, 60720, 60730, "G00 G90 G53 X0 Y0" )
		MOVE_DNE_MDA( step, 60730, 60740 )

		SEND_CMD_MDA( step, 60740, 60750, "G00 G90 G54 A0 B0" )
		MOVE_DNE_MDA( step, 60750, 60800 )

	case 60800:
		strLog.Format( _T("stop measure. x-axis") );
		writeLog_AutoCal( strLog, FALSE );
		step = 0;
		changeRunMode( RUNMODE_STOP, TRUE );
		break;
	}
}

//////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////

// 62000 ~ 62999
// 선택된 툴에 대해, 
// 입력된 회수 만큼 반복 
void pa::CPThread::doATCTest()
{
	static int TOOL_NO = 0;
	static int DELAY = 0;
	static char* P_CMD[] = { "T1", "T2", "T3", "T4", "T5", "T6", "T7", "T8", "T9", "T10", "T11", "T12" };
	int& step = nStep_[RUNMODE_RUN];
	CString strLog;

	switch( step )
	{
	case 62000:
		strLog.Format( _T("start atc test") );
		writeLog_AutoCal( strLog, FALSE );
		TOOL_NO = 0;
		pa::PPAStatus->GetThreadState()->nATCTest_WorkCount = 0;
		// 툴을 가지고 있으면, 갔다 놓는다 
		step = pa::PPAStatus->GetPAStatus()->nCurrentToolNo != 0 ? 62010 : 62100;
		break;
		SEND_CMD_MDA( step, 62010, 62020, "M148" )
		MOVE_DNE_MDA( step, 62020, 62100 )

	case 62100:
		if( pa::PPAStatus->GetThreadState()->nATCTest_MeasureCount <= pa::PPAStatus->GetThreadState()->nATCTest_WorkCount ) {
			step = 62800;
		} else {
			step = 62110;
		}
		break; 

	case 62110:
		if( pa::PPAStatus->GetThreadState()->bATCTest_EnaTool[TOOL_NO] == TRUE ) 
		{
			strLog.Format( _T("ATCTest. Get Tool %d"), TOOL_NO+1 );
			writeLog_AutoCal( strLog, FALSE );
			DELAY = 5;
			step = 62120;
		}
		else 
		{
			step = 62300;
		}
		break;

		SEND_CMD_MDA( step, 62120, 62130, P_CMD[TOOL_NO] )
		MOVE_DNE_MDA( step, 62130, 62140 )

	case 62140:
		if( DELAY-- < 0 ) {
			step = 62200;
		}
		break;

	case 62200:
		// 데이터 저장 
		{
			int i = TOOL_NO;
			int j = pa::PPAStatus->GetThreadState()->nATCTest_WorkCount;
			double f = pa::PPAStatus->GetPAStatus()->fCurrentToolLenght + pa::PConfig->pConfig_->fOptionData[OPTION_ZAXIS_ORIGIN_OFFSET];
			pa::PPAStatus->GetThreadState()->fATCTest_MeasureResult[i][j] = f; 
			strLog.Format( _T("=> %.3f"), f);
			writeLog_AutoCal( strLog, TRUE );
		}
		step = 62300;
		break;
	case 62300:
		TOOL_NO += 1;
		if( TOOL_NO >= pa::TOOL_NUM ) {
			TOOL_NO = 0;
			pa::PPAStatus->GetThreadState()->nATCTest_WorkCount += 1;
		}
		step = 62100;
		break;

		SEND_CMD_MDA( step, 62800, 62810, "M148" )
		MOVE_DNE_MDA( step, 62810, 62900 )

	case 62900:
		strLog.Format( _T("stop atc test") );
		writeLog_AutoCal( strLog, FALSE );
		step = 0;
		changeRunMode( RUNMODE_STOP, TRUE );
	}
}


//////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////

void pa::CPThread::ERROR_PROC( CPException& e )
{
// 	if( PPAStatus->GetRunMode() == pa::RUNMODE_ERROR )
// 	{
// 		return ;
// 	}

// 	EnterCriticalSection( &cs_ );

	//////////////////////////////////////////////////////////////////////////
	// 에러가 난 라인 번호 저장
	// EMO 에러 플래그 사용하는 것으로 수정 
	// if( PAMotion->IsStopStreamMode() == FALSE ) 
	if( bIsEMOError_ == FALSE )
	{
		int nTemp = PPAStatus->GetThreadState()->nCurrentNCCodeStepNo;
		SET_ERROR_LINENO( PPAStatus->GetThreadState()->nCurrentNCCodeStepNo );
		pa::CPAMotion::STREAM_MODE_ERROR = TRUE;
		Sleep( 500 );

		//////////////////////////////////////////////////////////////////////////
		// 2016.09.27
// 		CString strDbg;
// 		strDbg.Format( _T("ERROR_PROC():SET_ERROR_LINE(%d)\n"), nTemp );
// 		TRACE( strDbg );
		//////////////////////////////////////////////////////////////////////////
	}
	//////////////////////////////////////////////////////////////////////////

	PPAStatus->GetThreadState()->bCheckStatus = FALSE;

	//////////////////////////////////////////////////////////////////////////
	if( e.hErr==ERR_RND_CMD && e.nErrCode == 12 )
	{
		// error code 12 is ERR_TOOL_BOX_DETECTED
	}

	//////////////////////////////////////////////////////////////////////////
	// WMAXL, WMINL 동작중 Timeout 에러와 PowerOff는 무시 한다 
// 	if( PPAAsyncComm[0]->B_IS_RUNNING_COMPLETE[CPAAsyncComm::CMD_WMAXL] || PPAAsyncComm[0]->B_IS_RUNNING_COMPLETE[CPAAsyncComm::CMD_WMINL] )
// 	{
// 		if( ( e.hErr == ERR_TIMEOUT ) || ( e.hErr == ERR_RND_CMD && e.nErrCode == -1600 ) ) 
// 		{
// 			PPAStatus->GetThreadState()->bCheckStatus = TRUE;
// 			return ;
// 		}
// 	}

	//////////////////////////////////////////////////////////////////////////
	//
	if( ( e.hErr == ERR_RND_CMD ) &&		// RND Command 에러 
		( e.nErrCode == 10 || e.nErrCode == 14 || e.nErrCode == 18 || e.nErrCode == 19 ) )				// Tool Broken 에러 (Get Tool 에러는 툴이 없는 것으로 그냥 멈춘다)
	{
		nToolErrorHandlingCode_ = PConfig->pConfig_->nToolErrorOccure_HandlingCode;
		bIsToolError_ = TRUE;
	}

	//////////////////////////////////////////////////////////////////////////
	// Tool 에러일 경우, 따로 처리 해야 함 
	//////////////////////////////////////////////////////////////////////////

	if( bIsToolError_ == TRUE )
	{
		int nToolNo = PPAStatus->GetPAStatus()->nCurrentToolNo;
		PTool->SetToolErrCode( nToolNo, e.nErrCode );
		PTool->SaveToolUsingTime( nToolNo );

		// 현재 라인 번호 저장 
// 		int nCurrNCFileIndex = PNCFileMgr->GetCurrentWorkNCFileIndex();
// 		int nTempLineNo = 0;
// 		if( nCurrNCFileIndex != -1 ) {
// 			// 현재 라인 번호 저장 
// 			nTempLineNo = PPAStatus->GetThreadState()->nCurrentNCCodeStepNo;
// 			PPAStatus->SetNCFileMachiningLine( PPAStatus->GetThreadState()->nCurrentNCCodeStepNo, TRUE );
// 		}
		if( nErrorLineNo_ != 0 ) {
			// 2016.09.26. 에러 라인을 기반으로 이전 툴 체인지 라인을 찾아 저장하도록 수정 
			/*
			// 에러가 발생한 라인 번호 저장 
			PPAStatus->SetNCFileMachiningLine( nErrorLineNo_, TRUE );
			*/
			int nccode_stepno = PPAStatus->GetThreadState()->SEARCH_LAST_USED_TOOL_LINENO( nErrorLineNo_ );
			PNCFile->SetWorkLine( nccode_stepno );
			PPAStatus->SetNCFileMachiningLine( nccode_stepno, TRUE );
		}

		errorProc( e );
	}
	else
	{
		// 최근 에러 코드 저장 
		PAMotion->SetLastErrorInfo( e.hErr, e.nErrCode );
		//////////////////////////////////////////////////////////////////////////
		// 2017.08.23 에러가 발생한 라인번호 저장 
		//	Timeout 에러일 경우, 라인번호를 변경하지 않는다 
		if( !(e.hErr == ERR_TIMEOUT && 
			 (e.nErrCode == CPAAsyncComm::CMD_RND_STATUS ||
			  e.nErrCode == CPAAsyncComm::CMD_RND_STATE ) ) )
		{
			if( nErrorLineNo_ != 0 ) // 2018.08.23. 에러 라인이 0일 경우, 저장하지 않는다 
			{
				PPAStatus->SetNCFileMachiningLine( nErrorLineNo_, TRUE );
			}
		}
		//////////////////////////////////////////////////////////////////////////
		errorProc( e );
	}

	PPAStatus->GetThreadState()->bCheckStatus = TRUE;

// 	LeaveCriticalSection( &cs_ );
}

//////////////////////////////////////////////////////////////////////////

// pa 제어기의 상태를 로그로 남긴다 
void pa::CPThread::logging_pa_status()
{
	EnterCriticalSection( &cs_ );

	CString strLog;
	pa::SPAStatus* p = pa::PPAStatus->GetPAStatus();

	strLog.Format( _T("[PA Controller Status]") ); writeLog_AutoCal( strLog, FALSE );

	strLog.Format( _T("md_code : %d"), p->nMDCode ); writeLog_AutoCal( strLog, TRUE );
	strLog.Format( _T("gpl_error_code : %d"), p->nGPLErrorCode ); writeLog_AutoCal( strLog, TRUE );
	strLog.Format( _T("run_status : %d"), p->nRunStatus );

	strLog.Format( _T("position : %.3f %.3f %.3f %.3f %.3f"), p->fPosition[0], p->fPosition[1], p->fPosition[2], p->fPosition[3], p->fPosition[4] ); writeLog_AutoCal( strLog, TRUE );
	p->get_input_str( strLog ); writeLog_AutoCal( strLog, TRUE );
	p->get_output_str( strLog ); writeLog_AutoCal( strLog, TRUE );

	strLog.Format( _T("servo_power : %d"), p->nServoPower ); writeLog_AutoCal( strLog, TRUE );
	strLog.Format( _T("servo_home_state : %d"), p->nServoHomeState ); writeLog_AutoCal( strLog, TRUE );
	strLog.Format( _T("servo_error_state : %d"), p->nServoErrorState ); writeLog_AutoCal( strLog, TRUE );

	strLog.Format( _T("z_ready_state : %d"), p->nZReadyState ); writeLog_AutoCal( strLog, TRUE );
	
	strLog.Format( _T("current_tool_no : %d"), p->nCurrentToolNo ); writeLog_AutoCal( strLog, TRUE );
	strLog.Format( _T("current_coordinate_no : %d"), p->nCurrentCoordinateNo ); writeLog_AutoCal( strLog, TRUE );
	strLog.Format( _T("current_tool_length : %.3f"), p->fCurrentToolLenght ); writeLog_AutoCal( strLog, TRUE );

	strLog.Format( _T("io_board_connect : %d"), p->nIO_Board_Status ); writeLog_AutoCal( strLog, TRUE );
	strLog.Format( _T("spindle_board_connect : %d"), p->nSpindle_Board_Status ); writeLog_AutoCal( strLog, TRUE );

	strLog.Format( _T("spindle_run : %d"), p->nSpindleRun ); writeLog_AutoCal( strLog, TRUE ); 
	strLog.Format( _T("spindle_speed : %d"), p->nSpindleSpeed ); writeLog_AutoCal( strLog, TRUE );

	strLog.Format( _T("motor_override : %d"), p->nMotorOverride ); writeLog_AutoCal( strLog, TRUE );
	strLog.Format( _T("motor_feedrate : %d"), p->nMotorFeedrate ); writeLog_AutoCal( strLog, TRUE );
	strLog.Format( _T("motor_feedrate_with_override : %d"), p->nMotorFeedrateWithOverride ); writeLog_AutoCal( strLog, TRUE );

	strLog.Format( _T("rnd_error_code : %d"), p->nRndErrorCode ); writeLog_AutoCal( strLog, TRUE ); 

	// status code, line number는 사용하지 않는다  
// 	strLog.Format( _T("stream_status_code : %d"), p->nStreamStatusCode ); writeLog_AutoCal( strLog, FALSE );
// 	strLog.Format( _T("stream_line_number : %d"), p->nStreamLineNumber ); writeLog_AutoCal( strLog, FALSE );
	strLog.Format( _T("stream_buffer_count : %d"), p->nStreamBufferCount );											// 버퍼링된 라인의 개수 
	writeLog_AutoCal( strLog, TRUE );		
	strLog.Format( _T("current_nccode_step_no : %d - %d"), pa::PPAStatus->GetThreadState()->nCurrentNCCodeStepNo, nErrorLineNo_ );		// 현재 가공중인 라인의 번호 
	writeLog_AutoCal( strLog, TRUE );

	PPAStatus->GetPAStatus()->nLineNumber = 0;

	// 모터 상태 업로드 
	//	- 응답 받는 부분에서 로그를 남긴다 
	//	- 응답을 못 받는 현사이 있어서, 일단 스킵 한다
// 	PAMotion->RND_MSC();

	logging_tool_status();

	LeaveCriticalSection( &cs_ );
}

void pa::CPThread::logging_tool_status()
{
	CString strLog;

	strLog.Format( _T("[Tool Status]") ); writeLog_AutoCal( strLog, FALSE );

	for( int i = 1; i<MAX_TOOL_NUM; i++ ) {
		CTimeSpan tmsCur(pa::PTool->GetToolData(i)->dwUsingTime);
		CTimeSpan tmsMax(pa::PTool->GetToolData(i)->dwMaximumTime);
		int h, m, s;
		h = tmsCur.GetTotalHours();
		m = tmsCur.GetMinutes();
		s = tmsCur.GetSeconds();
		strLog.Format( _T("tool[%d] -> Err(%d) Rate(%.1f) Using(%d:%02d:%02d)"), 
			i, 
			pa::PTool->GetToolData(i)->dwErrCode,
			pa::PTool->GetToolData(i)->fUsingRate,
			h, m, s );
		writeLog_AutoCal( strLog, TRUE );
	}
}


// ---------------------------------------- Get ITEM ----------------------------------------

BOOL pa::CPThread::GetItemFromAutoLoaderSlot( BOOL bResetStep, int itemNumber )
{
	static int step = 0;
	static int returnStep = 0;
	static BOOL hasRescan = FALSE;
	static int slotIndex = -1;

	step = bResetStep ? 1 : step;

	switch( step )
	{
	case 1:
		hasRescan = FALSE;
		step = 50;
		break;

	// Do `Work Space` cleaning before proceeding.
	case 50:
		if ( PPAStatus->GetPAStatus()->nCurrentToolNo != 0 ) {
			PAMotion->toolReturn_148();
			step = 51;
		} else {
			step = 60;
		}
		break;
	MOVE_DNE_Mxxx( step, 51, 60, CPAAsyncComm::CMD_RND_M148 )
	case 60:
		if ( !PPAStatus->GetThreadState()->bIsDemoMode_ && !PPAStatus->GetPAStatus()->bInput[pa::IN20016_AutoLoader_PNC_Sensing_Item] ) {
			PAMotion->workSpaceClean_787( 0 );
			step = 61;
		} else {
			step = 100;
		}
		break;
	MOVE_DNE_Mxxx( step, 61, 100, CPAAsyncComm::CMD_M787 )
	
	case 100:
		slotIndex  = PAutoLoader->GetSlotIndexFromItemNumber( itemNumber );

		if ( slotIndex == -1 ) {
			step = 7770;
		} else {
			step = 200;
		}
		break;

	case 200: 
		PAMotion->AL_MoveBlockSensingPosition_M753( FALSE, slotIndex );
		step = 201;
		break;
	MOVE_DNE_Mxxx( step, 201, 202, CPAAsyncComm::CMD_M753 )

	case 202:
		if ( PAutoLoader->IsItemSensing() ) {
			if ( PAutoLoader->IsThereSlotData() ) {
				PAMotion->AL_MoveDiskBarcodeReadingPosition_M754( FALSE, slotIndex );
				step = 203;	
			} else {
				step = 300;
			}
		} else {
			step = 7770;
		}
		break;
	MOVE_DNE_Mxxx( step, 203, 204, CPAAsyncComm::CMD_M754 )

	case 204:
		if ( PAutoLoader->VerifyWorkingPiece(slotIndex) ) {
			step = 300;
		} else {
			step = 7770;
		}
		break;

	case 300:
		PAutoLoader->SetBlockState( slotIndex, BLOCK_STATE_RUNNING );
		PAMotion->getItemFromCassette_751( FALSE, slotIndex );
		PAutoLoader->SetAutoLoaderHandItemNumber( itemNumber );
		step = 301;
		break;
	MOVE_DNE_Mxxx( step, 301, 400, CPAAsyncComm::CMD_M751 )

	case 400:
		GetItemFromAutoLoaderHand( TRUE );
		step = 401;
		break;
	case 401:
		if ( GetItemFromAutoLoaderHand( FALSE ) ) {
			step = 99999;
		}
		break;

	case 7770: {
		EN_AUTOLOADER_FAILURE_OPTION failureOption = PAutoLoader->GetRetryOption();

		// If the working piece is not valid, retry.
		switch(failureOption) {
			case AUTOLOADER_UP_ONE:
				// TODO: maybe enable?
				// throw CPException( ERR_PNC, PNC_ERR_AL_NO_VALID_ITEM_REQUESTED, _T("There is no valid item requested.") );
				PPAStatus->SetNCFileState( NCFILE_STATE_ERROR, TRUE );
				step = 0;
				break;
			case AUTOLOADER_RESCAN:
				step = 9990;
				returnStep = 100;
				break;
			default :
				// TODO: maybe enable?
				// throw CPException( ERR_PNC, PNC_ERR_AL_NO_VALID_ITEM_REQUESTED, _T("There is no valid item requested.") );
				PPAStatus->SetNCFileState( NCFILE_STATE_ERROR, TRUE );
				step = 0;
				break;
		}
		break;
	}

	case 9990:
		if ( hasRescan ) {
			// TODO: maybe enable?
			// throw CPException( ERR_PNC, PNC_ERR_AL_NO_VALID_ITEM_REQUESTED, _T("There is no valid item requested.") );
			PPAStatus->SetNCFileState( NCFILE_STATE_ERROR, TRUE );
			step = 0;
			break;
		}
		doAutoloaderRescan( TRUE );
		step = 9991;
		break;
	case 9991:
		if ( doAutoloaderRescan( FALSE ) ) {
			hasRescan = TRUE;
			step = returnStep;
			returnStep = 0;
		}
		break;

	case 99999:
		step = 0;
		break;
	}

	return (BOOL)( step == 0 );
}

BOOL pa::CPThread::GetItemFromAutoLoaderHand( BOOL bResetStep )
{
	static int step = 0;

	step = bResetStep ? 100 : step;

	switch( step )
	{
	case 100:
		MoveItemFromAutoLoaderHandToItemPasser( TRUE );
		step = 101;
		break;
	case 101:
		if ( MoveItemFromAutoLoaderHandToItemPasser( FALSE ) ) {
			GetItemFromItemPasser( TRUE );
			step = 102;
		}
		break;
	case 102:
		if ( GetItemFromItemPasser( FALSE ) ) {
			step = 99999;
		}
		break;

	case 99999:
		step = 0;
		break;
	}

	return (BOOL)( step == 0 );
}

BOOL pa::CPThread::GetItemFromItemPasser( BOOL bResetStep )
{
	static int step = 0;

	step = bResetStep ? 100 : step;

	switch( step )
	{
	case 100:
		PAMotion->workSpaceUngrip_913();
		step = 101;
		break;
	MOVE_DNE_Mxxx( step, 101, 102, CPAAsyncComm::CMD_M913 )

	case 102:
		PAMotion->itemPasserMoveToWorkPosition_784();
		step = 103;
		break;
	MOVE_DNE_Mxxx( step, 103, 104, CPAAsyncComm::CMD_M784 )

	case 104:
		PAutoLoader->SetWorkSpaceItemNumber( PAutoLoader->GetItemPasserItemNumber() );
		PAutoLoader->SetWorkIndex( PAutoLoader->GetSlotIndexFromItemNumber( PAutoLoader->GetWorkSpaceItemNumber() ) );
		PAMotion->itemPasserDown_780();
		step = 105;
		break;
	MOVE_DNE_Mxxx( step, 105, 106, CPAAsyncComm::CMD_M780 )
	
	case 106:
		PAMotion->itemPasserUngrip_782();
		step = 107;
		break;
	MOVE_DNE_Mxxx( step, 107, 108, CPAAsyncComm::CMD_M782 )
	
	case 108:
		PAMotion->itemPasserUp_779();
		step = 109;
		break;
	MOVE_DNE_Mxxx( step, 109, 110, CPAAsyncComm::CMD_M779 )

	case 110:
		PAutoLoader->SetItemPasserItemNumber( -1 );
		PAMotion->workSpaceDoubleGrip_914();
		step = 111;
		break;
	MOVE_DNE_Mxxx( step, 111, 99999, CPAAsyncComm::CMD_M914 )

	case 99999:
		step = 0;
		break;
	}

	return (BOOL)( step == 0 );
}

BOOL pa::CPThread::GetItem( BOOL bResetStep, int itemNumber )
{
	static int step = 0;
	static int returnStep = 0;
	static int isBlockUnloading = 0;

	step = bResetStep ? 100 : step;

	switch( step )
	{
	case 100:
		// Item Passer and Work Space are holding onto a same item.
		if ( IsItemPasserWorkSpaceTogether() ) {
			if ( PAutoLoader->GetWorkSpaceItemPasserJointItemNumber() == itemNumber ) {
				SeparateItemPasserToWorkSpace( TRUE );
				step = 110;
			} else {
				SeparateWorkSpaceToItemPasser( TRUE );
				step = 120;
			}
		} else {
			step = 190;
		}
		break;
	case 110:
		if ( SeparateItemPasserToWorkSpace( FALSE ) ) {
			step = 190;
		}
		break;
	case 120:
		if ( SeparateWorkSpaceToItemPasser( FALSE ) ) {
			step = 190;
		}
		break;
	case 190:
		if ( PAMotion->IsItemInWorkSpace() ) {
			if ( itemNumber == PAutoLoader->GetWorkSpaceItemNumber() ) {
				step = 191;
			} else {
				step = 9990;
				returnStep = 400;
			}
		} else {
			step = 200;
		}
		break;
	case 191:
		PAMotion->workSpaceGrip_912();
		step = 192;
		break;
	MOVE_DNE_Mxxx( step, 192, 8880, CPAAsyncComm::CMD_M912 )


	case 200: {
		pa::CPThread::IS_ALH_IP_TOGETHER isTogether = IsAutoLoaderHandItemPasserTogether();
		if ( isTogether == NOT_TOGETHER ) {
			step = 290;
		} else {
			isBlockUnloading = isTogether == TOGETHER_UNLOADING;
			if ( PAutoLoader->GetItemPasserAutoLoaderHandJointItemNumber() == itemNumber ) {
				SeparateAutoLoaderHandToItemPasser( TRUE, isBlockUnloading );
				step = 210;
			} else {
				SeparateItemPasserToAutoLoaderHand( TRUE, isBlockUnloading );
				step = 220;
			}
		}
		break;
	}
	case 210:
		if ( SeparateAutoLoaderHandToItemPasser( FALSE, isBlockUnloading ) ) {
			step = 290;
		}
		break;
	case 220:
		if ( SeparateItemPasserToAutoLoaderHand( FALSE, isBlockUnloading ) ) {
			step = 290;
		}
		break;
	case 290:
		if ( PAMotion->IsItemInItemPasser() ) {
			if ( itemNumber == PAutoLoader->GetItemPasserItemNumber() ) {
				GetItemFromItemPasser( TRUE );
				step = 291;
			} else {
				step = 9990;
				returnStep = 400;
			}
		} else {
			step = 300;
		}
		break;
	case 291:
		if ( GetItemFromItemPasser( FALSE ) ) {
			step = 8880;
		}
		break;


	case 300:
		if ( PAMotion->IsItemInAutoLoaderHand() ) {
			if ( itemNumber == PAutoLoader->GetAutoLoaderHandItemNumber() ) {
				GetItemFromAutoLoaderHand( TRUE );
				step = 301;
			} else {
				step = 9990;
				returnStep = 400;
			}
		} else {
			step = 400;
		}
		break;
	case 301:
		if ( GetItemFromAutoLoaderHand( FALSE ) ) {
			step = 99999;
		}
		break;


	case 400:
		GetItemFromAutoLoaderSlot( TRUE, itemNumber );
		step = 401;
		break;
	case 401:
		if ( GetItemFromAutoLoaderSlot( FALSE, itemNumber ) ) {
			step = 99999;
		}
		break;


	case 9990:
		ReturnItem( TRUE );
		step = 9991;
		break;
	case 9991:
		if ( ReturnItem( FALSE ) ) {
			step = returnStep;
			returnStep = 0;
		}
		break;


	// Clean up AutoLoader Hand and Item Passer after item is located in the Work Space.
	case 8880:
		ReturnItemExceptWorkSpace( TRUE );
		step = 8881;
		break;
	case 8881:
		if ( ReturnItemExceptWorkSpace( FALSE ) ) {
			step = 99999;
		}
		break;

	case 99999:
		step = 0;
		break;
	}

	return (BOOL)( step == 0 );
}


// ---------------------------------------- RETURN ITEM ----------------------------------------

BOOL pa::CPThread::ReturnItemFromAutoLoaderHand( BOOL bResetStep )
{
	static int step = 0;
	static int slotIndex = -1;

	step = bResetStep ? 100 : step;

	switch( step )
	{
	case 100: {
		int itemNumber = PAutoLoader->GetAutoLoaderHandItemNumber();
		slotIndex = PAutoLoader->GetSlotIndexFromItemNumber( itemNumber );

		if ( slotIndex == -1 ) {
			step = 9990;
		} else {
			// Need to check if AL hand is in the right position.
			step = PPAStatus->GetPAStatus()->bInput[pa::IN20030_AutoLoader_ROT_ARM_ToPNC]  ? 200 : 300;
		}
		break;
	}

	case 200:
		PAMotion->itemPasserUngrip_782();
		step = 201;
		break;
	MOVE_DNE_Mxxx( step, 201, 202, CPAAsyncComm::CMD_M782 )

	case 202:
		PAMotion->autoLoaderHandToCasettePosition_786( 1 );
		step = 203;
		break;
	MOVE_DNE_Mxxx( step, 203, 300, CPAAsyncComm::CMD_M786 )

	case 300:
		PAMotion->AL_MoveBlockSensingPosition_M753( FALSE, slotIndex );
		step = 301;
		break;
	MOVE_DNE_Mxxx( step, 301, 302, CPAAsyncComm::CMD_M753 )

	case 302:
		if ( PAutoLoader->IsItemSensing() ) {
			PAutoLoader->RecordSlotExistance( slotIndex );
			step = (PAutoLoader->IsThereSlotData() == TRUE) ? 1000 : 9990;
		} else {
			PAMotion->putItemToCassette_752( slotIndex );
			step = 2001;
		}
		break;

	case 1000:
		PAMotion->AL_MoveDiskBarcodeReadingPosition_M754( FALSE, slotIndex );
		step = 1001;
		break;
	MOVE_DNE_Mxxx( step, 1001, 1002, CPAAsyncComm::CMD_M754 )

	case 1002:
		PAutoLoader->RecordSlotData( slotIndex );
		PAutoLoader->RemoveDuplicateBlockStates( slotIndex );
		step = 9990;
		break;

	MOVE_DNE_Mxxx( step, 2001, 2002, CPAAsyncComm::CMD_M752 )
	case 2002:
		if ( PAutoLoader->IsThereSlotData() == TRUE ) {
			PAutoLoader->SetBlockState( slotIndex, BLOCK_STATE_BEFORE );
		} else {
			PAutoLoader->SetBlockState( slotIndex, BLOCK_STATE_COMPLETE );
		}
		PAutoLoader->SetAutoLoaderHandItemNumber( -1 );
		step = 99999;
		break;

	case 9990:
		PlaceItemOnAnEmptySlotFromAutoLoaderHand( TRUE );
		step = 9991;
		break;
	case 9991:
		if ( PlaceItemOnAnEmptySlotFromAutoLoaderHand( FALSE ) ) {
			step = 99999;
		}
		break;

	case 99999:
		step = 0;
		break;
	}

	return (BOOL)( step == 0 );
}

BOOL pa::CPThread::ReturnItemFromItemPasser( BOOL bResetStep )
{
	static int step = 0;

	step = bResetStep ? 100 : step;

	switch( step )
	{
	case 100:
		MoveItemFromItemPasserToAutoLoaderHand( TRUE );
		step = 101;
		break;
	case 101:
		if ( MoveItemFromItemPasserToAutoLoaderHand( FALSE ) ) {
			ReturnItemFromAutoLoaderHand( TRUE );
			step = 102;
		}
		break;
	case 102:
		if ( ReturnItemFromAutoLoaderHand( FALSE ) ) {
			step = 99999;
		}
		break;

	case 99999:
		step = 0;
		break;
	}

	return (BOOL)( step == 0 );
}

BOOL pa::CPThread::ReturnItemFromWorkSpace( BOOL bResetStep )
{
	static int step = 0;

	step = bResetStep ? 100 : step;

	switch( step )
	{
	case 100:
		MoveItemFromWorkSpaceToItemPasser( TRUE );
		step = 101;
		break;
	case 101:
		if ( MoveItemFromWorkSpaceToItemPasser( FALSE ) ) {
			ReturnItemFromItemPasser( TRUE );
			step = 102;
		}
		break;
	case 102:
		if ( ReturnItemFromItemPasser( FALSE) ) {
			step = 99999;
		}
		break;

	case 99999:
		step = 0;
		break;
	}

	return (BOOL)( step == 0 );
}

BOOL pa::CPThread::ReturnItem( BOOL bResetStep )
{
	static int step = 0;
	static int slotIndex = -1;
	static int isBlockUnloading = 0;

	step = bResetStep ? 100 : step;

	switch( step )
	{
	case 100: {
		pa::CPThread::IS_ALH_IP_TOGETHER isTogether = IsAutoLoaderHandItemPasserTogether();
		if ( isTogether == NOT_TOGETHER ) {
			step = 102;
		} else {

			isBlockUnloading = isTogether == TOGETHER_UNLOADING;
			SeparateItemPasserToAutoLoaderHand( TRUE, isBlockUnloading );
			step = 101;
		}
	}
	case 101:
		if ( SeparateItemPasserToAutoLoaderHand( FALSE, isBlockUnloading ) ) {
			step = 102;
		}
		break;
	case 102:
		if ( PAMotion->IsItemInAutoLoaderHand() ) {
			ReturnItemFromAutoLoaderHand( TRUE );
			step = 103;
		} else {
			step = 200;
		}
		break;
	case 103:
		if ( ReturnItemFromAutoLoaderHand( FALSE ) ) {
			step = 200;
		}
		break;

	case 200:
		if ( IsItemPasserWorkSpaceTogether() ) {
			// Item Passer and Work Space are holding onto a same item.
			SeparateWorkSpaceToItemPasser( TRUE );
			step = 201;
		} else {
			step = 202;
		}
		break;
	case 201:
		if ( SeparateWorkSpaceToItemPasser( FALSE ) ) {
			step = 202;
		}
		break;
	case 202:
		if ( PAMotion->IsItemInItemPasser() ) {
			ReturnItemFromItemPasser( TRUE );
			step = 203;
		} else {
			step = 300;
		}
		break;
	case 203:
		if ( ReturnItemFromItemPasser( FALSE ) ) {
			step = 300;
		}
		break;

	case 300:
		if ( PAMotion->IsItemInWorkSpace() ) {
			MoveReadyPosWrapper( TRUE );
			step = 301;
		} else {
			step = 99999;
		}
		break;
	case 301:
		if ( MoveReadyPosWrapper( FALSE ) ) {
			ReturnItemFromWorkSpace( TRUE );
			step = 302;
		}
		break;
	case 302:
		if ( ReturnItemFromWorkSpace( FALSE ) ) {
			step = 99999;
		}
		break;

	case 99999:
		step = 0;
		break;
	}

	return (BOOL)( step == 0 );
}

BOOL pa::CPThread::ReturnItemExceptWorkSpace( BOOL bResetStep )
{
	static int step = 0;
	static int slotIndex = -1;
	static int isBlockUnloading = 0;

	step = bResetStep ? 100 : step;

	switch( step )
	{
	case 100: {
		pa::CPThread::IS_ALH_IP_TOGETHER isTogether = IsAutoLoaderHandItemPasserTogether();
		if ( isTogether == NOT_TOGETHER ) {
			step = 102;
		} else {

			isBlockUnloading = isTogether == TOGETHER_UNLOADING;
			SeparateItemPasserToAutoLoaderHand( TRUE, isBlockUnloading );
			step = 101;
		}
		break;
	}
	case 101:
		if ( SeparateItemPasserToAutoLoaderHand( FALSE, isBlockUnloading ) ) {
			step = 102;
		}
		break;
	case 102:
		if ( PAMotion->IsItemInAutoLoaderHand() ) {
			ReturnItemFromAutoLoaderHand( TRUE );
			step = 103;
		} else {
			step = 200;
		}
		break;
	case 103:
		if ( ReturnItemFromAutoLoaderHand( FALSE ) ) {
			step = 200;
		}
		break;

	case 200:
		if ( PAMotion->IsItemInItemPasser() ) {
			ReturnItemFromItemPasser( TRUE );
			step = 201;
		} else {
			step = 99999;
		}
		break;
	case 201:
		if ( ReturnItemFromItemPasser( FALSE ) ) {
			step = 99999;
		}
		break;

	case 99999:
		step = 0;
		break;
	}

	return (BOOL)( step == 0 );
}

BOOL pa::CPThread::PlaceItemOnAnEmptySlotFromAutoLoaderHand( BOOL bResetStep )
{
	static int step = 0;
	static int returnStep = 0;
	static BOOL hasRescan = FALSE;
	static int emptySlotIndex = -1;

	step = bResetStep ? 1 : step;

	switch( step )
	{
	case 1:
		hasRescan = FALSE;
		step = 100;
		break;
	
	case 100:
		emptySlotIndex = PAutoLoader->GetEmptySlotIndex();
		if ( emptySlotIndex == -1 ) {
			step = 9990;
			returnStep = 100;
		} else {
			step = 200;
		}
		break;

	case 200: 
		PAMotion->AL_MoveBlockSensingPosition_M753( FALSE, emptySlotIndex );
		step = 201;
		break;
	MOVE_DNE_Mxxx( step, 201, 202, CPAAsyncComm::CMD_M753 )

	case 202:
		if ( PAutoLoader->IsItemSensing() ) {
			step = 9990;
			returnStep = 100;
		} else {
			PAMotion->putItemToCassette_752( emptySlotIndex );
			step = 203;
		}
		break;
	MOVE_DNE_Mxxx( step, 203, 204, CPAAsyncComm::CMD_M752 )

	case 204:
		PAutoLoader->SetAutoLoaderHandItemNumber( -1 );
		
		if ( PAutoLoader->IsThereSlotData() == TRUE ) {
			PAutoLoader->SetBlockState( emptySlotIndex, BLOCK_STATE_BEFORE );
			step = 205;
		} else {
			PAutoLoader->SetBlockState( emptySlotIndex, BLOCK_STATE_COMPLETE );
			step = 99999;
		}
		break;

	case 205:
		if ( hasRescan ) {
			doAutoloaderBarcodeScan( TRUE );
			step = 206;
		} else {
			PAMotion->AL_MoveDiskBarcodeReadingPosition_M754( FALSE, emptySlotIndex );
			step = 301;
		}
		break;
	case 206:
		if ( doAutoloaderBarcodeScan( FALSE ) ) {
			hasRescanForRefill_ = TRUE;
			step = 99999;
		}
		break;

	MOVE_DNE_Mxxx( step, 301, 302, CPAAsyncComm::CMD_M754 )
	case 302:
		PAutoLoader->RecordSlotData( emptySlotIndex );
		PAutoLoader->RemoveDuplicateBlockStates( emptySlotIndex );
		step = 99999;
		break;

	case 9990:
		if ( hasRescan ) {
			PPAStatus->SetNCFileState( NCFILE_STATE_ERROR, TRUE );
			throw CPException( ERR_PNC, PNC_ERR_AL_NO_EMPTY_SLOT, _T("There is no empty AutoLoader slot.") );
			step = 0;
			break;
		}
		doAutoloaderExistanceScan( TRUE );
		step = 9991;
		break;
	case 9991:
		if ( doAutoloaderExistanceScan( FALSE ) ) {
			hasRescan = TRUE;
			step = returnStep;
			returnStep = 0;
		}
		break;

	case 99999:
		step = 0;
		break;
	}

	return (BOOL)( step == 0 );
}


// ---------------------------------------- Move ITEM ----------------------------------------

BOOL pa::CPThread::MoveItemFromItemPasserToAutoLoaderHand( BOOL bResetStep )
{
	static int step = 0;

	step = bResetStep ? 100 : step;

	switch( step )
	{
	case 100:
		PAMotion->moveItemPasserToExchangePosition_783( 1 );
		step = 101;
		break;
	MOVE_DNE_Mxxx( step, 101, 102, CPAAsyncComm::CMD_M783 )
	
	case 102:
		PAMotion->autoLoaderHandUngrip_778();
		step = 103;
		break;
	MOVE_DNE_Mxxx( step, 103, 104, CPAAsyncComm::CMD_M778 )

	case 104:
		PAMotion->autoLoaderHandToExchangePosition_785( 1 );
		PAutoLoader->SetAutoLoaderHandItemNumber( PAutoLoader->GetItemPasserItemNumber() );
		step = 105;
		break;
	MOVE_DNE_Mxxx( step, 105, 106, CPAAsyncComm::CMD_M785 )

	case 106:
		PAMotion->itemPasserUngrip_782();
		step = 107;
		break;
	MOVE_DNE_Mxxx( step, 107, 108, CPAAsyncComm::CMD_M782 )

	case 108:
		PAMotion->autoLoaderHandGrip_777();
		step = 109;
		break;
	MOVE_DNE_Mxxx( step, 109, 110, CPAAsyncComm::CMD_M777 )

	case 110:
		PAMotion->autoLoaderHandToCasettePosition_786( 1 );
		step = 111;
		break;
	MOVE_DNE_Mxxx( step, 111, 112, CPAAsyncComm::CMD_M786 )

	case 112:
		PAutoLoader->SetItemPasserItemNumber( -1 );
		step = 99999;
		break;

	case 99999:
		step = 0;
		break;
	}

	return (BOOL)( step == 0 );
}

BOOL pa::CPThread::MoveItemFromWorkSpaceToItemPasser( BOOL bResetStep )
{
	static int step = 0;

	step = bResetStep ? 100 : step;

	switch( step )
	{
	case 100:
		PAMotion->workSpaceUngrip_913();
		step = 101;
		break;
	MOVE_DNE_Mxxx( step, 101, 102, CPAAsyncComm::CMD_M913 )

	case 102:
		PAMotion->itemPasserUngrip_782();
		step = 103;
		break;
	MOVE_DNE_Mxxx( step, 103, 104, CPAAsyncComm::CMD_M782 )

	case 104:
		PAMotion->itemPasserMoveToWorkPosition_784();
		step = 105;
		break;
	MOVE_DNE_Mxxx( step, 105, 106, CPAAsyncComm::CMD_M784 )

	case 106:
		PAMotion->itemPasserDown_780();
		PAutoLoader->SetItemPasserItemNumber( PAutoLoader->GetWorkSpaceItemNumber() );
		step = 107;
		break;
	MOVE_DNE_Mxxx( step, 107, 108, CPAAsyncComm::CMD_M780 )
	
	case 108:
		PAMotion->itemPasserGrip_781();
		step = 109;
		break;
	MOVE_DNE_Mxxx( step, 109, 110, CPAAsyncComm::CMD_M781 )
	
	case 110:
		PAMotion->itemPasserUp_779();
		step = 111;
		break;
	MOVE_DNE_Mxxx( step, 111, 112, CPAAsyncComm::CMD_M779 )

	case 112:
		PAutoLoader->SetWorkSpaceItemNumber( -1 );
		PAutoLoader->SetWorkIndex( -1 );
		PAMotion->workSpaceGrip_912();
		step = 113;
		break;
	MOVE_DNE_Mxxx( step, 113, 99999, CPAAsyncComm::CMD_M912 )
	
	case 99999:
		step = 0;
		break;
	}

	return (BOOL)( step == 0 );
}

BOOL pa::CPThread::MoveItemFromAutoLoaderHandToItemPasser( BOOL bResetStep )
{
	static int step = 0;

	step = bResetStep ? 100 : step;

	switch( step )
	{
	case 100:
		PAMotion->itemPasserUngrip_782();
		step = 101;
		break;
	MOVE_DNE_Mxxx( step, 101, 102, CPAAsyncComm::CMD_M782 )

	case 102:
		PAMotion->moveItemPasserToExchangePosition_783( 0 );
		step = 103;
		break;
	MOVE_DNE_Mxxx( step, 103, 104, CPAAsyncComm::CMD_M783 )
	
	case 104:
		PAMotion->autoLoaderHandToExchangePosition_785( 0 );
		PAutoLoader->SetItemPasserItemNumber( PAutoLoader->GetAutoLoaderHandItemNumber() );
		step = 105;
		break;
	MOVE_DNE_Mxxx( step, 105, 106, CPAAsyncComm::CMD_M785 )

	case 106:
		PAMotion->itemPasserGrip_781();
		step = 107;
		break;
	MOVE_DNE_Mxxx( step, 107, 108, CPAAsyncComm::CMD_M781 )

	case 108:
		PAMotion->autoLoaderHandUngrip_778();
		step = 109;
		break;
	MOVE_DNE_Mxxx( step, 109, 110, CPAAsyncComm::CMD_M778 )

	case 110:
		PAMotion->autoLoaderHandToCasettePosition_786( 0 );
		PAutoLoader->SetAutoLoaderHandItemNumber( -1 );
		step = 111;
		break;
	MOVE_DNE_Mxxx( step, 111, 99999, CPAAsyncComm::CMD_M786 )

	case 99999:
		step = 0;
		break;
	}

	return (BOOL)( step == 0 );
}

BOOL pa::CPThread::SeparateWorkSpaceToItemPasser( BOOL bResetStep )
{
	static int step = 0;

	step = bResetStep ? 100 : step;

	switch( step )
	{
	case 100:
		PAMotion->workSpaceUngrip_913();
		step = 101;
		break;
	MOVE_DNE_Mxxx( step, 101, 102, CPAAsyncComm::CMD_M913 )

	case 102:
		PAMotion->itemPasserGrip_781();
		step = 103;
		break;
	MOVE_DNE_Mxxx( step, 103, 104, CPAAsyncComm::CMD_M781 )

	case 104:
		PAMotion->itemPasserUp_779();
		PAutoLoader->SetWorkSpaceItemNumber( -1 );
		PAutoLoader->SetWorkIndex( -1 );
		step = 105;
		break;
	MOVE_DNE_Mxxx( step, 105, 106, CPAAsyncComm::CMD_M779 )
	
	case 106:
		PAMotion->workSpaceGrip_912();
		step = 107;
		break;
	MOVE_DNE_Mxxx( step, 107, 108, CPAAsyncComm::CMD_M912 )

	case 108:	// TODO: This step may be unnecessary.
		PAMotion->MoveReadyPos();
		step = 99999;
		break;

	case 99999:
		step = 0;
		break;
	}

	return (BOOL)( step == 0 );
}

BOOL pa::CPThread::SeparateItemPasserToWorkSpace( BOOL bResetStep )
{
	static int step = 0;

	step = bResetStep ? 100 : step;

	switch( step )
	{
	case 100:
		PAMotion->itemPasserUngrip_782();
		step = 101;
		break;
	MOVE_DNE_Mxxx( step, 101, 102, CPAAsyncComm::CMD_M782 )
	
	case 102:
		PAMotion->itemPasserUp_779();
		PAutoLoader->SetItemPasserItemNumber( -1 );
		step = 103;
		break;
	MOVE_DNE_Mxxx( step, 103, 104, CPAAsyncComm::CMD_M779 )

	case 104:
		PAMotion->workSpaceDoubleGrip_914();
		step = 105;
		break;
	MOVE_DNE_Mxxx( step, 105, 106, CPAAsyncComm::CMD_M914 )

	case 106:	// TODO: This step may be unnecessary.
		PAMotion->MoveReadyPos();
		step = 99999;
		break;

	case 99999:
		step = 0;
		break;
	}

	return (BOOL)( step == 0 );
}

BOOL pa::CPThread::SeparateItemPasserToAutoLoaderHand( BOOL bResetStep, int isUnLoading )
{
	static int step = 0;

	step = bResetStep ? 100 : step;

	switch( step )
	{
	case 100:
		PAMotion->itemPasserUngrip_782();
		step = 101;
		break;
	MOVE_DNE_Mxxx( step, 101, 102, CPAAsyncComm::CMD_M782 )

	case 102:
		PAutoLoader->SetAutoLoaderHandItemNumber( PAutoLoader->GetItemPasserAutoLoaderHandJointItemNumber() );
		PAMotion->autoLoaderHandToCasettePosition_786( isUnLoading );
		PAutoLoader->SetItemPasserItemNumber( -1 );
		step = 103;
		break;
	MOVE_DNE_Mxxx( step, 103, 99999, CPAAsyncComm::CMD_M786 )

	case 99999:
		step = 0;
		break;
	}

	return (BOOL)( step == 0 );
}

BOOL pa::CPThread::SeparateAutoLoaderHandToItemPasser( BOOL bResetStep, int isUnLoading )
{
	static int step = 0;

	step = bResetStep ? 100 : step;

	switch( step )
	{
	case 100:
		PAutoLoader->SetItemPasserItemNumber( PAutoLoader->GetItemPasserAutoLoaderHandJointItemNumber() );
		PAMotion->itemPasserGrip_781();
		step = 101;
		break;
	MOVE_DNE_Mxxx( step, 101, 102, CPAAsyncComm::CMD_M781 )

	case 102:
		PAMotion->autoLoaderHandToCasettePosition_786( isUnLoading );
		PAutoLoader->SetAutoLoaderHandItemNumber( -1 );
		step = 103;
		break;
	MOVE_DNE_Mxxx( step, 103, 99999, CPAAsyncComm::CMD_M786 )

	case 99999:
		step = 0;
		break;
	}

	return (BOOL)( step == 0 );
}

BOOL pa::CPThread::MoveReadyPosWrapper( BOOL bResetStep )
{
	static int step = 0;

	step = bResetStep ? 100 : step;

	switch( step )
	{
	case 100:
		PAMotion->workSpaceGrip_912();
		step = 101;
		break;
	MOVE_DNE_Mxxx( step, 101, 102, CPAAsyncComm::CMD_M912 )

	case 102:
		PAMotion->MoveReadyPos();
		step = 99999;
		break;

	case 99999:
		step = 0;
		break;
	}

	return (BOOL)( step == 0 );
}

pa::CPThread::IS_ALH_IP_TOGETHER pa::CPThread::IsAutoLoaderHandItemPasserTogether()
{
	if ( PPAStatus->GetPAStatus()->bInput[pa::IN20030_AutoLoader_ROT_ARM_ToPNC]
	   && PPAStatus->GetPAStatus()->bInput[pa::IN20025_AutoLoader_EXT_ARM]
	   && PAMotion->IsItemInItemPasser() ) {
		// AutoLoader Hand and Item Passer are holding onto a same item
		double	xpos = pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_X];
		double	ypos = pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_Y];
		double	fxLoading = fabs( xpos - PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_BLOCK_LOADER][pa::AXIS_X] );
		double	fyLoading = fabs( ypos - PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_BLOCK_LOADER][pa::AXIS_Y] );
		double	fxUnloading = fabs( xpos - PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_BLOCK_UNLOADER][pa::AXIS_X] );
		double	fyUnloading = fabs( ypos - PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_BLOCK_UNLOADER][pa::AXIS_Y] );
		double offset = 1.0;

		int isBlockLoading = fxLoading < offset && fyLoading < offset;
		int isBlockUnloading = fxUnloading < offset && fyUnloading < offset;

		if ( isBlockLoading ) return TOGETHER_LOADING;
		if ( isBlockUnloading ) return TOGETHER_UNLOADING;
	}

	return NOT_TOGETHER;
}

BOOL pa::CPThread::IsItemPasserWorkSpaceTogether()
{
	// Item Passer and Work Space are holding onto a same item.
	return PAMotion->IsItemInItemPasser()
		&& PAMotion->IsItemInWorkSpace()
		&& PPAStatus->GetPAStatus()->bInput[pa::IN20021_AutoLoader_PNC_Gripper_Down];
}
