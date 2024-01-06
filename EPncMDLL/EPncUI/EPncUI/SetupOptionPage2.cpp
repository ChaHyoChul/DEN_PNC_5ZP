// SetupOptionPage2.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "SetupOptionPage2.h"


// CSetupOptionPage2 대화 상자입니다.

IMPLEMENT_DYNCREATE(CSetupOptionPage2, CDialogListPage)

CSetupOptionPage2::CSetupOptionPage2(CWnd* pParent /*=NULL*/)
	: CDialogListPage(CSetupOptionPage2::IDD, pParent)
	, nSelectOperationM28_(0)
	, nToolErrOccureHandingCode_(0)
{
	bEnableDownloadButton_ = FALSE;
}

CSetupOptionPage2::~CSetupOptionPage2()
{
}

void CSetupOptionPage2::DoDataExchange(CDataExchange* pDX)
{
	CDialogListPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CHECK_DEMO_MODE, chkDemoMode_);
	DDX_Radio(pDX, IDC_RADIO_SELECT_OPER_M28_WET, nSelectOperationM28_);
	DDX_Radio(pDX, IDC_RADIO_TOOL_ERR_OCCURED_STOP, nToolErrOccureHandingCode_);
	DDX_Control(pDX, IDC_CHECK_INVALID_NC_CODE, chkInvalidNcCode_);
	DDX_Control(pDX, IDC_CHECK_NC_FILE_TAG, chkNcFileTag_);
	DDX_Control(pDX, IDC_CHECK_MACHINE_ID, chkMachineID_);
	DDX_Control(pDX, IDC_CHECK_TRANSFORM_COORDINATE, chkTransformCoord_);
	DDX_Control(pDX, IDC_CHECK_USE_MULTIPLE_READY_POS, chkUseMoreReadyPos_);
	DDX_Control(pDX, IDC_CHECK_USE_CONFIRMATION_BEFORE_MOVING, chkConfirmBeforeMoving_);
	DDX_Control(pDX, IDC_CHECK_AUTO_SELECT_M28_TYPE, chkAutoSelectM28Type_);
}

void CSetupOptionPage2::StartPageWork()
{
	bEnableDownloadButton_ = FALSE;

	//////////////////////////////////////////////////////////////////////////
	//
	upload_to_pc();
	//////////////////////////////////////////////////////////////////////////
	updateControlState();
	updateState();

	SetTimer( 1, 200, NULL );
}

void CSetupOptionPage2::StopPageWork()
{
	KillTimer( 1 );
}

void CSetupOptionPage2::UpdatePage()
{

}

// 컨트롤러 상태를 표시 한다 
void CSetupOptionPage2::updateState()
{
	CString strTemp;

	// 2017.03.24 
	//	- 제어기에서 읽어서 표시하기 때문에 모델 구분이 필요 없음 
	// nSelectOperationM28_ = pa::PSWConfig->GetConfigData()->nSelectM28Operation;
	// 2023.11.01 
	switch (pa::MODEL_INFO.GetM28Type())
	{
	case pa::SModelInfo2::M28_TYPE_WET: nSelectOperationM28_ = pa::SModelInfo2::M28_TYPE_WET; break; 
	case pa::SModelInfo2::M28_TYPE_DRY: nSelectOperationM28_ = pa::SModelInfo2::M28_TYPE_DRY; break; 
	case pa::SModelInfo2::M28_TYPE_Z_WET: nSelectOperationM28_ = pa::SModelInfo2::M28_TYPE_Z_WET; break;
	case pa::SModelInfo2::M28_TYPE_SELECT: 
		nSelectOperationM28_ = pa::PSWConfig->GetConfigData()->nSelectM28Operation;
		break; 
	}
	//////////////////////////////////////////////////////////////////////////

	nToolErrOccureHandingCode_ = pa::PSWConfig->GetConfigData()->nToolErrorOccure_HandlingCode;

	chkInvalidNcCode_.SetCheck( pa::PSWConfig->GetConfigData()->bCheckInvalidNcCode );
	chkNcFileTag_.SetCheck( pa::PSWConfig->GetConfigData()->bCheckNcFileTag );
	chkMachineID_.SetCheck( pa::PSWConfig->GetConfigData()->bCheckMachineID );	
	chkAutoSelectM28Type_.SetCheck(pa::PSWConfig->GetConfigData()->bAutoSelectM28Type);
	chkTransformCoord_.SetCheck( pa::PSWConfig->GetConfigData()->bTransformNcFile );

	chkUseMoreReadyPos_.SetCheck( pa::PSWConfig->GetConfigData()->bUseMultipleReadyPos );	
	chkConfirmBeforeMoving_.SetCheck( pa::PSWConfig->GetConfigData()->bConfirmBeforeMoving );	

	UpdateData( FALSE );
}

