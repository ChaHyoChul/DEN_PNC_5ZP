#pragma once

#include "barcode_comm.h"

namespace pa
{
//////////////////////////////////////////////////////////////////////////

// 각 함수는 함수에서 사용하는 Command의 index를 리턴한다 
// 리턴 받은 index는 Wait 함수에 사용한다 
//	> blocking 변수가 없으면, 무조건 대기 
//	> isBlock이 TRUE일 경우, 함수 내부에서 Wait 하고, 0을 리턴 한다 

class CManualButtonOperationInfo 
{
public:
	struct SOperInfo 
	{
		int type;				// 0: point dtaa 1: macro, 2: position 
		int pointdata_no;		//
		int macro_no;			// 
		double position[5];		//
	};

	int nNum_;
	SOperInfo oper_info_[10];

	void Load();

	CManualButtonOperationInfo();
	~CManualButtonOperationInfo();
};


class CPAMotion
{
	CRITICAL_SECTION hCS_;

public:
	enum EN_STATE
	{
		CLOSE = 0,		// 닫히다 
		OPEN = 1,		// 열리다 
		UNCLAMP = 2,	// 놓다 
		CLAMP = 3		// 잡다 
	};
	
	CManualButtonOperationInfo hManualButtonOperInfo_;

public:
	void HALT();												// RND_HALT
	void RST();													// RND_RST
	void INIT();												// RND_INIT
	void MODE( CPAAsyncComm::EN_PA_RUNMODE hRunMode );			// RND_MODE
	void STREAM();												// RND_STREAM
	void PAUSE_MCODE_THREAD();										// RND_PAUSE_STREAM_THREAD
	void RESUME_MCODE_THREAD();									// RND_RESUME_STREAM_THREAD
	void STOP( int is_stream = 0 );								// RND_STOP
	void PAUSE();												// RND_PAUSE
	void CONTINUE();											// RND_CONTINUE
	void STATUS();												// RND_STATUS
	CPAAsyncComm::EN_COMMAND MDA( BOOL blocking, char* pCommand );	// RND_MDA
	void ATTACH( int mode );										// RND_ATTACH
	CPAAsyncComm::EN_COMMAND COMMAND( BOOL blocking, char* pcommand );	// RND_COMMAND 

	CPAAsyncComm::EN_COMMAND HOME( BOOL blocking );				// RND_HOME
	CPAAsyncComm::EN_COMMAND ORG( BOOL blocking );				// RND_ORG
	void JOG( EN_AXIS hAxis, BOOL bDir, BOOL bStep, double fStepDist );		// JOG 
	void JSTOP();															//
	void RJSS();												// Read Jog Speed 
	void WJSS( int jog_speed );									// Set Jog Speed
	void RCFG( EN_COORDINATE hCoordNo );						// Get Coordinate Offset 
	void WCFG( int coordno, double val[] );						// Set Coordinate Offset 
	void RTCP(EN_TEACHING_POINT hTeachingPoint);				// Get Teaching Point 
//	void WTCP( int index, int tp_no, double val[] );			// Set Teaching Point 
	void WTCP(EN_TEACHING_POINT hTeachingPoint);
	void RZOO();												// Get Z-Offset 
	void WZOO( double z_offset );								// Set Z-Offset 
	void RTHS();												// Get Tool Sensing High Speed 
	void WTHS( int high_speed );								// Set Tool Sensing High Speed 
	void RTLS();												// Get Tool Sensing Low Speed
	void WTLS( int low_speed );									// Set Tool Sensing Low Speed 

	void IOT( int bit, int signal );							// Output Signal 

	void RND_STATE();											// RND_STATE 
	void RND_AES();												// RND_AES
	void RND_ASS();												// RND_ASS
	CPAAsyncComm::EN_COMMAND RND_MMA( BOOL blocking, double position[] );	// RND_MMA
	CPAAsyncComm::EN_COMMAND RND_MMI( BOOL blocking, double position[] );	// RND_MMI
	
	CPAAsyncComm::EN_COMMAND DO_MEASURE( BOOL blocking, 
		EN_AXIS hAxis, 
		double in_pitch, double out_pitch, int speed_for_measure_pos, int measure_count, 
		double f1st_max_distance, double f2st_measure_offset );		// DO_MEASURE
	void GET_MEASURE_RESULT();										// GET_MEASURE_RESULT

	void RTMG();						// Get Tool Sensing Margin
	void WTMG( double fval );			// Set Tool Sensing Margin
	void RMAXL();						// Get S/W Limit+ 
	void RMINL();						// Get S/W Limit-
// 	void WMAXL( double fval[] );		// Set S/W Limit+
// 	void WMINL( double fval[] );		// Set S/W Limit-
	void WMAXL( int axis, double fmax, double fmin );

