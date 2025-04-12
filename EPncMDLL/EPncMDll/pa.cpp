#include "stdafx.h"
#include "pa.h"
// #include "EPncM.h"
#include "EPncMDLL.h"
#include "ErrorDlg.h"

//////////////////////////////////////////////////////////////////////////
// 전역 변수 
//////////////////////////////////////////////////////////////////////////
namespace pa 
{
CString STR_ERROR_TYPE_FILEPATH	= CString( INI_PA_ERROR_TYPE_PATH );
CString STR_ERROR_CODE_FILEPATH	= CString( INI_PA_ERROR_CODE_PATH );
CString STR_ERROR_MESSAGE_FILEPATH	= CString( INI_PA_ERROR_MESSAGE_PATH );

CPAAsyncComm*		PPAAsyncComm[3]	= { NULL, NULL, NULL };
CPAStatus*			PPAStatus		= NULL;

CPAMotion*			PAMotion		= NULL;
CPThread*			PThread			= NULL;
CPNCFile*			PNCFile			= NULL;
CPNCFileMgr*		PNCFileMgr		= NULL;
CPIpcServer*		PIpcServer		= NULL;
CPConfig*			PConfig			= NULL;
ACAutoLoader*		PAutoLoader		= NULL;
CPContinueRunInfo*	PContinueRunInfo= NULL;
CPTool*				PTool			= NULL;
CExtComm*			PExtComm		= NULL;

CToolPocketAutoTeachingBase* PToolPocketAutoTeaching = NULL;

BOOL				IS_SUCCESS_FIRST_CONNECT = FALSE;

DWORD				todaySpindleRunTime = 0;
SYSTEMTIME			currentReadWriteTime;
int					nMaxxLinkRemoteServer_PortNo = 0;
int					nRemotePNC_PortNo = 0;
}

//////////////////////////////////////////////////////////////////////////
// 전역 함수  
//////////////////////////////////////////////////////////////////////////

/** 
 * Socket 초기화 및 제거 
 */
BOOL pa::STARTUP_SOCKET_COMM( CString& strErrMsg )
{
	WSADATA	wsaData;
	int		n = WSAStartup(MAKEWORD(2,0), &wsaData);

	strErrMsg.Format( _T("") );

	switch( n ) 
	{
	case WSASYSNOTREADY :		strErrMsg.Format( _T("WSASYSNOTREADY") ); break;
	case WSAVERNOTSUPPORTED :	strErrMsg.Format( _T("WSAVERNOTSUPPORTED") ); break;
	case WSAEPROCLIM :			strErrMsg.Format( _T("WSAEPROCLIM") ); break;
	case WSAEFAULT :			strErrMsg.Format( _T("WSAEFAULT") ); break;
	}

	return (BOOL)( n==0 );
}

void pa::CLEANUP_SOCKER_COMM()
{
	WSACleanup();
}

/** 
 * Socket 에러 코드를 메시지로 변환 
 */
void pa::GET_SOCKET_ERROR_MESSAGE( DWORD dwErrorCode, CString& strErrorCode )
{
	TCHAR szMsg[1024] = {0,};

	memset( (void*)szMsg, 0, sizeof(char)*1024 );

	FormatMessage( FORMAT_MESSAGE_FROM_SYSTEM, NULL, dwErrorCode, 0, szMsg, 1024, NULL );

	strErrorCode.Format( _T("[%d] %s"), dwErrorCode, szMsg );
}

/** 
 * PA 제어기 에러 메시지를 리턴 한다 
 */
void pa::GET_PA_ERROR_MESSAGE( int nErrorType, int nErrorCode, CString& strErrorType, int& nErrorTypeIsAlarm, CString& strErrorCode, CString& strErrorMessage )
{
	CCEIniFile hIniFile;
	CString strKeyName, strValueName, strValueName2;

	strErrorType.Format( _T("") );
	strErrorCode.Format( _T("") );
	strErrorMessage.Format( _T("") );

	switch( nErrorType )
	{
	case pa::ERR_RND_CMD:
	case pa::ERR_PA_STREAM:
		strKeyName.Format( _T("RND_CMD") );
		break;
	case pa::ERR_PNC:
		strKeyName.Format( _T("PNC") );
		break;
	default:
		strErrorType.Format( _T("*") );
		strErrorCode.Format( _T("*") );
		strErrorMessage.Format( _T("*") ); 
		return ;
	}

	strValueName.Format( _T("E%d"), nErrorCode );
	strValueName2.Format( _T("A%d"), nErrorCode );

	//////////////////////////////////////////////////////////////////////////

	hIniFile.Open( STR_ERROR_TYPE_FILEPATH );	// PAErrorType.ini

	hIniFile.GetValue( strKeyName, strValueName, (CString*)&strErrorType );
	hIniFile.GetValue( strKeyName, strValueName2, (int*)&nErrorTypeIsAlarm ); 

	hIniFile.Close();

	hIniFile.Open( STR_ERROR_CODE_FILEPATH );	// PAErrorCode.ini

	hIniFile.GetValue( strKeyName, strValueName, (CString*)&strErrorCode );

	hIniFile.Close();

	hIniFile.Open( STR_ERROR_MESSAGE_FILEPATH );	// PAErrorMessage.ini

	hIniFile.GetValue( strKeyName, strValueName, (CString*)&strErrorMessage );

	hIniFile.Close();
}

/** 
 * port1 = 10100, port2 = 10000
 */