// 제어기에서 PC로 데이터를 전송 한다 
void CSetupOptionPage2::upload_to_pc()
{

}

void CSetupOptionPage2::updateControlState()
{
	static int PREV_STATE = -1;
	int	curr_state = ( pa::PPAStatus->GetRunMode() == pa::RUNMODE_STOP ) ? 1 : 0;

	//////////////////////////////////////////////////////////////////////////
	//
	if( pa::GET_CURRENT_USERMODE() < pa::USER_MODE_MGR )
	{
		// 모든 컨트롤 disable 
// 		chkUsingAutoloader_.EnableWindow( FALSE );
// 		chkUsingAutoloaderSensor_.EnableWindow(FALSE);
// 		chkUsingAutoloaderAirBlow_.EnableWindow(FALSE);
// 		chkUsingOpPanel_.EnableWindow( FALSE );
// 		chkUsingDetectBlockSensor_.EnableWindow( FALSE );
// 		btnBlockGripInterval_.EnableWindow( FALSE );
// 		chkUsingFlowSensor_.EnableWindow( FALSE );
//		((CButton*)GetDlgItem(IDC_BUTTON_FLOW_SENSOR_TIMEOUT))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_WET))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_DRY))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_Z_WET))->EnableWindow( FALSE );
// 		chkUsingAirPressureLimit_.EnableWindow( FALSE );
// 		btnPurgeAirHoldTime_.EnableWindow(FALSE);
// 		chkUsingOpPanel_.EnableWindow( FALSE );
// 		btnAirPressureInterval_.EnableWindow( FALSE );
// 		((CButton*)GetDlgItem(IDC_BUTTON_SAVE))->EnableWindow( FALSE );
// 		((CButton*)GetDlgItem(IDC_BUTTON_LOAD_FROM_FILE))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_OCCURED_STOP))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_RESTART_FROM_TOOL_CHANGE_LINE))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_OCCURED_RESTART_FROM_BEGIN))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_OCCURED_START_NEXT_NC_FILE))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_OCCURED_USER_CONFIRM))->EnableWindow( FALSE );
// 		chkUsingSpindleAirPurge_.EnableWindow( FALSE );
// 		((CStatic*)GetDlgItem(IDC_STATIC_PURGE_AIR_HOLD_TIME))->EnableWindow(FALSE);
		((CButton*)GetDlgItem(IDC_CHECK_INVALID_NC_CODE))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_CHECK_NC_FILE_TAG))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_CHECK_TRANSFORM_COORDINATE))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_CHECK_USE_MULTIPLE_READY_POS))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_CHECK_USE_CONFIRMATION_BEFORE_MOVING))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_CHECK_AUTO_SELECT_M28_TYPE))->EnableWindow(FALSE);
		chkDemoMode_.EnableWindow( FALSE );
// 		chkUsingFlowSensor_.EnableWindow( FALSE );
// 		((CButton*)GetDlgItem(IDC_BUTTON_FLOW_SENSOR_TIMEOUT))->EnableWindow( FALSE );
// 		((CStatic*)GetDlgItem(IDC_STATIC_FLOW_SENSOR_TIMEOUT))->EnableWindow( FALSE );
// 		((CButton*)GetDlgItem(IDC_CHECK_USING_LOGGING))->EnableWindow( FALSE );

//		((CButton*)GetDlgItem(IDC_BUTTON_FLOW_SENSOR_START_TIMEOUT))->EnableWindow(FALSE);
		((CButton*)GetDlgItem(IDC_CHECK_MACHINE_ID))->EnableWindow(FALSE);

		// 나머지 Static Control 