	void RENABLE();
	void RDISABLE();

	void S_INIT();

	void M140();
	void M141();
	void M142();
	void M143();
	void M144();
	void M145();
	void M146();
	void M147();
	void toolReturn_148();

	void M05();		// Spindle Stop
	void M29();		// 집진기/물펌프 Stop

	void RND_SUHO();	// Set Home Offset 

	void VER();

	void RND_STIN( int tool_no, double tool_length, int tool_length_update_flag );
	void WDSSZ( double disk_thickness );
	
	void RND_SABHO();		// 

	void SORZ( BOOL blocking );			//

	//////////////////////////////////////////////////////////////////////////

	BOOL MotionDone( CPAAsyncComm::EN_COMMAND hCommand, BOOL isMotorStop );
	BOOL IsMotorStop();
	BOOL IsMotorStopAutoloader();

	//////////////////////////////////////////////////////////////////////////

	void EMO( EN_PNC_ERR hErrCode );							// 비상 정지 
	void ErrorReset();											// 제어기 에러 리셋 

	void ToolClamp( EN_STATE hState );							// Tool Clamp/Unclamp
	void BlockClamp( EN_STATE hState );							// Block Clamp/Unclamp
	void ATCDoor( EN_STATE hState );							// Door Open/Close
	void ClearRoom( BOOL bOn );									//

	void SendCommand( char* command, char* response, int len, DWORD dwTimeout );
	void SendMDACommand( char* mda_command );

	void UploadSoftLimit();
	void DownloadSoftLimit();

	void MoveReadyPos();
	void MoveManualButton(int id);
	void doMoveMacro(int macro_no);
	void doMovePosition(double x, double y, double z, double a, double b);

	//////////////////////////////////////////////////////////////////////////
	// 2017.01.11
	void RTPPO();
	void WTPPO( double offset );
	//////////////////////////////////////////////////////////////////////////
	// 2017.01.12 
	void RADR();
	void WADR( char* pNewAddress );
	void RRIOADR();
	void WRIOADR( char* pNewAddress );
	void ChangeIPAddress( EN_CHANGE_IP change_ip );
	void UploadIPAddress();
	//////////////////////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////////////////////
	// 2017.03.02 
	void RALP();
	void WALP();

	//////////////////////////////////////////////////////////////////////////
	// 2017.08.31 
	void ResetOrigin( EN_AXIS hAxis, BOOL blocking );

	//////////////////////////////////////////////////////////////////////////
	// 마지막으로 발생한 에러를 저장한다 
	//////////////////////////////////////////////////////////////////////////
	EN_ERR	hLast_Err;
	int		nLast_ErrCode;

	barcode_comm barcodeComm;	// For the barcode reader inside the autoloader.
	int ReadBarcode();
	void SendMotionCommand( pa::CPAAsyncComm::EN_COMMAND cmd, BOOL blocking );
	void SendMotionCommand( pa::CPAAsyncComm::EN_COMMAND cmd, BOOL blocking, int param );

	void SendMotionCommandEx(int portno, pa::CPAAsyncComm::EN_COMMAND cmd, BOOL blocking);
	void SendMotionCommandEx(int portno, pa::CPAAsyncComm::EN_COMMAND cmd, BOOL blocking, int param);

	void putItemToCassette_752( int slotIndex );
	void autoLoaderHandGrip_777( );
	void autoLoaderHandUngrip_778( );
	void itemPasserUp_779( );
	void itemPasserDown_780( );
	void itemPasserGrip_781( );
	void itemPasserUngrip_782( );
	void moveItemPasserToExchangePosition_783(int portNo, int isUnload);
	void itemPasserMoveToWorkPosition_784( );
	void autoLoaderHandToExchangePosition_785(int portNo, int isUnload);
	void autoLoaderHandToCasettePosition_786( int isUnload );
	void workSpaceClean_787( int isPostMill );
	void workSpaceGrip_912( );
	void workSpaceUngrip_913( );
	void workSpaceDoubleGrip_914();

	void itemAirBlow_789();

private:
	void resetLastErrorInfo() {
		hLast_Err		= ERR_NUM;
		nLast_ErrCode	= 0;
	}
public:
	void SetLastErrorInfo( EN_ERR err, int err_code ) {
		hLast_Err		= err;
		nLast_ErrCode	= err_code;
	}

	//////////////////////////////////////////////////////////////////////////
	// Stream 모드 제어 
	//////////////////////////////////////////////////////////////////////////
private:
	DWORD	dwStreamTimeout_;
	SOCKET	hSockStream_;
	void stream_send_and_receive( char* pCommand, int* state_code, int* line_no, int* buffer_count );

public:
	void StartStreamMode();											// stream 모드를 시작하고, stream용 scoket 을 연결한다.  
	void StopStreamMode();											// stream 모드를 종료 한다 
	int  SendStreamCommand( char* pCommand, BOOL bPrepareCmd );		// stream 모드로 gcode를 전송 한다. b가 false일 경우, ?를 전송한다		
	BOOL IsStopStreamMode();										// steram 모드가 stop 이면 True를 리턴 한다 