BOOL pa::PA_INITIALIZE( char* pIpAddr, int nPortNo1, int nPortNo2, int nPortNoForStream, CString& strErrMsg )
{
	CString	strConfigFilePath;
	CString strAutoLoaderConfigFilePath;
	CString strReplaceNCCodeConfigFilePath;
	CString strCheckNcCodeConfigFilePath;
	BOOL	bRet;
// 	char	sztemp[128];

// #ifdef _DEBUG
// 	Sleep( 5*1000 );	// 제어기 부팅까지 1초간 대기 
// #else 
// // 	Sleep( 30*1000 );	// 제어기 부팅까지 30초간 대기 
	Sleep( 10*1000 );	// 제어기 부팅까지 10초간 대기 
// #endif 

	strConfigFilePath = CString( INI_PA_CONFIG_PATH );
	strAutoLoaderConfigFilePath = CString( INI_AL_TEACHING_POINT_PATH ); //AutoLoaderConfig.ini") );
	strReplaceNCCodeConfigFilePath = CString( INI_REPLACE_NC_CODE_CONFIG_PATH );
	strCheckNcCodeConfigFilePath = CString( INI_NC_FILE_CHECKER_CONFIG_PATH );


	// 0. 필요한 디렉토리가 없을 경우, 미리 만든다 
	CREATE_NECESSARY_DIRECTORIES();

	// 1. PAComm 초기화 및 연결 
	PPAAsyncComm[0] = NULL;
	PPAAsyncComm[1] = NULL;
	PPAAsyncComm[2] = NULL;

	PPAAsyncComm[0] = new CPAAsyncComm(2048);
	if( PPAAsyncComm[0] == NULL ) {
		strErrMsg.Format( _T("memory alloc error for pa::PAAsyncComm[0] object") );
	}
	PPAAsyncComm[1] = new CPAAsyncComm( 2048 );
	if( PPAAsyncComm[1] == NULL ) {
		strErrMsg.Format( _T("memory alloc error for pa::PAAsyncComm[1] object") );
	}
	PPAAsyncComm[2] = new CPAAsyncComm(2048);
	if (PPAAsyncComm[2] == NULL) {
		strErrMsg.Format( _T("memory alloc error for pa::PAAsyncComm[2] object") );
	}

	DWORD	dwErrCode = 0;
	int		retry_count = 0;

#ifdef _USE_PA_

	DWORD dwTime = GetTickCount();
	CString strDbg;

	PPAAsyncComm[0]->Connect( pIpAddr, nPortNo1 );
	Sleep( 1000 );
	while( TRUE )
	{
		hcsock::ISocket::EN_CONNECT_STATE conn_status = PPAAsyncComm[0]->GetConnectState();

		//////////////////////////////////////////////////////////////////////////
		// Timeout Checking : 10분 안에 연결되지 않으면, 에러 처리 한다 
		if( (GetTickCount() - dwTime) > 10*60*1000 )
		{
			ShowConnectFailDialog( 1 );
			return FALSE;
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
			PPAAsyncComm[0]->Close();
			Sleep( 2000 );	
			// 다시 연결 시도 
			delete PPAAsyncComm[0];
			PPAAsyncComm[0] = new CPAAsyncComm( 2048 );
			PPAAsyncComm[0]->Connect( pIpAddr, nPortNo1 );
		}
		//
		Sleep( 1000 );	
	}

	dwTime = GetTickCount();
	PPAAsyncComm[1]->Connect( pIpAddr, nPortNo2 );
	Sleep( 1000 );
	while( TRUE ) 
	{
		hcsock::ISocket::EN_CONNECT_STATE conn_status = PPAAsyncComm[1]->GetConnectState();

		//////////////////////////////////////////////////////////////////////////
		// Timeout Checking : 60초 안에 연결되지 않으면, 에러 처리 한다 
		if( (GetTickCount() - dwTime) > 60*1000 )
		{
			ShowConnectFailDialog( 2 );
			return FALSE;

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
			PPAAsyncComm[1]->Close();
			Sleep(2000);

			// 다시 연결 시도 
			delete PPAAsyncComm[1];
			PPAAsyncComm[1] = new CPAAsyncComm(2048);
			PPAAsyncComm[1]->Connect( pIpAddr, nPortNo2 );
		}

		// 
		Sleep( 1000 );	
	}

	dwTime = GetTickCount();
	PPAAsyncComm[2]->Connect( pIpAddr,10200 );
	Sleep( 1000 );
	while( TRUE ) 
	{
		hcsock::ISocket::EN_CONNECT_STATE conn_status = PPAAsyncComm[2]->GetConnectState();

		//////////////////////////////////////////////////////////////////////////
		// Timeout Checking : 60초 안에 연결되지 않으면, 에러 처리 한다 
		if( (GetTickCount() - dwTime) > 60*1000 )
		{
			ShowConnectFailDialog( 2 );
			return FALSE;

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
			PPAAsyncComm[2]->Close();
			Sleep(2000);

			// 다시 연결 시도 
			delete PPAAsyncComm[2];
			PPAAsyncComm[2] = new CPAAsyncComm(2048);
			PPAAsyncComm[2]->Connect( pIpAddr, 10200 );
		}

		// 
		Sleep( 1000 );	
	}
#endif

	//////////////////////////////////////////////////////////////////////////

	// 2. PMotion 초기화 
	PAMotion = new CPAMotion();
	if( PAMotion == NULL ) {
		strErrMsg.Format( _T("memory alloc error for pmac::PMotion object") );
		return FALSE;
	}

	// 3. PConfig 초기화 
	int using_autoloader = 0;
	PConfig = new CPConfig();
	if( PConfig == NULL ) {
		strErrMsg.Format( _T("memory alloc error for pmac::PConfig object") );
		return FALSE;
	}
	bRet = PConfig->Initialize( strConfigFilePath, strErrMsg );
	if( bRet == FALSE ) {
		return FALSE;
	}
	bRet = PConfig->Load(using_autoloader, strErrMsg );	// uploadMotorScale // 함수에서 bUsingAirLimitSensor, nAirLimitInterval 데이터를 읽어 온다 
	if( bRet == FALSE ) {
		return FALSE;
	}

	// 4. log 객체 초기화 
	P_LOG = new CLog( 
		PConfig->pConfig_->nEnableOperationLog, PConfig->pConfig_->nEnableIpcCommLog,
		PConfig->pConfig_->nEnableThreadModeLog, PConfig->pConfig_->nEnableOpPenalLog, 
		PConfig->pConfig_->nEnableExtLog, PConfig->pConfig_->nEnableErrLog );

	int UsingSpindleAirPurge = PConfig->pConfig_->bUsingSpindleAirPurge;
	int AirPurge_AutoOff_Time_Minute = PConfig->pConfig_->nAirPurge_AutoOff_Time_Minute;

	CString strLogUsingSpindleAirPurge;
	CString strAirPurge_AutoOff_Time_Minute;
	strLogUsingSpindleAirPurge.Format(_T("UsingSpindleAirPurge : %d"), UsingSpindleAirPurge);
	strAirPurge_AutoOff_Time_Minute.Format(_T("AirPurge_AutoOff_Time_Minute : %d"), AirPurge_AutoOff_Time_Minute);

	if( P_LOG ) {
		P_LOG->Initialize( 30 );
		P_LOG->WriteLog( CLog::TYPE_OPER, 0, _T("<<< Start. EPncM.Dll >>>") );
		P_LOG->WriteLog( CLog::TYPE_OPER, 1, theApp.P_VERSION );
		P_LOG->WriteLog( CLog::TYPE_OPER, 1, strLogUsingSpindleAirPurge );
		P_LOG->WriteLog( CLog::TYPE_OPER, 1, strAirPurge_AutoOff_Time_Minute );
	}

	P_LOG->EnableOperationLog( PConfig->pConfig_->nEnableOperationLog );
	P_LOG->EnableIpcCommLog( PConfig->pConfig_->nEnableIpcCommLog );
	P_LOG->EnableThreadModeLog( PConfig->pConfig_->nEnableThreadModeLog );
	P_LOG->EnableOpPanelLog( PConfig->pConfig_->nEnableOpPenalLog );
	P_LOG->EnableExtLog( PConfig->pConfig_->nEnableExtLog );
	P_LOG->EnableErrLog( PConfig->pConfig_->nEnableErrLog );



	//////////////////////////////////////////////////////////////////////////
	// 2016.12.14
	//	> 일일 스핀들 사용시간 파일을 삭제 한다 
	DELETE_TODAY_SPINDLE_RUN_TIME(100);
	//////////////////////////////////////////////////////////////////////////

	// 5. ReplaceNCCode 초기화 
	bRet = CGCodeHelper::LoadReplaceCommand( strReplaceNCCodeConfigFilePath, strErrMsg );
	if( bRet == FALSE ) {
		return FALSE;
	}

	// 6. NcFileChecker 초기화 
	bRet = CGCodeHelper::LoadCheckCommand( strCheckNcCodeConfigFilePath, strErrMsg );
	if( bRet = FALSE ) {
		return FALSE;
	}

	// 7. PTool 초기화 
	PTool = new CPTool();
	if( PTool == NULL ) {
		strErrMsg.Format( _T("memory alloc error for pmac::PTool object") );
		return FALSE;
	}
	bRet = PTool->Initialize( strErrMsg );
	if( bRet == FALSE ) {
		return FALSE;
	}

	// 8. PPAState 
	PPAStatus = new CPAStatus();
	if( PPAStatus == NULL ) {
		strErrMsg.Format( _T("memory alloc error for pmac::PAState object") );
		return FALSE;
	} 
	bRet = PPAStatus->Initialize( strErrMsg );
	if( bRet == FALSE ) {
		return FALSE;
	}

#ifdef _USE_PA_
	PPAAsyncComm[0]->SetRefPAStatus( PPAStatus->GetPAStatus() );
	PPAAsyncComm[0]->SetRefThreadState( PPAStatus->GetThreadState() );
	PPAAsyncComm[1]->SetRefPAStatus( PPAStatus->GetPAStatus() );
	PPAAsyncComm[1]->SetRefThreadState( PPAStatus->GetThreadState() );
	PPAAsyncComm[2]->SetRefPAStatus( PPAStatus->GetPAStatus() );
	PPAAsyncComm[2]->SetRefThreadState( PPAStatus->GetThreadState() );
#endif 

	//////////////////////////////////////////////////////////////////////////
	// 데이터를 제어기에 저장할 경우, 제어기에서 읽어 온다 
	try {
#ifdef _USE_PA_
		//////////////////////////////////////////////////////////////////////////
		// SMCT 명령 전송 (2017.05.01)
		//	- 2017.05.19 버전에는 적용하지 않는다 
		DWORD	dwErr = 0;
		DWORD	dwSysErr = 0;
	//	int		nRespErrCode[2] = {0, 0};	// 명령에 에러코드가 응답으로 왔을 때, 에러 코드 
		int		nRespErrCode = 0;
		int		nRespSysErrCode = 0;

		pa::INIT_CLEAN_SPINDLE_RUN_TIME();					// clean timeout 용 사용시간을 읽어 들인다. poweron test 결과에 출력 한다  
		try {
			PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_SMCT );
			PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_SMCT, 10000 );
			dwErr = CPAAsyncComm::DW_RESPONSE_SMCT_CMD;
			nRespErrCode = CPAAsyncComm::N_ERRORCODE_SMCT_CMD;
		}
		catch ( pa::CPException& e ) {
			dwErr = 0;
		}
		try {
			PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RISM);
			PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RISM, 10000 );
			dwSysErr = CPAAsyncComm::DW_RESPONSE_RISMCT_CMD;
			nRespSysErrCode = CPAAsyncComm::N_ERRORCODE_RISMCT_CMD;	
		}
		catch ( pa::CPException& e ) {
			dwSysErr = 0;
		}
		BOOL	coord_offset = TRUE;
		BOOL	teaching_point = TRUE;
		BOOL	multi_origin = TRUE;
		BOOL	cleaning_timeout = FALSE;

		//////////////////////////////////////////////////////////////////////////
		// coordinate offset 데이터를 읽고...
		for( int i = 0; i<pa::COORD_NUM; i++ ) 
		{
			pa::PAMotion->RCFG( (pa::EN_COORDINATE)i );
			Sleep(10);
		}
		Sleep(100);
		//////////////////////////////////////////////////////////////////////////
		// z-origin offset 데이터를 읽고...
		pa::PAMotion->RZOO();	// 	OPTION_ZAXIS_ORIGIN_OFFSET = 0,	// double
		Sleep(10);
		pa::PAMotion->RTHS();	// 	OPTION_TOOL_SENSING_HIGHSPEED,	// double
		Sleep(10);
		pa::PAMotion->RTLS();	// 	OPTION_TOOL_SENSING_LOWSPEED,	// double
		Sleep(10);
		pa::PAMotion->RTMG();	//	OPTION_TOOL_SENSING_MARGIN		// double
		Sleep(10);
		pa::PAMotion->RTPPO();	//	OPTION_TOOL_POCKET_PUT_OFFSET	// double 
		Sleep(10);

		//////////////////////////////////////////////////////////////////////////
		// teaching point 데이터를 읽고...
		for( int i = 0; i<pa::TEACHING_POINT_NUM; i++ ) 
		{
			pa::PAMotion->RTCP( (pa::EN_TEACHING_POINT)i );
			Sleep(10);
		}
		Sleep(100);
		//////////////////////////////////////////////////////////////////////////
		// multiorigin offset 데이터를 읽어서...
		// PAStatus::Initialize() 함수에서 읽었음 
		// - coordinate offset data range도 읽었음 
		// - multiorigin 파라메타도 읽었음 
		// - tool pocket range 파라메타도 읽었음 (poweron_test_config.ini)
		//////////////////////////////////////////////////////////////////////////
		// coordinate offset 데이터 범위 에러 확인 
		CString strCoordErrMsg;
		coord_offset = CHECK_COORD_OFFSET_RANGE(strCoordErrMsg);
		// teaching point 데이터 범위 에러 확인 
		CString strTeachErrMsg;
		teaching_point = CHECK_TEACH_POINT_RANGE(strTeachErrMsg);
		// multiorigin offset 데이터 범위 에러 확인 (base 위치는 확인하지 않고, offset 범위만 확인한다)
		CString strMultiOrgMsg;
		multi_origin = CHECK_MULTIORIGIN_RANGE(strMultiOrgMsg);
		// cleaning timeout 데이터를 확인한다 
		DWORD dwCleanTimeout = pa::PConfig->pConfig_->nCleaningTimeout_Hour ;					// 시 단위
		dwCleanTimeout = dwCleanTimeout * 60 * 60;												// -> 분 -> 초 
		DWORD dwCurrCleanTime = pa::PPAStatus->GetThreadState()->dwCLEAN_SPINDLE_RUN_TIME;		// 초 단위 
		cleaning_timeout = (dwCleanTimeout < dwCurrCleanTime) ? TRUE : FALSE;
		
		//////////////////////////////////////////////////////////////////////////
		// 응답에 에러가 있는지 확인 
		// 에러가 있다면, 에러 정보를 표시해 주고 계속 진행 여부를 확인 한다 
		// cleaning timeout을 사용하지 않는다 
		if( ShowPowerOnTestFailDialog( 
			dwErr, dwSysErr, nRespErrCode, nRespSysErrCode, 
			coord_offset, strCoordErrMsg, 
			teaching_point, strTeachErrMsg, 
			multi_origin, strMultiOrgMsg, 
			FALSE ) == IDCANCEL )	
		{
			// Turn off power 메시지 출력 
			// ShowPowerOffDialog();
			return FALSE;
		}

		//////////////////////////////////////////////////////////////////////////
		// 
		if( cleaning_timeout == TRUE )
		{
			// cleaning time을 초기화 한다 
			pa::RESET_CLEAN_SPINDLE_RUN_TIME();
		}