// 		((CStatic*)GetDlgItem(IDC_STATIC_AIR_PRESSURE_INTERVAL))->EnableWindow(FALSE);
// 		((CStatic*)GetDlgItem(IDC_STATIC_BLOCK_GRIP_INTERVAL))->EnableWindow(FALSE);
		((CStatic*)GetDlgItem(IDC_STATIC_SELECT_M28_OPERATION))->EnableWindow(FALSE);
		((CStatic*)GetDlgItem(IDC_STATIC_TOOL_ERROR_MSG))->EnableWindow(FALSE);
		((CStatic*)GetDlgItem(IDC_STATIC_NCFILE_LOADING))->EnableWindow(FALSE);
		((CStatic*)GetDlgItem(IDC_STATIC_READY_POSITIONS))->EnableWindow(FALSE);

		PREV_STATE = -1;
		return ;
	}
	//////////////////////////////////////////////////////////////////////////
	{
		PREV_STATE = curr_state;

#ifdef _USE_AUTOLOADER_ 

		// 2017.06.22 bychul2. 
// 		BOOL bEnableAutoLaoder = (pa::MODEL_INFO.GetAutoLoaderType() == pa::SModelInfo2::AL_TYPE_NONE) ? FALSE : TRUE;
// 		if( bEnableAutoLaoder == FALSE ) 
// 		{
// 			chkUsingAutoloader_.EnableWindow( bEnableAutoLaoder );
// // 			chkUsingDetectBlockSensor_.EnableWindow( bEnableAutoLaoder );
// 
// 			chkUsingAutoloaderSensor_.EnableWindow(FALSE);
// 			chkUsingAutoloaderAirBlow_.EnableWindow(FALSE);
// 		}
// 		else 
// 		{
// 			chkUsingAutoloader_.EnableWindow( curr_state );
// // 			chkUsingDetectBlockSensor_.EnableWindow( curr_state );
// 
// 			if (chkUsingAutoloader_.GetCheck() == 0)
// 			{
// 				chkUsingAutoloaderSensor_.EnableWindow(FALSE);
// 				chkUsingAutoloaderAirBlow_.EnableWindow(FALSE);
// 			}
// 			else 
// 			{
// 				chkUsingAutoloaderSensor_.EnableWindow(curr_state);
// 				chkUsingAutoloaderAirBlow_.EnableWindow(curr_state);
// 			}
// 		}

// 		btnBlockGripInterval_.EnableWindow( curr_state );
// 		((CStatic*)GetDlgItem(IDC_STATIC_BLOCK_GRIP_INTERVAL))->EnableWindow( curr_state );

		((CStatic*)GetDlgItem(IDC_STATIC_SELECT_M28_OPERATION))->EnableWindow( curr_state );	//
		switch( pa::MODEL_INFO.GetM28Type() )
		{
		case pa::SModelInfo2::M28_TYPE_WET:
			((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_WET))->EnableWindow( curr_state );			// WET
			((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_DRY))->EnableWindow( FALSE );				// DRY
			((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_Z_WET))->EnableWindow( FALSE );				// Zirconia WET 
			break;
		case pa::SModelInfo2::M28_TYPE_DRY:
			((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_WET))->EnableWindow( FALSE );				// WET
			((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_DRY))->EnableWindow( curr_state );			// DRY
			((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_Z_WET))->EnableWindow( FALSE );				// Zirconia WET 
			break;
		case pa::SModelInfo2::M28_TYPE_Z_WET:
			((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_WET))->EnableWindow( FALSE );				// WET
			((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_DRY))->EnableWindow( FALSE );				// DRY
			((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_Z_WET))->EnableWindow( curr_state );		// Zirconia WET 
			break; 
		case pa::SModelInfo2::M28_TYPE_SELECT:
		default:
			((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_WET))->EnableWindow( curr_state );			// WET
			((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_DRY))->EnableWindow( curr_state );			// DRY
			((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_Z_WET))->EnableWindow( curr_state );		// Zirconia WET 
			break;
		}
#else 
		chkUsingAutoloader_.EnableWindow( FALSE );
// 		chkUsingDetectBlockSensor_.EnableWindow( FALSE );
// 		btnBlockGripInterval_.EnableWindow( FALSE );
// 		((CStatic*)GetDlgItem(IDC_STATIC_BLOCK_GRIP_INTERVAL))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_WET))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_DRY))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_Z_WET))->EnableWindow( FALSE );	
		((CStatic*)GetDlgItem(IDC_STATIC_SELECT_M28_OPERATION))->EnableWindow( FALSE );
#endif 

// 		chkUsingAirPressureLimit_.EnableWindow( TRUE );
// 		chkUsingOpPanel_.EnableWindow( curr_state );

// 		btnAirPressureInterval_.EnableWindow( curr_state );

// 		((CButton*)GetDlgItem(IDC_BUTTON_SAVE))->EnableWindow( curr_state );
// 		((CButton*)GetDlgItem(IDC_BUTTON_LOAD_FROM_FILE))->EnableWindow( curr_state );

		((CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_OCCURED_STOP))->EnableWindow( curr_state );
		((CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_RESTART_FROM_TOOL_CHANGE_LINE))->EnableWindow( curr_state );
		((CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_OCCURED_RESTART_FROM_BEGIN))->EnableWindow( curr_state );
		((CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_OCCURED_START_NEXT_NC_FILE))->EnableWindow( curr_state );
		((CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_OCCURED_USER_CONFIRM))->EnableWindow( curr_state );

		((CButton*)GetDlgItem(IDC_CHECK_INVALID_NC_CODE))->EnableWindow( curr_state );
		((CButton*)GetDlgItem(IDC_CHECK_NC_FILE_TAG))->EnableWindow( curr_state );
		((CButton*)GetDlgItem(IDC_CHECK_TRANSFORM_COORDINATE))->EnableWindow( curr_state );
		((CButton*)GetDlgItem(IDC_CHECK_USE_MULTIPLE_READY_POS))->EnableWindow( curr_state );
		((CButton*)GetDlgItem(IDC_CHECK_USE_CONFIRMATION_BEFORE_MOVING))->EnableWindow( curr_state );
		((CButton*)GetDlgItem(IDC_CHECK_AUTO_SELECT_M28_TYPE))->EnableWindow(curr_state);

//		((CButton*)GetDlgItem(IDC_CHECK_USING_LOGGING))->EnableWindow( curr_state );

		chkDemoMode_.EnableWindow( curr_state );

// 		((CButton*)GetDlgItem(IDC_BUTTON_FLOW_SENSOR_START_TIMEOUT))->EnableWindow(curr_state);
		((CButton*)GetDlgItem(IDC_CHECK_MACHINE_ID))->EnableWindow(curr_state);

		//////////////////////////////////////////////////////////////////////////
		// Flow Sensor 옵션
		BOOL bEnableFlowSensor = (pa::MODEL_INFO.IsUsingFlowSensor() == 0) ? FALSE : TRUE;

// 		chkUsingFlowSensor_.EnableWindow( bEnableFlowSensor );
// 		((CButton*)GetDlgItem(IDC_BUTTON_FLOW_SENSOR_TIMEOUT))->EnableWindow( bEnableFlowSensor );
// 		((CStatic*)GetDlgItem(IDC_STATIC_FLOW_SENSOR_TIMEOUT))->EnableWindow( bEnableFlowSensor );

		//////////////////////////////////////////////////////////////////////////
		// PurgeAir 속성을 RND 모드에서만 변경할 수 있다 
		BOOL bPurgeEnable = FALSE;
		if (pa::GET_CURRENT_USERMODE() == pa::USER_MODE_RND)
		{
			bPurgeEnable = TRUE;
		}
// 		chkUsingSpindleAirPurge_.EnableWindow( bPurgeEnable );
// 		btnPurgeAirHoldTime_.EnableWindow( bPurgeEnable );
// 		((CStatic*)GetDlgItem(IDC_STATIC_PURGE_AIR_HOLD_TIME))->EnableWindow(bPurgeEnable);

		// 나머지 Static Control 
// 		((CStatic*)GetDlgItem(IDC_STATIC_AIR_PRESSURE_INTERVAL))->EnableWindow(TRUE);
// 		((CStatic*)GetDlgItem(IDC_STATIC_BLOCK_GRIP_INTERVAL))->EnableWindow(TRUE);
		((CStatic*)GetDlgItem(IDC_STATIC_SELECT_M28_OPERATION))->EnableWindow(TRUE);
		((CStatic*)GetDlgItem(IDC_STATIC_TOOL_ERROR_MSG))->EnableWindow(TRUE);
		((CStatic*)GetDlgItem(IDC_STATIC_NCFILE_LOADING))->EnableWindow(TRUE);
		((CStatic*)GetDlgItem(IDC_STATIC_READY_POSITIONS))->EnableWindow(TRUE);
	}	
}