	// 2017.06.13 
	//////////////////////////////////////////////////////////////////////////
	// AutoLoader 제어 
	//////////////////////////////////////////////////////////////////////////
	void AL_ALHOME(BOOL blocking);													// 2025.04.12. ALHOME 명령 추가				
	void AL_MoveBlockSideDooPosition_M792( BOOL blocking );							// 오토로더를 Slide Door 위치까지 이동한다 
	void AL_MoveBlockSensingPosition_M753( BOOL blocking, int nIndex );				// Index 번째 블록의 감지 위치로 이동 
	void AL_MoveDiskBarcodeReadingPosition_M754( BOOL blocking, int nIndex );		// index 번째 디스크의 바코드 리딩 위치로 이동 
	BOOL AL_IsBlockSensing();														// 블록이 감지 되는지 확인 
	BOOL IsItemInWorkSpace();														// 블록이 감지 되는지 확인 
	BOOL IsItemInItemPasser();														// 블록이 감지 되는지 확인 
	BOOL IsItemInAutoLoaderHand();														// 블록이 감지 되는지 확인 
	void AL_MoveBlockFromCassetteToPNC_M757( BOOL blocking, int nIndex );			// Index 번째 블록을 Cassette에서 PNC로 이송 
	void AL_MoveBlockFromPNCToCassette_M758( BOOL blocking, int nIndex );			// PNC에 있는 블록을 Cassette의 Index 번째 위치로 이송   
	BOOL AL_Init_Loader_ARM( BOOL bResetStep );										// 초기화 할 때, Loader의 팔을 접고, 카세트 쪽으로 회전하는 동작 
	BOOL AL_Init_PNC_ARM( BOOL bResetStep );										// 초기화 할 때, PNC의 팔을 올린다 
	void AL_GripperGrip_M777( BOOL blocking );										// Autoloader의 Gripper Grip
	void AL_GripperUngrip_M778( BOOL blocking );									// Autoloader의 Gripper Ungrip

	void getItemFromCassette_751( BOOL blocking, int slotIndex );
	void AL_M761( BOOL blocking, int param );
	void AL_M762( BOOL blocking, int param );

	void AL_SideDoorOpen_M771(BOOL blocking);
	void AL_SideDoorClose_M772(BOOL blocking);
	void AL_HandToWorkSpace_M776(BOOL blocking);
	void AL_HandToCassette_M751(BOOL blocking);

	void AL_BlockExchangePosiiton_M892(BOOL blocking);
	void AL_Hand_Forward_M774(BOOL blocking);
	void AL_Hand_Retrect_M883(BOOL blocking, char* param); 
	void AL_Rotate_Cassette_M775(BOOL blocking);
	void AL_Hand_Backward_M773(BOOL blocking);

	//////////////////////////////////////////////////////////////////////////
	// Select M28/M29 
	//////////////////////////////////////////////////////////////////////////
	void GWVF( BOOL blocking );
	void SWVF( BOOL blocking, int nSelectM28 );

	//////////////////////////////////////////////////////////////////////////
	// 
	void RND_MSC();

	//////////////////////////////////////////////////////////////////////////
	// 2018.02.27 공압 사용 유무 및 interval value download 
	void RND_SALF( BOOL blocking, int using_air, int interval, int sensor_type );

	//////////////////////////////////////////////////////////////////////////
	// 
	void RND_CDT();
	void RND_CDT2();

	//////////////////////////////////////////////////////////////////////////
	// 2018.05.16 워터 플로우 센서 측정 파라메타를 전달 한다 
	void RND_SFSF( BOOL blocking, int using_waterflow_sensor, int startTimeout, int sensingTimeout );

	//////////////////////////////////////////////////////////////////////////
	// 2020.02.18 퍼지에어 홀딩 타임 파라메타를 전달 한다 
	void RND_WPAR( BOOL blocking, int purge_air_hold_time );

	//////////////////////////////////////////////////////////////////////////
	// 2023.10.30 
	void RND_SAVEFLASH(BOOL blocking);

	// 2024.08.22 
	void AL_Abs_Move_Z(BOOL blocking, double pos);

	// 2025.04.12 
	void RND_InitPosALHand(BOOL blocking);	// AL 핸드를 초기 위치로 이동한다 

public:
	CPAMotion(void);
	~CPAMotion(void);

	static BOOL NOT_CHECK_STATUS;
	static BOOL STREAM_MODE_ERROR;
};

//////////////////////////////////////////////////////////////////////////
}