#endif 
	}
	catch ( pa::CPException& e ) {

	}
	//////////////////////////////////////////////////////////////////////////

	// Tool Pocket Auto Teaching 초기화 
	PToolPocketAutoTeaching = NULL;
	switch (pa::MODEL_INFO.GetToolPocketType())
	{
	case pa::SModelInfo2::TOOL_POCKET_5Z: 
		PToolPocketAutoTeaching = (CToolPocketAutoTeachingBase*)(new pa::CToolPocketAutoTeaching5Z());
		PToolPocketAutoTeaching->Initialize(INI_AT_TOOL_POCKET_PARAM_PATH);
		break;
	case pa::SModelInfo2::TOOL_POCKET_5ZC1: 
		PToolPocketAutoTeaching = (CToolPocketAutoTeachingBase*)(new pa::CToolPocketAutoTeaching5ZC1());
		PToolPocketAutoTeaching->Initialize(INI_AT_TOOL_POCKET_PARAM_PATH);
		break;
	case pa::SModelInfo2::TOOL_POCKET_5ZC2: 
	default:
		PToolPocketAutoTeaching = (CToolPocketAutoTeachingBase*)(new pa::CToolPocketAutoTeaching5ZC2());
		PToolPocketAutoTeaching->Initialize(INI_AT_TOOL_POCKET_PARAM_PATH);
		break;
	case pa::SModelInfo2::TOOL_POCKET_5A: 
		PToolPocketAutoTeaching = (CToolPocketAutoTeachingBase*)(new pa::CToolPocketAutoTeaching5A());
		PToolPocketAutoTeaching->Initialize(INI_AT_TOOL_POCKET_PARAM_PATH);
		break;
	case pa::SModelInfo2::TOOL_POCKET_4WG_12:
		PToolPocketAutoTeaching = (CToolPocketAutoTeachingBase*)(new pa::CToolPocketAutoTeaching4WG());
		PToolPocketAutoTeaching->Initialize(INI_AT_TOOL_POCKET_PARAM_PATH);
		break;
	case pa::SModelInfo2::TOOL_POCKET_5W:
		PToolPocketAutoTeaching = (CToolPocketAutoTeachingBase*)(new pa::CToolPocketAutoTeaching5W());
		PToolPocketAutoTeaching->Initialize(INI_AT_TOOL_POCKET_PARAM_PATH);
		break;
	case pa::SModelInfo2::TOOL_POCKET_5ZP:
		PToolPocketAutoTeaching = (CToolPocketAutoTeachingBase*)(new pa::CToolPocketAutoTeaching5ZP());
		PToolPocketAutoTeaching->Initialize(INI_AT_TOOL_POCKET_PARAM_PATH);
		break;
	}

	// 9. AutoLoader 초기화 
	PAutoLoader = NULL;

	switch( pa::MODEL_INFO.GetAutoLoaderType() )
	{
	case pa::SModelInfo2::AL_TYPE_NONE:
	case pa::SModelInfo2::AL_TYPE_BLOCK:
		PAutoLoader = new CBlockAutoLoader();
		break;
	case pa::SModelInfo2::AL_TYPE_DISK:
		PAutoLoader = new CDiskAutoLoader();
		break;
	}
	
	if( PAutoLoader == NULL ) {
		strErrMsg.Format( _T("memocy alloc error for pmac::PAutoLoader object") );
		return FALSE;
	} 
	bRet = PAutoLoader->Initialize( strAutoLoaderConfigFilePath, strErrMsg );
	if( bRet == FALSE ) {
		return FALSE;
	}
	if( PAutoLoader ) {
		PAutoLoader->GetAutoLoaderConfig()->bUsingAutoLoader = (using_autoloader == 0) ? FALSE : TRUE;
	}

	//PState->GetThreadState()->bConnectedPmac = TRUE;
	
	// 7. PThread 초기화 
	PThread = new CPThread();
	if( PThread == NULL ) {
		strErrMsg.Format( _T("memory alloc error for pmac::PThread object") );
		return FALSE;
	}
	// 2023.12.16 