//////////////////////////////////////////////////////////////////////////
//
BEGIN_MESSAGE_MAP(CSetupOptionPage2, CDialogListPage)
	ON_WM_DESTROY()
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_CHECK_DEMO_MODE, &CSetupOptionPage2::OnBnClickedCheckDemoMode)
END_MESSAGE_MAP()

// CSetupOptionPage2 메시지 처리기입니다.

BOOL CSetupOptionPage2::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE))
		return TRUE;

	return CDialogListPage::PreTranslateMessage(pMsg);
}

void CSetupOptionPage2::PreInitDialog()
{
	GetClientRect( &CUIrectSO );

	CDialogListPage::PreInitDialog();
}

BOOL CSetupOptionPage2::OnInitDialog()
{
	CDialogListPage::OnInitDialog();

	initControl(); 
	initM28Option();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CSetupOptionPage2::OnDestroy()
{
	fntCheckBox_.DeleteObject();
	fntButton_.DeleteObject();

	CDialogListPage::OnDestroy();
}

void CSetupOptionPage2::OnPaint()
{
	CPaintDC dc(this);

}

HBRUSH CSetupOptionPage2::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogListPage::OnCtlColor(pDC, pWnd, nCtlColor);

	pDC->SetBkMode(TRANSPARENT);

	if (nCtlColor==4) {
		hbr = (HBRUSH)brhBkgnd_;
	} else {
		int nID = pWnd->GetDlgCtrlID();
		switch (nID)
		{
		case IDC_STATIC_SELECT_M28_OPERATION:
		case IDC_CHECK_DEMO_MODE:
		case IDC_RADIO_SELECT_OPER_M28_WET:
		case IDC_RADIO_SELECT_OPER_M28_DRY:
		case IDC_RADIO_SELECT_OPER_M28_Z_WET:
		case IDC_STATIC_TOOL_ERROR_MSG:
		case IDC_RADIO_TOOL_ERR_OCCURED_STOP:
		case IDC_RADIO_TOOL_ERR_RESTART_FROM_TOOL_CHANGE_LINE:
		case IDC_RADIO_TOOL_ERR_OCCURED_RESTART_FROM_BEGIN:
		case IDC_RADIO_TOOL_ERR_OCCURED_START_NEXT_NC_FILE:
		case IDC_RADIO_TOOL_ERR_OCCURED_USER_CONFIRM:
		case IDC_STATIC_NCFILE_LOADING:
		case IDC_CHECK_INVALID_NC_CODE:
		case IDC_CHECK_NC_FILE_TAG:
		case IDC_CHECK_MACHINE_ID:
		case IDC_CHECK_AUTO_SELECT_M28_TYPE:
		case IDC_CHECK_TRANSFORM_COORDINATE:
		case IDC_STATIC_READY_POSITIONS:
		case IDC_CHECK_USE_MULTIPLE_READY_POS:
		case IDC_CHECK_USE_CONFIRMATION_BEFORE_MOVING:
			hbr = (HBRUSH)brhBkgnd_; 
			break;
		}
	}

	return hbr;
}

