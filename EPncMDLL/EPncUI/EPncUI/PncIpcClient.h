#pragma once

class CPncIpcClient
{
private:
	hcipc::CIpcQueue	*pIpcClient_;

public:
	BOOL Initialize( CString& strErrMsg );
	void Destroy();

	void Send( pa::SIpcCommCommand* pCommand );

	//////////////////////////////////////////////////////////////////////////

	void Emergency();

	void ErrorReset();

	void Home();

	void Open( int nIndex );

	void Close();

	void Run( int dwStartLine );

	void Pause();

	void Stop();

	//////////////////////////////////////////////////////////////////////////

	void SendCommand( char* p, DWORD dwTimeout );

	void SendMDACommand( char* p );

	void SendMacroCommand(pa::EN_COMMAND macro_no, char* param, DWORD dwTimeout);

	void Servo( pa::EN_AXIS axis, BOOL bOnOff );

	void StartJog( pa::EN_AXIS axis, BOOL dir, BOOL cnt, double dist );

	void StopJog( pa::EN_AXIS axis, BOOL dir );

	void ToolClamp( BOOL bClamp );

	void BlockClamp( BOOL bClamp );

//	void Melody( pa::EN_MELODY hMelody );

	void ATCDoor( BOOL bOpen );

	void ResetToolUsingTime( int nToolNo, DWORD dwMaximumTime );
	void SetToolMaximumTime( int nToolNo, DWORD dwMaximumTime );

	void ClearToolError( int nToolNo );

	void AutoLoaderReFill();

	void StopAutoLoaderReFill();

	void SaveAutoLoaderConfig();

	void UploadCoordinateOffset();
	void UploadTeachingPoint();
	void UploadOption();
	void UploadAutoLoaderTeachingPoint();
	void UploadFlowSensorData();
	void UploadSoftLimit();

	void DownloadCoordinateOffset();
	void DownloadTeachingPoint();
	void DownloadOption();
	void DownloadAutoLoaderTeachingPoint();
	void DownloadFlowSensorData();
	void DownloadSoftLimit();

	//////////////////////////////////////////////////////////////////////////
	// 2017.03.24 
	void UploadOperationM28();
	void DownloadOperationM28();
	//////////////////////////////////////////////////////////////////////////

// 	void SaveParam();

	void MoveReadyPosition();
	void ProcManualButton(int id);
	void MoveAutoLoaderReadyPosition();

	void SetHomeOffset();
	void SetHomeOffsetAB();

	//////////////////////////////////////////////////////////////////////////
	// Manual Operation
	//////////////////////////////////////////////////////////////////////////

	void ALR_OpenDoor();	
	void ALR_CloseDoor();
	void ALR_Gripper_Grip();
	void ALR_Gripper_Ungrip();
	void ALR_Hand_Forward();
	void ALR_Hand_Backward();
	void ALR_Rotate_Cassette();
	void ALR_Rotate_XYStage();
	void ALR_GetBlockFromCassette( int nBlockNo );
	void ALR_PutBlockToCassette( int nBlockNo );
	void ALR_LoadingBlockToXYStage( int nLoadUnload );
	void ALR_ReturnArmToAcssette( int nLoadUnload );
	void ALR_ExtendArmToStage( int nLoadUnload );
	void ALR_UnloadingBlockToCassette( int nLoadUnload );

	void ALR_BlockSensingPosition( int nBlockNo );
	void ALR_BlockBarcodeReadPosition( int nBlockNo );
	void ALR_ReadBarcode();
	void ALR_BlockExchangePosition();
	void ALR_BlockExchangePositionHolderReturn();
	void ALR_BlockExchangePosiiton_M892();	// for put 
	void ALR_BlockEXchangePosition_M792();	// for get  
	void ALR_HandRetrect_M883();
	void ALR_HandExtend_M883();

	void ALR_BlockGetPosition(int nBlockNo);

	void XYS_Gripper_Grip();
	void XYS_Geipper_Ungrip();
	void XYS_Gripper_Up();
	void XYS_Gripper_Donw();
	void XYS_MoveBlockLoadPos( int nLoadUnload );
	void XYS_MoveBlockWorkPos();
	void XYS_Gripper_To_Cassette();
	void XYS_Gripper_To_Worksapce();

	//////////////////////////////////////////////////////////////////////////
	//
	//////////////////////////////////////////////////////////////////////////
	
	void SaveToolTotalTime();

	//////////////////////////////////////////////////////////////////////////
	//
	//////////////////////////////////////////////////////////////////////////

	void Start_AutoCal_CoordinateOffset();
	void Stop_AutoCal_CoordinateOffset();

	void Start_AutoTeach_MultiOrigin();
	void Stop_AutoTeach_MultuOrigin();

	void Start_AutoTeach_ToolPocket();
	void Stop_AutoTeach_ToolPocket();

	void Start_SA_AutoCal_CoordinateOffset_A();
	void Stop_SA_AutoCal_CoordinateOffset_A();

	void Start_SA_AutoCal_CoordinateOffset_XYZ();
	void Stop_SA_AutoCal_CoordinateOffset_XYZ();

	//////////////////////////////////////////////////////////////////////////
	//
	//////////////////////////////////////////////////////////////////////////

	void CleanRoom( BOOL bOn );

	//////////////////////////////////////////////////////////////////////////
	//
	//////////////////////////////////////////////////////////////////////////

	void ChangeIPAddress( pa::EN_CHANGE_IP change_ip );		// board. 0:pa, 1:io

	void UploadIPAddress();						// ip주소를 읽어서 저장한다 

	//////////////////////////////////////////////////////////////////////////
	//
	//////////////////////////////////////////////////////////////////////////
		
	void Start_ATCTest();
	void Stop_ATCTest();

	//////////////////////////////////////////////////////////////////////////

	void ResetOrigin( int axis_no );			// 원점 재설정 기능
	
	void ReturnItems();

	void AutoloaderInitPos();					// Autoloader의 hand를 초기 위치로 이동 

	//////////////////////////////////////////////////////////////////////////

	void SendWPAR();

	void SendSALF();

	void SendSFSF();

// 	void SpindleRunError();
// 
// 	void DoorOpBeforeRun();

	void Move_ReadyPos_For_AutoCal();

	void SendSaveFlash();

	//////////////////////////////////////////////////////////////////////////
	// 20241127 
	void Start_Autoloader_LongRun_Test();
	void Stop_Autoloader_LongRun_Test();

public:
	CPncIpcClient(void);
	~CPncIpcClient(void);
};

extern CPncIpcClient	*PPNC_IPC_CLIENT;