// 	bRet = PThread->Initialize( 100, strErrMsg );		 // 10 -> 100 으로 -> PC로 바꾸면서 50으로 테스트 
// 	bRet = PThread->Initialize( 10, strErrMsg );		 // 10 -> 100 으로 -> PC로 바꾸면서 50으로 테스트 
	bRet = PThread->Initialize( 100, strErrMsg );		 // 10 -> 100 으로 -> PC로 바꾸면서 50으로 테스트 
	if( bRet == FALSE ) {
		return FALSE;
	}

	try
	{
#ifdef _USE_PA_
		PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RND_STOP );
		PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RND_STOP );
		PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RND_INIT );
		PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RND_INIT );
		PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RND_RST );
		PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RND_RST, 60000 );
		PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_VER );
		PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_VER );
		//////////////////////////////////////////////////////////////////////////
		// 2017.01.13
		// 제어기의 IP주소를 읽는다 
		PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RADR );
		PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RADR );
		PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RRIOADR );
		PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RRIOADR );
		//////////////////////////////////////////////////////////////////////////
		// 2017.03.24 
		// Select M28/M29 정보를 읽는다 
// 		PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_GWVF );
// 		PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_GWVF );
		// 2023.11.01. PA제어기 M28 정보를 초기화 한다 
		int M28 = 0;
		switch (pa::MODEL_INFO.GetM28Type()) {
// 			case pa::MODEL_INFO::M28_TYPE_WET:		M28 = pa::MODEL_INFO::M28_TYPE_WET; break; 
// 			case pa::MODEL_INFO::M28_TYPE_DRY:		M28 = pa::MODEL_INFO::M28_TYPE_DRY; break; 
// 			case pa::MODEL_INFO::M28_TYPE_Z_WET:	M28 = pa::MODEL_INFO::M28_TYPE_Z_WET; break; 
// 			case pa::MODEL_INFO::M28_TYPE_SELECT:	M28 = pa::PConfig->pConfig_->nSelectM28Operation; break; 
			case 0: M28 = 0; break;
			case 1: M28 = 1; break; 
			case 2: M28 = 2; break; 
			case 3: M28 = pa::PConfig->pConfig_->nSelectM28Operation; break; 
		}
		PAMotion->SWVF(TRUE, M28);

		//////////////////////////////////////////////////////////////////////////
		// TOOL 정보 전송 
		int		tool_no = 0;
		double	tool_length = 0;
		int		tool_lenght_update_flag = 0;
		pa::CPThread::READ_TOOL_INF0( &tool_no, &tool_length, &tool_lenght_update_flag );
		PAMotion->RND_STIN( tool_no, tool_length, tool_lenght_update_flag );

		//////////////////////////////////////////////////////////////////////////
		// 2018.02.27 UsingAirLimitSensor, nAirLimitInterval 변수 데이터를 제어기로 전송한다 
		int nUsingAirLimitSensor = PConfig->pConfig_->bUsingAirLimitSensor == FALSE ? 0 : 1;
		int nAirLimitInterval = PConfig->pConfig_->nAirLimitInterval;
		int nSensorType = 0; //(int)pa::MODEL_INFO.GetAirPressureSensorType();
		PAMotion->RND_SALF( TRUE, nUsingAirLimitSensor, nAirLimitInterval, nSensorType );

		//////////////////////////////////////////////////////////////////////////
		// 2018.05.16 워터 플로우 센서 파리메타를 제어기로 전달 한다 
		int nUsingWaterFlowSensor = PConfig->pConfig_->bUsingFlowSensor == FALSE ? 0 : 1;
		int startTimeout = PConfig->pConfig_->nFlowSensorStartTimeout;
		int sensingTimeout = PConfig->pConfig_->nFlowSensorTimeout;
		PAMotion->RND_SFSF( TRUE, nUsingWaterFlowSensor, startTimeout, sensingTimeout);

		//////////////////////////////////////////////////////////////////////////
		// 2020.02.18 PurgeAirHoldTime 파라메타를 제어기로 전달 한다 
		BOOL bUsingSpindleAirPurge = PConfig->pConfig_->bUsingSpindleAirPurge;
		int nPurgeAirHoldTime = (bUsingSpindleAirPurge == TRUE) ? PConfig->pConfig_->nPurgeAirHoldTime : 0;
		PAMotion->RND_WPAR( TRUE, nPurgeAirHoldTime );

		// 2025.03.11 Autoloader init during clean 정보를 제어기로 전달 한다 
		// int nUsingAutoloaderInitDuringClean = PConfig->pConfig_->bUsingAutoloaderInitDuringClean_ == FALSE ? 0 : 1;
		// PAMotion->RND_SUSEALHOMELC(TRUE, nUsingAutoloaderInitDuringClean);

		//////////////////////////////////////////////////////////////////////////
		// 2020.05.01 JoSpeed 설정 
		PAMotion->WJSS(100);