void CSetupOptionPage2::initControl()
{
	brhBkgnd_.CreateSolidBrush(pa::CLR_SETUP_OPTION);

	fntCheckBox_.CreateFont(
		20, 0, 
		0, 0, FW_BOLD,
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") 
		);

	fntButton_.CreateFont(
		22, 0, 
		0, 0, FW_BOLD,
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial")  
		);

	((CStatic*)GetDlgItem(IDC_STATIC_SELECT_M28_OPERATION))->SetFont(&fntCheckBox_, TRUE);
	chkDemoMode_.SetFont(&fntCheckBox_, TRUE);
	((CStatic*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_WET))->SetFont(&fntCheckBox_, TRUE);
	((CStatic*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_DRY))->SetFont(&fntCheckBox_, TRUE);
	((CStatic*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_Z_WET))->SetFont(&fntCheckBox_, TRUE);

	((CStatic*)GetDlgItem(IDC_STATIC_TOOL_ERROR_MSG))->SetFont(&fntCheckBox_, TRUE);
	((CStatic*)GetDlgItem(IDC_RADIO_TOOL_ERR_OCCURED_STOP))->SetFont(&fntCheckBox_, TRUE);
	((CStatic*)GetDlgItem(IDC_RADIO_TOOL_ERR_RESTART_FROM_TOOL_CHANGE_LINE))->SetFont(&fntCheckBox_, TRUE);
	((CStatic*)GetDlgItem(IDC_RADIO_TOOL_ERR_OCCURED_RESTART_FROM_BEGIN))->SetFont(&fntCheckBox_, TRUE);
	((CStatic*)GetDlgItem(IDC_RADIO_TOOL_ERR_OCCURED_START_NEXT_NC_FILE))->SetFont(&fntCheckBox_, TRUE);
	((CStatic*)GetDlgItem(IDC_RADIO_TOOL_ERR_OCCURED_USER_CONFIRM))->SetFont(&fntCheckBox_, TRUE);

	((CStatic*)GetDlgItem(IDC_STATIC_NCFILE_LOADING))->SetFont(&fntCheckBox_, TRUE);
	((CStatic*)GetDlgItem(IDC_CHECK_INVALID_NC_CODE))->SetFont(&fntCheckBox_, TRUE);
	((CStatic*)GetDlgItem(IDC_CHECK_NC_FILE_TAG))->SetFont(&fntCheckBox_, TRUE);
	((CStatic*)GetDlgItem(IDC_CHECK_MACHINE_ID))->SetFont(&fntCheckBox_, TRUE);
	((CStatic*)GetDlgItem(IDC_CHECK_AUTO_SELECT_M28_TYPE))->SetFont(&fntCheckBox_, TRUE);
	((CStatic*)GetDlgItem(IDC_CHECK_TRANSFORM_COORDINATE))->SetFont(&fntCheckBox_, TRUE);

	((CStatic*)GetDlgItem(IDC_STATIC_READY_POSITIONS))->SetFont(&fntCheckBox_, TRUE);
	((CStatic*)GetDlgItem(IDC_CHECK_USE_MULTIPLE_READY_POS))->SetFont(&fntCheckBox_, TRUE);
	((CStatic*)GetDlgItem(IDC_CHECK_USE_CONFIRMATION_BEFORE_MOVING))->SetFont(&fntCheckBox_, TRUE);
}

void CSetupOptionPage2::initM28Option()
{
	CRect rcM28[3];
	((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_WET))->GetWindowRect(&rcM28[0]);	ScreenToClient(&rcM28[0]);
	((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_DRY))->GetWindowRect(&rcM28[1]);	ScreenToClient(&rcM28[1]);	
	((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_Z_WET))->GetWindowRect(&rcM28[2]);	ScreenToClient(&rcM28[2]);	
	

	int m28_index = 0;
	pa::SModelInfo2::EN_M28_OPTION m28_option =	pa::MODEL_INFO.GetM28Option();
	if (m28_option & pa::SModelInfo2::M28_OPTION_WET) {
		((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_WET))->MoveWindow(&rcM28[m28_index++]);
		((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_WET))->ShowWindow(SW_SHOW);
	}
	else {
		((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_WET))->ShowWindow(SW_HIDE);
	}

	if (m28_option & pa::SModelInfo2::M28_OPTION_DRY) {
		((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_DRY))->MoveWindow(&rcM28[m28_index++]);
		((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_DRY))->ShowWindow(SW_SHOW);
	}
	else {
		((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_DRY))->ShowWindow(SW_HIDE);
	}

	if (m28_option & pa::SModelInfo2::M28_OPTION_Z_WET) {
		((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_Z_WET))->MoveWindow(&rcM28[m28_index++]);
		((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_Z_WET))->ShowWindow(SW_SHOW);
	} else {
		((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_Z_WET))->ShowWindow(SW_HIDE);
	}

}

//////////////////////////////////////////////////////////////////////////