#endif
		//////////////////////////////////////////////////////////////////////////
	}
	catch( CPException& e )
	{
	}

	//////////////////////////////////////////////////////////////////////
	//2018.09.11. 제어기 시간 불러와서 PC시간으로 설정
	DWORD	dwErr = 0;
	int		nRespErrCode = 0;
	try {
#ifdef _USE_PA_
		PPAAsyncComm[0]->SendCommand( CPAAsyncComm::CMD_RDT );		// Command 전송
		PPAAsyncComm[0]->Wait( CPAAsyncComm::CMD_RDT, 10000 );
		dwErr = CPAAsyncComm::DW_RESPONSE_RDT_CMD;
		nRespErrCode = CPAAsyncComm::N_ERRORCODE_RDT_CMD;
#endif 
	}
	catch ( pa::CPException& e ) {
		dwErr = 0;
	}
	///////////////////////////////////////////////////////////////////////

	// 3. PNcFile 초기화 
	PNCFile = new CPNCFile();
	if( PNCFile == NULL ) {
		strErrMsg.Format( _T("memory alloc error for pmac::PNcFile object") );
		return FALSE;
	}

	// 8. PNCFileMgr
	PNCFileMgr = new CPNCFileMgr();
	if( PNCFileMgr == NULL ) {
		strErrMsg.Format( _T("memory alloc error for pmac::PNCFileMgr object") );
		return FALSE;
	}
	bRet = PNCFileMgr->Initialize( strErrMsg );
	if( bRet == FALSE ) {
		return FALSE;
	}

	// 9. PIpcServer 초기화 
	PIpcServer = new CPIpcServer;
	if( PIpcServer == NULL ) {
		strErrMsg.Format( _T("memory alloc error for pmac::PIpcServer objct") );
		return FALSE;
	}
	bRet = PIpcServer->Initialize( 50, strErrMsg );
	if( bRet == FALSE ) {
		return FALSE;
	}

	//////////////////////////////////////////////////////////////////////////
	// 2017.12.08 추가 new-maxxlink
	P_REMOTE_SERVER = new CRemoteServer();
	if( P_REMOTE_SERVER == NULL ) {
		strErrMsg.Format( _T("memory alloc error for P_REMOTE_SERVER object") );
		return FALSE;
	}
	if( P_REMOTE_SERVER->Listen( 21000 ) != 0 ) {
		//		strErrMsg.Format( _T("remote_server listen error") );
		strErrMsg.Format( _T("maxxlink remote server. listen error") );
		return FALSE;
	}
	P_SCRN_CAPTURE = new CScreenCapture();
	if( P_SCRN_CAPTURE == NULL ) {
		strErrMsg.Format( _T("memory alloc error for P_SCRN_CAPTURE") );
		return FALSE;
	}
	P_SCRN_CAPTURE->Initialize();

	//////////////////////////////////////////////////////////////////////////
	// 
	PContinueRunInfo = new CPContinueRunInfo();
	if( PContinueRunInfo == NULL ) {
		strErrMsg.Format( _T("memory alloc error for pmac::PContinueRunInfo object") );
		return FALSE;
	}
	if( PContinueRunInfo->Initialize( strErrMsg ) == FALSE ) {
		return FALSE;
	}

	//////////////////////////////////////////////////////////////////////////

	// 10. Start IPC Server/Main Thread 
	PIpcServer->Start();

	PThread->Start();

	// 11. 이전 작업 정보가 있는지 확인하고, 있으면 파일을 로딩한다  
	//     pmac::PState의 정보를 사용할 수 없다 (파일 저장 X)
// 	int currWorkNCFileIndex = pa::PNCFileMgr->GetCurrentWorkNCFileIndex();
// 	if( currWorkNCFileIndex != -1 )
// 	{
// 		pa::SNCFileInfo* p = pa::PNCFileMgr->GetNCFileInfo( currWorkNCFileIndex );
// 
// 		if( p->state == NCFILE_STATE_RUNNING ) {
// 			p->state = NCFILE_STATE_STOP;
// 			pa::PNCFileMgr->UpdateNCFileInfo( currWorkNCFileIndex, p );
// 		}
// 
// 		if( p->finish == 0 ) 
// 		{
// 			//////////////////////////////////////////////////////////////////////////
// 			// 이 전 작업이 중간에 끝남
// 			// 파일을 Open 한다 
// 			if( !pa::PThread->OpenNCFile( currWorkNCFileIndex, strErrMsg ) )
// 			{
// 				throw CPException( ERR_PNC, PNC_ERR_FILE_OPEN, strErrMsg );
// 			}
// 			CString str = PPAStatus->GetThreadState()->hNCFileInfo.file_name;
// 		}
// 	}
// 	else 
// 	{
// 		pa::PThread->CloseNCFile();
// 	}

	// 아래 기능을 수정 -> 파일을 모두 deselect 하고, 최근 사용한 파일도 열지 않는다 
	pa::PThread->CloseNCFile();
	pa::PNCFileMgr->DeselectAllNCFiles( FALSE );

	//////////////////////////////////////////////////////////////////////////
	// 2017.09.02. 변수초기화가 중요 
	PPAStatus->GetThreadState()->bCompleteResetOrigin_  = TRUE;		// 초기 값은 true, 동작중일 경우 false
	
	//////////////////////////////////////////////////////////////////////////
	//
	PExtComm = new CExtComm();
	ASSERT(PExtComm);
	if (PExtComm->Initialize(50, EXTCOMM_FILEPATH, strErrMsg) == TRUE)
	{
		PExtComm->Start();
	}

	return TRUE;
}

void pa::PA_DESTROY()
{
	if (PExtComm)
	{
		PExtComm->Stop();
		delete PExtComm;
		PExtComm = NULL;
	}

	if (P_SCRN_CAPTURE) { delete P_SCRN_CAPTURE; P_SCRN_CAPTURE = NULL; }
	if (P_REMOTE_SERVER) { delete P_REMOTE_SERVER; P_REMOTE_SERVER = NULL; }

	if( PThread ) {
		PThread->Stop();
	}
	if( PIpcServer ) {
		PIpcServer->Stop();
	}
	if( PContinueRunInfo ) {
		delete PContinueRunInfo;
		PContinueRunInfo = NULL;
	}

	Sleep(500);

	if( PIpcServer ) {
		delete PIpcServer;
		PIpcServer = NULL;
	}
	
	if( PThread ) {
		delete PThread;
		PThread = NULL;
	}

	if( PNCFileMgr  ) {
		delete PNCFileMgr;
		PNCFileMgr = NULL;
	}

	if( PNCFile ) {
		delete PNCFile;
		PNCFile = NULL;
	}

	if( PAMotion ) {
		delete PAMotion;
		PAMotion = NULL;
	}

	if( PAutoLoader ) {
		delete PAutoLoader;
		PAutoLoader = NULL;
	}

	if( PPAStatus ) {
		delete PPAStatus;
		PPAStatus = NULL;
	}

	if( PPAAsyncComm[0] ) {
		delete PPAAsyncComm[0];
		PPAAsyncComm[0] = NULL;
	}
	if( PPAAsyncComm[1] ) {
		delete PPAAsyncComm[1];
		PPAAsyncComm[1] = NULL;
	}
	if (PPAAsyncComm[2]) {
		delete PPAAsyncComm[2];
		PPAAsyncComm[2] = NULL;
	}

	if (PToolPocketAutoTeaching) {
		delete PToolPocketAutoTeaching;
		PToolPocketAutoTeaching = NULL;
	}

	if( PConfig ) {
		delete PConfig;
		PConfig = NULL;
	}

	if( P_LOG )
	{
		delete P_LOG;
		P_LOG = NULL;
	}

	if( PTool )
	{
		delete PTool;
		PTool = NULL;
	}
}

void pa::INIT_TOTAL_SPINDLE_RUN_TIME()
{
// 	TCHAR	*PATH = _T("/Flash Disk/rnd");	//_T("/SD Card/EPNC/rnd")
//	TCHAR	*PATH = _T("..\\..\\Data\\EPnc\\rnd");
	TCHAR	*PATH = INI_SPINDLE_RUNTIME_PATH;
	FILE *pf = _tfopen( PATH, _T("rb") );

	if( pf == NULL ) {
// 		pf = _tfopen( _T("/SD Card/EPNC/rnd"), _T("wb") );
//		pf = _tfopen( _T("..\\..\\Data\\EPnc\\rnd"), _T("wb") );
		pf = _tfopen(INI_SPINDLE_RUNTIME_PATH, _T("wb"));
		PPAStatus->GetThreadState()->dwTOTAL_SPINDLE_RUN_TIME = 0;
		SAVE_TOTAL_SPINDLE_RUN_TIME();
	}

	fread( (void*)&(PPAStatus->GetThreadState()->dwTOTAL_SPINDLE_RUN_TIME), 1, sizeof(DWORD), pf );

	fclose( pf ); pf = NULL;
}