void CSetupOptionPage2::Save(LPCTSTR filename)
{
	CString		strErrMsg;
	CString		strKeyName, strValueName, strTemp;
	CCEIniFile	hIniFile;
	int		nTemp;

	if( !hIniFile.Open( INI_SW_CONFIG_PATH ) ) {
		strErrMsg.Format( _T("ERROR : config file open fail (CSetupOptionDlg::save_sw_config_data()") );
		// return FALSE;
	}

	UpdateData( TRUE );

	strKeyName.Format( _T("SWConfig") );

	// 11. M28 Operation (WET / DRY)
	// 	hIniFile.SetValue( strKeyName, _T("M28_Oprtation"), (int)nSelectOperationM28_ );
	// 	pa::PSWConfig->GetConfigData()->nSelectM28Operation = nSelectOperationM28_;
	// 2023.11.01 
	switch (pa::MODEL_INFO.GetM28Type())
	{
	case pa::SModelInfo2::M28_TYPE_WET: nSelectOperationM28_ = pa::SModelInfo2::M28_TYPE_WET; break; 
	case pa::SModelInfo2::M28_TYPE_DRY: nSelectOperationM28_ = pa::SModelInfo2::M28_TYPE_DRY; break; 	
	case pa::SModelInfo2::M28_TYPE_Z_WET: nSelectOperationM28_ = pa::SModelInfo2::M28_TYPE_Z_WET; break; 
	case pa::SModelInfo2::M28_TYPE_SELECT: nSelectOperationM28_ = nSelectOperationM28_; break; 
	}
	hIniFile.SetValue( strKeyName, _T("M28_Oprtation"), (int)nSelectOperationM28_ );
	pa::PSWConfig->GetConfigData()->nSelectM28Operation = nSelectOperationM28_;

	// 12. Tool Error Occure...
	hIniFile.SetValue( strKeyName, _T("ToolErrorOccure"), (int)nToolErrOccureHandingCode_ );
	pa::PSWConfig->GetConfigData()->nToolErrorOccure_HandlingCode = nToolErrOccureHandingCode_;

	// 13. When NC-File Loading...
	nTemp = chkInvalidNcCode_.GetCheck();
	hIniFile.SetValue( strKeyName, _T("Check_InvalidNcCode"), (int)nTemp );
	pa::PSWConfig->GetConfigData()->bCheckInvalidNcCode = (nTemp == 0) ? FALSE : TRUE;

	nTemp = chkNcFileTag_.GetCheck();
	hIniFile.SetValue( strKeyName, _T("Check_NcFileTag"), (int)nTemp );
	pa::PSWConfig->GetConfigData()->bCheckNcFileTag = (nTemp == 0) ? FALSE : TRUE;

	nTemp = chkMachineID_.GetCheck();
	hIniFile.SetValue( strKeyName, _T("Check_MachineID"), (int)nTemp );
	pa::PSWConfig->GetConfigData()->bCheckMachineID = (nTemp == 0) ? FALSE : TRUE;

	nTemp = chkAutoSelectM28Type_.GetCheck();
	hIniFile.SetValue(strKeyName, _T("AutoSelectM28Type"), (int)nTemp);
	pa::PSWConfig->GetConfigData()->bAutoSelectM28Type = (nTemp == 0) ? FALSE : TRUE;

	nTemp = chkTransformCoord_.GetCheck();
	hIniFile.SetValue( strKeyName, _T("Check_TransformCoord"), (int)nTemp );
	pa::PSWConfig->GetConfigData()->bTransformNcFile = (nTemp == 0) ? FALSE : TRUE;

	nTemp = chkUseMoreReadyPos_.GetCheck();
	hIniFile.SetValue( strKeyName, _T("UseMultipleReadyPos"), (int)nTemp );
	pa::PSWConfig->GetConfigData()->bUseMultipleReadyPos = (nTemp == 0) ? FALSE : TRUE;

	nTemp = chkConfirmBeforeMoving_.GetCheck();
	hIniFile.SetValue( strKeyName, _T("ConfirmBeforeMoving"), (int)nTemp );
	pa::PSWConfig->GetConfigData()->bConfirmBeforeMoving = (nTemp == 0 )? FALSE : TRUE;

	hIniFile.Close();

	//////////////////////////////////////////////////////////////////////////
	// 2017.03.24
	//	M28 Operation을 다운로드 한다 
 	DWORD dwTime = GetTickCount();
 	pa::PPAStatus->SetIpcCommandComplete( FALSE );
 	PPNC_IPC_CLIENT->DownloadOperationM28();
 	Sleep( 500 );
 	while( pa::PPAStatus->GetThreadState()->bIpcCmdComplete_ == FALSE )  
 	{
 		if( GetTickCount() - dwTime > 3000 ) {
 		//	return FALSE;
 		}
 		Sleep( 100 );
 	}
	//////////////////////////////////////////////////////////////////////////
}

void CSetupOptionPage2::Load(LPCTSTR filename)
{
	CString		strErrMsg;
	CString		strKeyName, strValueName, strTemp;
	CCEIniFile	hIniFile;
	int			nTemp;

	if( !hIniFile.Open( INI_SW_CONFIG_PATH ) ) {
		strErrMsg.Format( _T("ERROR : config file open fail (CSetupOptionDlg::load_sw_config_data()") );
		// return FALSE;
	}

	UpdateData( TRUE );

	strKeyName.Format( _T("SWConfig") );

	// 11. M28 Operation (WET / DRY)
	// 	hIniFile.GetValue( strKeyName, _T("M28_Oprtation"), (int*)&nTemp );
	// 	nSelectOperationM28_ = nTemp;
	// 	pa::PSWConfig->GetConfigData()->nSelectM28Operation = nTemp;
	// 2023.11.01 
	hIniFile.GetValue( strKeyName, _T("M28_Oprtation"), (int*)&nTemp );
	switch (pa::MODEL_INFO.GetM28Type())
	{
	case pa::SModelInfo2::M28_TYPE_WET: nSelectOperationM28_ = pa::SModelInfo2::M28_TYPE_WET; break; 
	case pa::SModelInfo2::M28_TYPE_DRY: nSelectOperationM28_ = pa::SModelInfo2::M28_TYPE_DRY; break; 
	case pa::SModelInfo2::M28_TYPE_Z_WET: nSelectOperationM28_ = pa::SModelInfo2::M28_TYPE_Z_WET; break; 
	case pa::SModelInfo2::M28_TYPE_SELECT: nSelectOperationM28_ = nTemp; break; 
	}
	pa::PSWConfig->GetConfigData()->nSelectM28Operation = nSelectOperationM28_;

	// 12. Tool Error Occure...
	hIniFile.GetValue( strKeyName, _T("ToolErrorOccure"), (int*)&nTemp ); 
	nToolErrOccureHandingCode_ = nTemp;
	pa::PSWConfig->GetConfigData()->nToolErrorOccure_HandlingCode = nTemp;

	// 13. When NC-File Loading...
	hIniFile.GetValue( strKeyName, _T("Check_InvalidNcCode"), (int*)&nTemp );
	chkInvalidNcCode_.SetCheck( nTemp );
	pa::PSWConfig->GetConfigData()->bCheckInvalidNcCode = nTemp==0 ? FALSE : TRUE;

	hIniFile.GetValue( strKeyName, _T("Check_NcFileTag"), (int*)&nTemp );
	chkNcFileTag_.SetCheck( nTemp );
	pa::PSWConfig->GetConfigData()->bCheckNcFileTag = nTemp==0 ? FALSE : TRUE;

	hIniFile.GetValue( strKeyName, _T("Check_MachineID"), (int*)&nTemp );
	chkMachineID_.SetCheck( nTemp );
	pa::PSWConfig->GetConfigData()->bCheckMachineID = nTemp==0 ? FALSE : TRUE;

	hIniFile.GetValue(strKeyName, _T("AutoSelectM28Type"), (int*)&nTemp);
	chkAutoSelectM28Type_.SetCheck(nTemp);
	pa::PSWConfig->GetConfigData()->bAutoSelectM28Type = nTemp==0 ? FALSE : TRUE;

	hIniFile.GetValue( strKeyName, _T("Check_TransformCoord"), (int*)&nTemp );
	chkTransformCoord_.SetCheck( nTemp );
	pa::PSWConfig->GetConfigData()->bTransformNcFile = nTemp==0 ? FALSE : TRUE;

	hIniFile.GetValue( strKeyName, _T("UseMultipleReadyPos"), (int*)&nTemp );
	chkUseMoreReadyPos_.SetCheck( nTemp );
	pa::PSWConfig->GetConfigData()->bUseMultipleReadyPos = nTemp==0 ? FALSE : TRUE;

	hIniFile.GetValue( strKeyName, _T("ConfirmBeforeMoving"), (int*)&nTemp );
	chkConfirmBeforeMoving_.SetCheck( nTemp );
	pa::PSWConfig->GetConfigData()->bConfirmBeforeMoving = nTemp==0 ? FALSE : TRUE;

	//
	hIniFile.Close();

	updateState();
}

void CSetupOptionPage2::OnBnClickedCheckDemoMode()
{
	BOOL b = (BOOL)( chkDemoMode_.GetCheck() == 0 ? FALSE : TRUE ); 

	pa::PPAStatus->GetThreadState()->bIsDemoMode_ = b;
}