void pa::SAVE_TOTAL_SPINDLE_RUN_TIME()
{
// 	TCHAR	*PATH = _T("/Flash Disk/rnd");	//_T("/SD Card/EPNC/rnd")
//	TCHAR	*PATH = _T("..\\..\\Data\\EPnc\\rnd");
	TCHAR	*PATH = INI_SPINDLE_RUNTIME_PATH;
	FILE *pf = _tfopen( PATH, _T("wb") );

	if( pf == NULL )
		return ;

	fwrite( (void*)&(PPAStatus->GetThreadState()->dwTOTAL_SPINDLE_RUN_TIME), 1, sizeof(DWORD), pf );

	fclose( pf ); pf = NULL;
}

void pa::INIT_CLEAN_SPINDLE_RUN_TIME()
{
// 	TCHAR	*PATH = _T("/Flash Disk/clean");	//_T("/SD Card/EPNC/rnd")
// 	TCHAR	*PATH = _T("..\\..\\Data\\EPnc\\clean");
	TCHAR	*PATH = INI_SPINDLE_CLEAN_PATH;
	FILE *pf = _tfopen( PATH, _T("rb") );

	if( pf == NULL ) {
// 		pf = _tfopen( _T("/SD Card/EPNC/clean"), _T("wb") );
//		pf = _tfopen( _T("..\\..\\Data\\EPnc\\clean"), _T("wb") );
		pf = _tfopen( INI_SPINDLE_CLEAN_PATH, _T("wb") );
		PPAStatus->GetThreadState()->dwCLEAN_SPINDLE_RUN_TIME = 0;
		SAVE_CLEAN_SPINDLE_RUN_TIME();
	}

	fread( (void*)&(PPAStatus->GetThreadState()->dwCLEAN_SPINDLE_RUN_TIME), 1, sizeof(DWORD), pf );

	fclose( pf ); pf = NULL;

// #ifdef _DEBUG
// 	CString strDbg;
// 	strDbg.Format( _T("CLEAN_SPINDLE_RUN_TIME : %d sec\n"), PPAStatus->GetThreadState()->dwCLEAN_SPINDLE_RUN_TIME );
// 	TRACE(strDbg);
// // 	PPAStatus->GetThreadState()->dwCLEAN_SPINDLE_RUN_TIME = 500*60*60 + 12;
// // 	SAVE_CLEAN_SPINDLE_RUN_TIME();
// #endif
}

void pa::SAVE_CLEAN_SPINDLE_RUN_TIME()
{
//	TCHAR	*PATH = _T("/Flash Disk/clean");	//_T("/SD Card/EPNC/rnd")
// 	TCHAR	*PATH = _T("..\\..\\Data\\EPnc/clean");
	TCHAR	*PATH = INI_SPINDLE_CLEAN_PATH;
	FILE *pf = _tfopen( PATH, _T("wb") );

	if( pf == NULL )
		return ;

	fwrite( (void*)&(PPAStatus->GetThreadState()->dwCLEAN_SPINDLE_RUN_TIME), 1, sizeof(DWORD), pf );

	fclose( pf ); pf = NULL;
}

void pa::RESET_CLEAN_SPINDLE_RUN_TIME()
{
	PPAStatus->GetThreadState()->dwCLEAN_SPINDLE_RUN_TIME = 0;

	SAVE_CLEAN_SPINDLE_RUN_TIME();
}

void pa::READ_TODAY_SPINDLE_RUN_TIME()
{
	SYSTEMTIME	stm;
	CString		filepath;

	GetLocalTime( &stm );
	filepath.Format( _T("%s\\%04d_%02d_%02d_spindle_runtime.log"), 
	//	SPINDLE_LOG_PATH, 
		LOG_SPINDLE_PATH,
		stm.wYear, stm.wMonth, stm.wDay );

	FILE* pf = _tfopen( filepath, _T("rt") );

	if( pf == NULL ) 
	{
		pf = _tfopen( filepath, _T("wt") );
		todaySpindleRunTime = 0;
		pa::WRITE_TODAY_SPINDLE_RUN_TIME( stm );
	}
	else 
	{
	//	fscanf( pf, "%u", &todaySpindleRunTime );
		_ftscanf( pf, _T("%u"), &todaySpindleRunTime );

		currentReadWriteTime = stm;

		fclose( pf );
		pf = NULL;
	}
}

void pa::WRITE_TODAY_SPINDLE_RUN_TIME(SYSTEMTIME stm)
{
	CString		filePath;
	
// 	filePath.Format( _T("%s\\%04d_%02d_%02d_spindle_runtime.log"), SPINDLE_LOG_PATH, stm.wYear, stm.wMonth, stm.wDay );
	filePath.Format( _T("%s\\%04d_%02d_%02d_spindle_runtime.log"), LOG_SPINDLE_PATH, stm.wYear, stm.wMonth, stm.wDay );
	FILE *pf = _tfopen( filePath, _T("wt") );

	if( pf == NULL ) {
		return ;
	}

	_ftprintf( pf, _T("%u"), todaySpindleRunTime );

	fclose( pf ); 
	
	pf = NULL;
}

// keeping day 이전 파일을 삭제 한다 
void pa::DELETE_TODAY_SPINDLE_RUN_TIME(int nKeepingDays)
{
//	pa::DELETE_OLD_FILE( nKeepingDays, _T("log"), SPINDLE_LOG_PATH );
	pa::DELETE_OLD_FILE( nKeepingDays, _T("log"), LOG_SPINDLE_PATH );
}

void pa::CREATE_NECESSARY_DIRECTORIES()
{
	CreateDirectory( NCFILE_PATH, NULL );
	CreateDirectory( LOG_PATH, NULL );
//	CreateDirectory( SPINDLE_LOG_PATH, NULL );
	CreateDirectory( LOG_SPINDLE_PATH, NULL );
}

//////////////////////////////////////////////////////////////////////////
//

void pa::ShowConnectFailDialog( int nCount )
{
	CString strTitle;
	CString strErrMsg;
	CString strTemp;
	strTitle.Format( _T(" Connection Fail ") );

	strErrMsg.Format( _T("") );
	strTemp.Format( _T(" Not conencted to the motion-controller. (connection=%d) \r\n"), nCount ); strErrMsg += strTemp;
	strTemp.Format( _T(" turn off power and checking the items. \r\n")); strErrMsg += strTemp;
	strTemp.Format( _T("\r\n") ); strErrMsg += strTemp;
	strTemp.Format( _T("  > checking.. lan cable connection with motion controller \r\n") ); strErrMsg += strTemp;
	strTemp.Format( _T("  > checking.. pc and motion controller's ip-address \r\n") ); strErrMsg += strTemp;
	strTemp.Format( _T("  > checking.. motion-controller power-on \r\n") ); strErrMsg += strTemp;

	CErrorDlg dlg;
	dlg.SetTitle( strTitle );
	dlg.SetMessage( strErrMsg );
	dlg.SetButtonStatus( FALSE );
	dlg.DoModal();
}

int pa::ShowPowerOnTestFailDialog( DWORD dwErrCode, DWORD dwSysErrCode, int nRespErrCode, int nRespSysErrCode, 
								  BOOL coord_offset, CString& strCoordErrMsg, 
								  BOOL teach_point, CString& strTeachErrMsg,  
								  BOOL multi_origin, CString& strMultiOrgErrMsg, 
								  BOOL cleaning_timeout )
{
	/*
	enum EN_SMCT_ERR
	{
	SMCT_ERR_TOOL_TOUCH_SENSOR_ERROR	= 0x00000001,
	SMCT_ERR_001						= 0x00000002,
	SMCT_ERR_X_AXIS_LIMIT_SENSOR		= 0x00000004,
	SMCT_ERR_Y_AXIS_LIMIT_SENSOR		= 0x00000008,

	SMCT_ERR_Z_AXIS_LIMIT_SENSOR		= 0x00000010,
	SMCT_ERR_IO_BOARD_COMM				= 0x00000020,
	SMCT_ERR_002						= 0x00000040,
	SMCT_ERR_COLLING_PAN				= 0x00000080,

	SMCT_ERR_003						= 0x00000100,
	SMCT_ERR_SPINDLE_DRIVER_COMM		= 0x00000200,
	SMCT_ERR_CONTROLLER_ERR_STATE		= 0x00000400,
	SMCT_ERR_MAIN_AIR					= 0x00000800,

	SMCT_ERR_TEACHINGPOINT_AND_SYSTEM_PARAM_OUT_OF_RANGE	= 0x00001000,
	SMCT_ERR_LICENSE_CHECK_FAILED		= 0x00002000
	};

	enum EN_RISMCT_ERR
	{
	RISMCT_ERR_001						= 0x00000001,	// 1
	RISMCT_ERR_ACCDEC					= 0x00000002,	// 2
	RISMCT_ERR_MAX_SPD					= 0x00000004,	// 3
	RISMCT_ERR_AXIS_DIR					= 0x00000008,	// 4
	RISMCT_ERR_ORG_SPD					= 0x00000010,	// 5
	RISMCT_ERR_002						= 0x00000020,	// 6
	RISMCT_ERR_ORG_DIR					= 0x00000040,	// 7

	RISMCT_ERR_004						= 0x00000080,	// 8
	RISMCT_ERR_005						= 0x00000100,	// 9
	RISMCT_ERR_006						= 0x00000200,	// 10 
	RISMCT_ERR_007						= 0x00000300,	// 11
	RISMCT_ERR_008						= 0x00000400,	// 12
	RISMCT_ERR_SOL_TIMEOUT				= 0x00001000	// 13
	};
	*/
	static CString ERR_MSG[] = {
		_T(" > Touch sensor error \r\n"),
		_T(" > ERR 001 \r\n" ),
		_T(" > X Axis limit sensor error \r\n"),
		_T(" > Y Axis limit sensor error \r\n"),

		_T(" > Z Axis limit sensor error \r\n"),
		_T(" > I/O board communication error \r\n"),
		_T(" > ERR 002 \r\n"),
		_T(" > Colling pan error \r\n"),
		
		_T(" > ERR 003 \r\n"),
		_T(" > Spindle driver communication error \r\n"),
		_T(" > Controller error status \r\n"),
		_T(" > Main air limit error \r\n"),

		_T(" > Teaching point and system parameter out of range \r\n"),
		_T(" > License checking fail \r\n")
	};
	static CString ERR_MSG2[] = {
		_T(" > ERR 001\r\n"),
		_T(" > Acc/Dec data error\r\n"),
		_T(" > max speed error\r\n"),
		_T(" > axis direction error\r\n"),
		_T(" > origin speed error\r\n"),
		_T(" > ERR 002\r\n"),
		_T(" > origin direction error\r\n"),

		_T(" > ERR 004\r\n"),
		_T(" > ERR 005\r\n"),
		_T(" > ERR 006\r\n"),
		_T(" > ERR 007\r\n"),
		_T(" > ERR 008\r\n"),
		_T(" > sol timeout\r\n")
	};

	CString strTitle;
	CString strErrMsg;
	CString strTemp;
	DWORD	dwMask = 0x00000001;
	int		nShowDlg = 0;

	strTitle.Format( _T(" PowerOn Test Message ") );
	strErrMsg.Format( _T("") );

	P_LOG->WriteLog( CLog::TYPE_OPER, 0, _T("PowerOnTest Log") );

	if( dwErrCode != 0 )
	{
		if( dwErrCode == 99999 ) 
		{
			// 명령 응답에 에러 E-nnn. nRespErrCode가 에러 코드
			strTitle.Format( _T("SMCT ERROR [%d]\n"), nRespErrCode );
			strErrMsg += strTitle;
			nShowDlg = 1;
		}
		else 
		{
			dwMask = 0x00000001;
			for( int i = 0; i < 14; i++ )
			{
				if( (dwErrCode & dwMask) == dwMask )
				{
					strErrMsg += ERR_MSG[i];
					P_LOG->WriteLog( CLog::TYPE_OPER, 0, ERR_MSG[i] );
					nShowDlg = 1;
				}

				dwMask <<= 1;
			}
		}
	}

	if( dwSysErrCode != 0 )
	{
		if( dwSysErrCode == 99999 )
		{
			// 명령 응답이 E-nnn. nRespErrCode가 에러 코드
			strTemp.Format( _T("RISM ERROR [%d]\n"), nRespSysErrCode );
			P_LOG->WriteLog( CLog::TYPE_OPER, 0, strTemp );
			strErrMsg += strTemp;
			nShowDlg = 1;
		}
		else 
		{
			strTemp.Format( _T("\r\n") ); strErrMsg += strTemp;
			strTemp.Format( _T("System param error : %d\r\n"), dwSysErrCode ); strErrMsg += strTemp;
			P_LOG->WriteLog( CLog::TYPE_OPER, 0, strTemp );
			strErrMsg += ERR_MSG2[dwSysErrCode-1];
			P_LOG->WriteLog( CLog::TYPE_OPER, 0, ERR_MSG2[dwSysErrCode-1] );
			nShowDlg = 1;
		}
	}

	if( coord_offset == FALSE || teach_point == FALSE || multi_origin == FALSE )
	{
		// strTemp.Format( _T("system parameter error :\r\n") ); strErrMsg += strTemp;
		if( coord_offset == FALSE )
		{
		//	strTemp.Format( _T(" > coordinate offset range error \r\n") );
			P_LOG->WriteLog( CLog::TYPE_OPER, 0, strCoordErrMsg );
			strErrMsg += strCoordErrMsg;
			nShowDlg = 1;
		}

		if( teach_point == FALSE )
		{
		//	strTemp.Format( _T(" > teaching point range error \r\n") );
			P_LOG->WriteLog( CLog::TYPE_OPER, 0, strTeachErrMsg );
			strErrMsg += strTeachErrMsg;
			nShowDlg = 1;
		}

		if( multi_origin == FALSE )
		{
		//	strTemp.Format( _T(" > multiorigin offset range error \r\n" ) );
			P_LOG->WriteLog( CLog::TYPE_OPER, 0, strMultiOrgErrMsg );
			strErrMsg += strMultiOrgErrMsg;
			nShowDlg = 1;
		}
	}

	if( cleaning_timeout == TRUE )
	{
		strTemp.Format( _T("Need Cleaning ... \r\n") ); strErrMsg += strTemp;
		P_LOG->WriteLog( CLog::TYPE_OPER, 0, strTemp );
		strTemp.Format( _T(" > cooling water tank \r\n") ); strErrMsg += strTemp;
		P_LOG->WriteLog( CLog::TYPE_OPER, 0, strTemp );
		nShowDlg = 1;
	}

	int nRet = IDOK;
	if( nShowDlg != 0 )
	{
		CErrorDlg dlg;
		dlg.SetTitle( strTitle );
		dlg.SetMessage( strErrMsg );
		dlg.SetButtonStatus( TRUE );

		nRet = dlg.DoModal();
	}

	return nRet;
}

void pa::ShowPowerOffDialog()
{
	CString strTitle;
	CString strErrMsg;

	strTitle.Format( _T(" Turn off power ") );
	strErrMsg.Format( _T(" > turn off power ") );

	CErrorDlg dlg;
	dlg.SetTitle( strTitle );
	dlg.SetMessage( strErrMsg );
	dlg.SetButtonStatus( FALSE );
	dlg.DoModal();
}

// Coordinate Offset 값의 범위를 비교 한다
BOOL pa::CHECK_COORD_OFFSET_RANGE(CString& strErrMsg)
{
	BOOL bRet = TRUE;
	double	fx_min = pa::PPAStatus->GetCoordinateOffsetDataRange()->fMin[pa::AXIS_X];
	double	fx_max = pa::PPAStatus->GetCoordinateOffsetDataRange()->fMax[pa::AXIS_X];
	double	fy_min = pa::PPAStatus->GetCoordinateOffsetDataRange()->fMin[pa::AXIS_Y];
	double	fy_max = pa::PPAStatus->GetCoordinateOffsetDataRange()->fMax[pa::AXIS_Y];
	double	fz_min = pa::PPAStatus->GetCoordinateOffsetDataRange()->fMin[pa::AXIS_Z];
	double	fz_max = pa::PPAStatus->GetCoordinateOffsetDataRange()->fMax[pa::AXIS_Z];
	double	z_org_offset = 0.0; 

	CString strTemp;
	strErrMsg.Format(_T("Coordinate offset is out of range \r\n"));

	// X, Y축 비교. 
	// 비교는 G54부터 
	for( int i = (int)COORD_G54; i<(int)COORD_NUM; i++ )
	{
		double fx = pa::PConfig->pConfig_->fCoordOffset[i][pa::AXIS_X];
		double fy = pa::PConfig->pConfig_->fCoordOffset[i][pa::AXIS_Y];

		if( fx < fx_min || fx > fx_max ) {
			strTemp.Format(_T(" - G%d X(%.3f), %.3f~%.3f\r\n"), 54+i, fx, fx_min, fx_max);
			strErrMsg += strTemp;
			bRet = FALSE;
		}
		if( fy < fy_min || fy > fy_max ) {
			strTemp.Format(_T(" - G%d Y(%.3f), %.3f~%.3f\r\n"), 54+i, fy, fy_min, fy_max);
			strErrMsg += strTemp;
			bRet = FALSE;
		}
	}

	// Z축 비교 
	z_org_offset = PConfig->pConfig_->fOptionData[OPTION_ZAXIS_ORIGIN_OFFSET];
	if( z_org_offset < fz_min && z_org_offset > fz_max )
	{
		strTemp.Format(_T("- ZOffset Z(%.3f), %.3f~%.3f\r\n"), z_org_offset, fz_min, fz_max);
		bRet = FALSE;
	}

	return bRet;
}

BOOL pa::CHECK_TEACH_POINT_RANGE(CString& strErrMsg)
{
	BOOL bRet = TRUE;
	int	nCheckPoint[] = 
	{
		TEACHING_POINT_TOOL1, TEACHING_POINT_TOOL2, TEACHING_POINT_TOOL3, TEACHING_POINT_TOOL4, 
		TEACHING_POINT_TOOL5, TEACHING_POINT_TOOL6, TEACHING_POINT_TOOL7, TEACHING_POINT_TOOL8,
		TEACHING_POINT_TOOL9, TEACHING_POINT_TOOL10, TEACHING_POINT_TOOL11, TEACHING_POINT_TOOL12,
		TEACHING_POINT_TOOL13, TEACHING_POINT_TOOL14, TEACHING_POINT_TOOL15, TEACHING_POINT_TOOL16, 
		TEACHING_POINT_SENSING_UP, TEACHING_POINT_SENSING_DN
	};
	double	fx_min	= pa::PPAStatus->GetPowerOnTestConfig()->toolpocket_x_min;
	double	fx_max	= pa::PPAStatus->GetPowerOnTestConfig()->toolpocket_x_max;
	double	fy_min	= pa::PPAStatus->GetPowerOnTestConfig()->toolpocket_y_min;
	double	fy_max	= pa::PPAStatus->GetPowerOnTestConfig()->toolpocket_y_max;

	int num_tools = pa::MODEL_INFO.GetNumTool();
	CString strTemp;
	strErrMsg.Format(_T("Teaching point is out of range \r\n"));

	if( pa::PPAStatus->GetPowerOnTestConfig()->IsLoaded == 0 )
	{
		// return FALSE;
		strTemp.Format(_T(" - Power on test config file not loaded\r\n"));
		strErrMsg += strTemp;
		bRet = FALSE;
	}
	else 
	{
		// Tool Pocket 위치가 범위 안에 들어있는지 확인한다 
		for( int i = 0; i<num_tools; i++ )
		{
			double fx = pa::PConfig->pConfig_->fTeachingPoint[nCheckPoint[i]][pa::AXIS_X];
			double fy = pa::PConfig->pConfig_->fTeachingPoint[nCheckPoint[i]][pa::AXIS_Y];

			if( fx < fx_min || fx > fx_max ) {
				strTemp.Format(_T(" - Tool %d X(%.3f), %.3f~%.3f\r\n"), fx, fx_min, fx_max);
				strErrMsg += strTemp;
				bRet = FALSE;
			}
			if( fy < fy_min || fy > fy_max ) {
				strTemp.Format(_T(" - Tool %d Y(%.3f), %.3f~%.3f\r\n"), fy, fy_min, fy_max);
				strErrMsg += strTemp;
				bRet = FALSE; 
			}
		}

		// Tool Sensor 의 위치를 검사 한다 
		for( int i = 16; i<18; i++ )
		{
			double fx = pa::PConfig->pConfig_->fTeachingPoint[nCheckPoint[i]][pa::AXIS_X];
			double fy = pa::PConfig->pConfig_->fTeachingPoint[nCheckPoint[i]][pa::AXIS_Y];

			if( fx < fx_min || fx > fx_max ) {
				strTemp.Format(_T(" - Tool sensing %s X(%.3f), %.3f~%.3f\r\n"), 
					(i==16) ? _T("up") : _T("down"), 
					fx, fx_min, fx_max);
				strErrMsg += strTemp;
				bRet = FALSE;
			}
			if( fy < fy_min || fy > fy_max ) {
				strTemp.Format(_T(" - Tool sensing %s Y(%.3f), %.3f~%.3f\r\n"), 
					(i==16) ? _T("up") : _T("down"), 
					fy, fy_min, fy_max);
				strErrMsg += strTemp;
				bRet = FALSE; 
			}
		}
	}

	return bRet;
}

BOOL pa::CHECK_MULTIORIGIN_RANGE(CString& strErrMsg)
{
	TCHAR	AXIS[6] = {_T('X'), _T('Y'), _T('Z'), _T('X'), _T('Y'), _T('Z')};
	BOOL	bRet = TRUE;
	int		nNumGCode = pa::PPAStatus->GetMultiOriginData()->nNumGCode;

	double	fmin = pa::PPAStatus->GetMultiOriginData()->fOffset_Min_;
	double	fmax = pa::PPAStatus->GetMultiOriginData()->fOffset_Max_;
	int		nNumAbutment = pa::PPAStatus->GetMultiOriginData()->nNumAbutment; 
	CString strTemp;
	strErrMsg.Format(_T("Multiorigin data is out of range \r\n"));

	for( int i = 0; i<nNumGCode; i++ )
	{
		for (int j = 0; j<nNumAbutment; j++)
		{
			for( int k = 3; k<6; k++ )
			{
				double fVal = pa::PPAStatus->GetMultiOriginData()->hMultiOrigin[i].fOffset[j][k];
				if( fVal < fmin || fVal > fmax ) 
				{
					int gcode = pa::PPAStatus->GetMultiOriginData()->hMultiOrigin[i].nGcode;
					strTemp.Format(_T(" - G%d.%d %c(%.3f), %.3f~%.3f\r\n"), 
						gcode,
						j+1,
						AXIS[k], 
						fVal, 
						fmin, fmax);
					strErrMsg += strTemp;

					bRet = FALSE;
				}
			}
		}
	}

	return bRet;
}

//////////////////////////////////////////////////////////////////////////

