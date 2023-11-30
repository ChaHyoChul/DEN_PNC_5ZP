// SetupOptionDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "SetupOptionDlg.h"
#include "MsgDlgThread.h"
#include "NumericInputDlg.h"

// CSetupOptionDlg 대화 상자입니다.

IMPLEMENT_DYNCREATE(CSetupOptionDlg, CDialogListPage)

CSetupOptionDlg::CSetupOptionDlg(CWnd* pParent /*=NULL*/)
	: CDialogListPage(CSetupOptionDlg::IDD, pParent)
	, nSelectOperationM28_(0)
	, nToolErrOccureHandingCode_(0)
{
	bEnableDownloadButton_ = FALSE;
	pResourcePath_ = RESOURCE_2_PATH;
}

CSetupOptionDlg::~CSetupOptionDlg()
{
}

void CSetupOptionDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogListPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CHECK_USING_BLOCK_AUTOLOADER, chkUsingBlockAutoLoader_);
	DDX_Control(pDX, IDC_CHECK_USING_DETECT_BLOCK_SENSOR, chkUsingDetectBlockSensor_);
	DDX_Control(pDX, IDC_CHECK_USING_AIR_PRESSURE_LIMIT, chkUsingAirPressureLimit_);
	DDX_Control(pDX, IDC_BUTTON_BLOCK_GRIP_INTERVAL, btnBlockGripInterval_);
	DDX_Control(pDX, IDC_BUTTON_AIR_PRESSURE_INTERVAL, btnAirPressureInterval_);
	DDX_Control(pDX, IDC_CHECK_DEMO_MODE, chkDemoMode_);
	DDX_Control(pDX, IDC_CHECK_USING_OP_PANEL, chkUsingOpPanel_);
	DDX_Radio(pDX, IDC_RADIO_SELECT_OPER_M28_WET, nSelectOperationM28_);
	DDX_Radio(pDX, IDC_RADIO_TOOL_ERR_OCCURED_STOP, nToolErrOccureHandingCode_);
	DDX_Control(pDX, IDC_CHECK_USING_FLOW_SENSOR, chkUsingFlowSensor_);
	DDX_Control(pDX, IDC_BUTTON_FLOW_SENSOR_TIMEOUT, btnFlowSensorTimeout_);
	DDX_Control(pDX, IDC_CHECK_INVALID_NC_CODE, chkInvalidNcCode_);
	DDX_Control(pDX, IDC_CHECK_NC_FILE_TAG, chkNcFileTag_);
	DDX_Control(pDX, IDC_CHECK_TRANSFORM_COORDINATE, chkTransformCoord_);
	DDX_Control(pDX, IDC_CHECK_USING_SPINDLE_AIR_PURGE, chkUsingSpindleAirPurge_);
	DDX_Control(pDX, IDC_CHECK_USING_LOGGING, chkUsingLogging_);
	DDX_Control(pDX, IDC_BUTTON_PURGE_AIR_HOLD_TIME, btnPurgeAirHoldTime_);
	DDX_Control(pDX, IDC_CHECK_USING_AUTOLOADER_SENSOR, chkUsingAutoloaderSensor_);
	DDX_Control(pDX, IDC_CHECK_USING_AIR_BLOW, chkUsingAutoloaderAirBlow_);
	DDX_Control(pDX, IDC_BUTTON_FLOW_SENSOR_START_TIMEOUT, btnFlowSensorStartTimeout_);
	DDX_Control(pDX, IDC_CHECK_USE_MULTIPLE_READY_POS, chkUseMoreReadyPos_);
	DDX_Control(pDX, IDC_CHECK_USE_CONFIRMATION_BEFORE_MOVING, chkConfirmBeforeMoving_);
	DDX_Control(pDX, IDC_CHECK_MACHINE_ID, chkMachineID_);
}

void CSetupOptionDlg::StartPageWork()
{
	bEnableDownloadButton_ = FALSE;

	//////////////////////////////////////////////////////////////////////////
	//
	upload_to_pc();
	//////////////////////////////////////////////////////////////////////////

	updateState();

	SetTimer( 1, 200, NULL );
}

void CSetupOptionDlg::StopPageWork()
{
	KillTimer( 1 );
}

void CSetupOptionDlg::UpdatePage()
{

}

void CSetupOptionDlg::updateState()
{
	CString strTemp;

	chkUsingBlockAutoLoader_.SetCheck( pa::PAutoLoader->IsUsingAutoLoader() );

	chkUsingAutoloaderSensor_.SetCheck(pa::PSWConfig->GetConfigData()->bUsingAutoloaderSensor);
	chkUsingAutoloaderAirBlow_.SetCheck(pa::PSWConfig->GetConfigData()->bUsingAutoloaderAirBlow);

	chkUsingOpPanel_.SetCheck( pa::PSWConfig->GetConfigData()->bUsingOpPanel );

	chkUsingDetectBlockSensor_.SetCheck( pa::PSWConfig->GetConfigData()->bUsingDetectBlock );

	chkUsingAirPressureLimit_.SetCheck( pa::PSWConfig->GetConfigData()->bUsingAirLimitSensor );

	chkDemoMode_.SetCheck( pa::PPAStatus->GetThreadState()->bIsDemoMode_ );

	strTemp.Format( _T("%d"), pa::PSWConfig->GetConfigData()->nDelayGripBlock );
	btnBlockGripInterval_.SetWindowText( strTemp );

	strTemp.Format( _T("%d"), pa::PSWConfig->GetConfigData()->nAirLimitInterval );
	btnAirPressureInterval_.SetWindowText( strTemp );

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

	chkUsingFlowSensor_.SetCheck( pa::PSWConfig->GetConfigData()->bUsingFlowSensor );

	strTemp.Format( _T("%d"), pa::PSWConfig->GetConfigData()->nFlowSensorTimeout );
	btnFlowSensorTimeout_.SetWindowText( strTemp );
	strTemp.Format(_T("%d"), pa::PSWConfig->GetConfigData()->nFlowSensorStartTimeout);
	btnFlowSensorStartTimeout_.SetWindowText(strTemp);

	chkInvalidNcCode_.SetCheck( pa::PSWConfig->GetConfigData()->bCheckInvalidNcCode );
	chkNcFileTag_.SetCheck( pa::PSWConfig->GetConfigData()->bCheckNcFileTag );
	chkMachineID_.SetCheck( pa::PSWConfig->GetConfigData()->bCheckMachineID );	
	chkTransformCoord_.SetCheck( pa::PSWConfig->GetConfigData()->bTransformNcFile );

	chkUseMoreReadyPos_.SetCheck( pa::PSWConfig->GetConfigData()->bUseMultipleReadyPos );	
	chkConfirmBeforeMoving_.SetCheck( pa::PSWConfig->GetConfigData()->bConfirmBeforeMoving );	

	chkUsingSpindleAirPurge_.SetCheck( pa::PSWConfig->GetConfigData()->bUsingSpindleAirPurge );
	strTemp.Format(_T("%d"), pa::PSWConfig->GetConfigData()->nPurgeAirHoldTime);
	btnPurgeAirHoldTime_.SetWindowText(strTemp);

	chkUsingLogging_.SetCheck(
		pa::PSWConfig->GetConfigData()->nEnableOperationLog &&
		pa::PSWConfig->GetConfigData()->nEnableIpcCommLog &&
		pa::PSWConfig->GetConfigData()->nEnableThreadModeLog &&
		pa::PSWConfig->GetConfigData()->nEnableOpPenalLog &&
		pa::PSWConfig->GetConfigData()->nEnableExtLog &&
		pa::PSWConfig->GetConfigData()->nEnableErrLog );

	UpdateData( FALSE );
}

//////////////////////////////////////////////////////////////////////////

BEGIN_MESSAGE_MAP(CSetupOptionDlg, CDialogListPage)
	ON_WM_DESTROY()
	ON_WM_CTLCOLOR()
	ON_WM_TIMER()
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_CHECK_DEMO_MODE, &CSetupOptionDlg::OnBnClickedCheckDemoMode)
	ON_BN_CLICKED(IDC_RADIO_SELECT_OPER_M28_WET, &CSetupOptionDlg::OnBnClickedRadioSelectOperM28_WET)
	ON_BN_CLICKED(IDC_RADIO_SELECT_OPER_M28_DRY, &CSetupOptionDlg::OnBnClickedRadioSelectOperM28_DRY)
	ON_BN_CLICKED(IDC_RADIO_SELECT_OPER_M28_Z_WET, &CSetupOptionDlg::OnBnClickedRadioSelectOperM28_ZWET)
	ON_BN_CLICKED(IDC_CHECK_USING_BLOCK_AUTOLOADER, &CSetupOptionDlg::OnBnClickedCheckUsingBlockAutoloader)
	ON_BN_CLICKED(IDC_CHECK_USING_DETECT_BLOCK_SENSOR, &CSetupOptionDlg::OnBnClickedCheckUsingDetectBlockSensor)
	ON_BN_CLICKED(IDC_CHECK_USING_FLOW_SENSOR, &CSetupOptionDlg::OnBnClickedCheckUsingFlowSensor)
	ON_BN_CLICKED(IDC_CHECK_INVALID_NC_CODE, &CSetupOptionDlg::OnBnClickedCheckInvalidNcCode)
	ON_BN_CLICKED(IDC_CHECK_NC_FILE_TAG, &CSetupOptionDlg::OnBnClickedCheckNcFileTag)
	ON_BN_CLICKED(IDC_CHECK_TRANSFORM_COORDINATE, &CSetupOptionDlg::OnBnClickedCheckTransformCoordinate)
	ON_BN_CLICKED(IDC_CHECK_USING_SPINDLE_AIR_PURGE, &CSetupOptionDlg::OnBnClickedCheckUsingSpindleAirPurge)
	ON_BN_CLICKED(IDC_CHECK_USING_OP_PANEL, &CSetupOptionDlg::OnBnClickedCheckUsingOpPanel)
	ON_BN_CLICKED(IDC_CHECK_USING_AIR_PRESSURE_LIMIT, &CSetupOptionDlg::OnBnClickedCheckUsingAirPressureLimit)
	ON_BN_CLICKED(IDC_CHECK_USING_LOGGING, &CSetupOptionDlg::OnBnClickedCheckUsingLogging)
	ON_BN_CLICKED(IDC_RADIO_TOOL_ERR_OCCURED_STOP, &CSetupOptionDlg::OnBnClickedRadioToolErrOccuredStop)
	ON_BN_CLICKED(IDC_RADIO_TOOL_ERR_RESTART_FROM_TOOL_CHANGE_LINE, &CSetupOptionDlg::OnBnClickedRadioToolErrRestartFromToolChangeLine)
	ON_BN_CLICKED(IDC_RADIO_TOOL_ERR_OCCURED_RESTART_FROM_BEGIN, &CSetupOptionDlg::OnBnClickedRadioToolErrOccuredRestartFromBegin)
	ON_BN_CLICKED(IDC_RADIO_TOOL_ERR_OCCURED_START_NEXT_NC_FILE, &CSetupOptionDlg::OnBnClickedRadioToolErrOccuredStartNextNcFile)
	ON_BN_CLICKED(IDC_RADIO_TOOL_ERR_OCCURED_USER_CONFIRM, &CSetupOptionDlg::OnBnClickedRadioToolErrOccuredUserConfirm)
	ON_BN_CLICKED(IDC_BUTTON_PURGE_AIR_HOLD_TIME, &CSetupOptionDlg::OnBnClickedButtonPurgeAirHoldTime)
	ON_BN_CLICKED(IDC_BUTTON_CLOSE, &CSetupOptionDlg::OnBnClickedButtonClose)
	ON_BN_CLICKED(IDC_BUTTON_SAVE, &CSetupOptionDlg::OnBnClickedButtonSave)
	ON_BN_CLICKED(IDC_BUTTON_BLOCK_GRIP_INTERVAL, &CSetupOptionDlg::OnBnClickedButtonBlockGripInterval)
	ON_BN_CLICKED(IDC_BUTTON_AIR_PRESSURE_INTERVAL, &CSetupOptionDlg::OnBnClickedButtonAirPressureInterval)
	ON_BN_CLICKED(IDC_BUTTON_FLOW_SENSOR_TIMEOUT, &CSetupOptionDlg::OnBnClickedButtonFlowSensorTimeout)
	ON_BN_CLICKED(IDC_BUTTON_DOWNLOAD_TO_COLTROLLOR, &CSetupOptionDlg::OnBnClickedButtonDownloadToColtrollor)
	ON_BN_CLICKED(IDC_BUTTON_LOAD_FROM_FILE, &CSetupOptionDlg::OnBnClickedButtonLoadFromFile)
	ON_BN_CLICKED(IDC_BUTTON_FLOW_SENSOR_START_TIMEOUT, &CSetupOptionDlg::OnBnClickedButtonFlowSensorStartTimeout)
	ON_BN_CLICKED(IDC_CHECK_USE_MULTIPLE_READY_POS, &CSetupOptionDlg::OnBnClickedCheckUseMultipleReadyPos)
	ON_BN_CLICKED(IDC_CHECK_USE_CONFIRMATION_BEFORE_MOVING, &CSetupOptionDlg::OnBnClickedCheckUseConfirmationBeforeMoving)
	ON_BN_CLICKED(IDC_CHECK_MACHINE_ID, &CSetupOptionDlg::OnBnClickedCheckMachineId)
END_MESSAGE_MAP()

//////////////////////////////////////////////////////////////////////////
// CSetupOptionDlg 메시지 처리기입니다.
//////////////////////////////////////////////////////////////////////////

BOOL CSetupOptionDlg::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE))
		return TRUE;

	return CDialogListPage::PreTranslateMessage(pMsg);
}

BOOL CSetupOptionDlg::OnInitDialog()
{
	CDialogListPage::OnInitDialog();

	brhBkgnd_.CreateSolidBrush( pa::CLR_SETUP_OPTION );
	brhBackButton_.CreateSolidBrush( pa::CLR_BUTTON_BACK );

	//////////////////////////////////////////////////////////////////////////
	//
	fntMenuButton_.CreateFont(
		22, 0, 
		0, 0, FW_BOLD,
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") ); //_T("Courier New") ); //_T("MS Sans Serif") );
	
	((CButton*)GetDlgItem(IDC_BUTTON_DOWNLOAD_TO_COLTROLLOR))->SetFont( &fntMenuButton_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_SAVE))->SetFont( &fntMenuButton_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_LOAD_FROM_FILE))->SetFont( &fntMenuButton_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_CLOSE))->SetFont( &fntMenuButton_, TRUE );

	CRect recbutton;

	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_DOWNLOAD_TO_COLTROLLOR), this, &recbutton, &CUIrectSO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_SAVE), this, &recbutton, &CUIrectSO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_LOAD_FROM_FILE), this, &recbutton, &CUIrectSO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_CLOSE), this, &recbutton, &CUIrectSO);

	fntCheckBox_.CreateFont(
		20, 0, 
		0, 0, FW_BOLD,
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") ); //_T("Courier New") ); //_T("MS Sans Serif") );

	chkUsingBlockAutoLoader_.SetFont( &fntCheckBox_, TRUE );
	chkUsingOpPanel_.SetFont( &fntCheckBox_, TRUE );
	chkUsingDetectBlockSensor_.SetFont( &fntCheckBox_, TRUE );
	chkUsingAirPressureLimit_.SetFont( &fntCheckBox_, TRUE );
	chkDemoMode_.SetFont( &fntCheckBox_, TRUE );
	chkUsingFlowSensor_.SetFont( &fntCheckBox_, TRUE );
	btnFlowSensorTimeout_.SetFont( &fntCheckBox_, TRUE );
	btnFlowSensorStartTimeout_.SetFont( &fntCheckBox_, TRUE );
	btnPurgeAirHoldTime_.SetFont( &fntCheckBox_, TRUE );
	chkUsingSpindleAirPurge_.SetFont( &fntCheckBox_, TRUE );
	chkUsingLogging_.SetFont( &fntCheckBox_, TRUE );
	((CStatic*)GetDlgItem(IDC_STATIC_BLOCK_GRIP_INTERVAL))->SetFont( &fntCheckBox_, TRUE );
	((CStatic*)GetDlgItem(IDC_STATIC_AIR_PRESSURE_INTERVAL))->SetFont( &fntCheckBox_, TRUE );
	((CStatic*)GetDlgItem(IDC_STATIC_PURGE_AIR_HOLD_TIME))->SetFont( &fntCheckBox_, TRUE );
	
	((CStatic*)GetDlgItem(IDC_STATIC_BLOCK_GRIP_INTERVAL2))->SetFont( &fntCheckBox_, TRUE );
	((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_WET))->SetFont( &fntCheckBox_, TRUE );
	((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_DRY))->SetFont( &fntCheckBox_, TRUE );
	((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_Z_WET))->SetFont( &fntCheckBox_, TRUE );
	((CButton*)GetDlgItem(IDC_STATIC_FLOW_SENSOR_TIMEOUT))->SetFont( &fntCheckBox_, TRUE );

	hcutil::reposstatic((CStatic*)GetDlgItem(IDC_STATIC_PURGE_AIR_HOLD_TIME), this, &recbutton, &CUIrectSO);
	hcutil::reposbutton((CButton*)GetDlgItem(IDC_BUTTON_PURGE_AIR_HOLD_TIME), this, &recbutton, &CUIrectSO);

	hcutil::reposstatic( (CStatic*)GetDlgItem(IDC_STATIC_BLOCK_GRIP_INTERVAL), this, &recbutton, &CUIrectSO);
	hcutil::reposstatic( (CStatic*)GetDlgItem(IDC_STATIC_AIR_PRESSURE_INTERVAL), this, &recbutton, &CUIrectSO);
	hcutil::reposstatic( (CStatic*)GetDlgItem(IDC_STATIC_BLOCK_GRIP_INTERVAL2), this, &recbutton, &CUIrectSO);

	CRect rcM28[3];
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_WET), this, &recbutton, &CUIrectSO);	rcM28[0] = recbutton; 
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_DRY), this, &recbutton, &CUIrectSO);	rcM28[1] = recbutton; 
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_Z_WET), this, &recbutton, &CUIrectSO);	rcM28[2] = recbutton; 
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_STATIC_FLOW_SENSOR_TIMEOUT), this, &recbutton, &CUIrectSO);

	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_CHECK_USING_LOGGING), this, &recbutton, &CUIrectSO);

	//////////////////////////////////////////////////////////////////////////
	// 2023/11/29 
	// M28 Option을 적용 한다  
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
	//////////////////////////////////////////////////////////////////////////

	fntEditBox_.CreateFont(
		20, 0, 
		0, 0, FW_BOLD,
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") ); //_T("Courier New") ); //_T("MS Sans Serif") );

	btnBlockGripInterval_.SetFont( &fntEditBox_, TRUE );
	btnAirPressureInterval_.SetFont( &fntEditBox_, TRUE );

	// 
	((CStatic*)GetDlgItem(IDC_STATIC_TOOL_ERROR_MSG))->SetFont( &fntCheckBox_, TRUE );
	((CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_OCCURED_STOP))->SetFont( &fntCheckBox_, TRUE );
	((CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_RESTART_FROM_TOOL_CHANGE_LINE))->SetFont( &fntCheckBox_, TRUE );
	((CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_OCCURED_RESTART_FROM_BEGIN))->SetFont( &fntCheckBox_, TRUE );
	((CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_OCCURED_START_NEXT_NC_FILE))->SetFont( &fntCheckBox_, TRUE );
	((CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_OCCURED_USER_CONFIRM))->SetFont( &fntCheckBox_, TRUE );

	//  
	((CButton*)GetDlgItem(IDC_STATIC_NCFILE_LOADING))->SetFont( &fntCheckBox_, TRUE );
	((CButton*)GetDlgItem(IDC_CHECK_INVALID_NC_CODE))->SetFont( &fntCheckBox_, TRUE );
	((CButton*)GetDlgItem(IDC_CHECK_NC_FILE_TAG))->SetFont( &fntCheckBox_, TRUE );
	((CButton*)GetDlgItem(IDC_CHECK_TRANSFORM_COORDINATE))->SetFont( &fntCheckBox_, TRUE );

	// 
	((CButton*)GetDlgItem(IDC_CHECK_USING_AUTOLOADER_SENSOR))->SetFont( &fntCheckBox_, TRUE );
	((CButton*)GetDlgItem(IDC_CHECK_USING_AIR_BLOW))->SetFont( &fntCheckBox_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_FLOW_SENSOR_START_TIMEOUT))->SetFont( &fntCheckBox_, TRUE );

	//////////////////////////////////////////////////////////////////////////

	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_STATIC_TOOL_ERROR_MSG), this, &recbutton, &CUIrectSO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_OCCURED_STOP), this, &recbutton, &CUIrectSO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_RESTART_FROM_TOOL_CHANGE_LINE), this, &recbutton, &CUIrectSO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_OCCURED_RESTART_FROM_BEGIN), this, &recbutton, &CUIrectSO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_OCCURED_START_NEXT_NC_FILE), this, &recbutton, &CUIrectSO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_OCCURED_USER_CONFIRM), this, &recbutton, &CUIrectSO);

	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_STATIC_NCFILE_LOADING), this, &recbutton, &CUIrectSO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_CHECK_INVALID_NC_CODE), this, &recbutton, &CUIrectSO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_CHECK_NC_FILE_TAG), this, &recbutton, &CUIrectSO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_CHECK_TRANSFORM_COORDINATE), this, &recbutton, &CUIrectSO);

	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON4), this, &recbutton, &CUIrectSO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON6), this, &recbutton, &CUIrectSO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON8), this, &recbutton, &CUIrectSO);

	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_CHECK_USING_FLOW_SENSOR), this, &recbutton, &CUIrectSO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_CHECK_USING_DETECT_BLOCK_SENSOR), this, &recbutton, &CUIrectSO);
	
	
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_AIR_PRESSURE_INTERVAL), this, &recbutton, &CUIrectSO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_BLOCK_GRIP_INTERVAL), this, &recbutton, &CUIrectSO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_FLOW_SENSOR_TIMEOUT), this, &recbutton, &CUIrectSO);

	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_CHECK_USING_SPINDLE_AIR_PURGE), this, &recbutton, &CUIrectSO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_CHECK_USING_AIR_PRESSURE_LIMIT), this, &recbutton, &CUIrectSO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_CHECK_USING_OP_PANEL), this, &recbutton, &CUIrectSO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_CHECK_USING_BLOCK_AUTOLOADER), this, &recbutton, &CUIrectSO);

	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_CHECK_DEMO_MODE), this, &recbutton, &CUIrectSO);

	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_CHECK_USING_AUTOLOADER_SENSOR), this, &recbutton, &CUIrectSO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_CHECK_USING_AIR_BLOW), this, &recbutton, &CUIrectSO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_FLOW_SENSOR_START_TIMEOUT), this, &recbutton, &CUIrectSO);

	((CButton*)GetDlgItem(IDC_CHECK_TRANSFORM_COORDINATE))->ShowWindow(SW_HIDE);

	((CButton*)GetDlgItem(IDC_STATIC_READY_POSITIONS))->SetFont( &fntCheckBox_, TRUE );
	((CButton*)GetDlgItem(IDC_CHECK_USE_MULTIPLE_READY_POS))->SetFont( &fntCheckBox_, TRUE );
	((CButton*)GetDlgItem(IDC_CHECK_USE_CONFIRMATION_BEFORE_MOVING))->SetFont( &fntCheckBox_, TRUE );
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_STATIC_READY_POSITIONS), this, &recbutton, &CUIrectSO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_CHECK_USE_MULTIPLE_READY_POS), this, &recbutton, &CUIrectSO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_CHECK_USE_CONFIRMATION_BEFORE_MOVING), this, &recbutton, &CUIrectSO);

	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_CHECK_MACHINE_ID), this, &recbutton, &CUIrectSO);
	chkMachineID_.SetFont(&fntCheckBox_, TRUE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CSetupOptionDlg::OnDestroy()
{
	brhBkgnd_.DeleteObject();
	brhBackButton_.DeleteObject();

	fntMenuButton_.DeleteObject();
	fntCheckBox_.DeleteObject();
	fntEditBox_.DeleteObject();

	if( pCanvasCE_ ) {
		delete pCanvasCE_;
		pCanvasCE_ = NULL;
	}

	CDialogListPage::OnDestroy();
}

HBRUSH CSetupOptionDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogListPage::OnCtlColor(pDC, pWnd, nCtlColor);

	pDC->SetBkMode( TRANSPARENT );

	if( nCtlColor == 4 ) {
		hbr = (HBRUSH)brhBkgnd_;
	}
	else {
		int nID = pWnd->GetDlgCtrlID();
		switch( nID )
		{
		case IDC_CHECK_USING_BLOCK_AUTOLOADER:
		case IDC_CHECK_USING_OP_PANEL:
		case IDC_CHECK_USING_COMPLETE_MELODY:
		case IDC_CHECK_USING_ERROR_MELODY:
		case IDC_CHECK_USING_DETECT_BLOCK_SENSOR:
		case IDC_CHECK_USING_AIR_PRESSURE_LIMIT:
		case IDC_CHECK_DEMO_MODE:
		case IDC_STATIC_BLOCK_GRIP_INTERVAL:
		case IDC_STATIC_AIR_PRESSURE_INTERVAL:
		case IDC_BUTTON_BLOCK_GRIP_INTERVAL:
		case IDC_BUTTON_AIR_PRESSURE_INTERVAL:
		case IDC_BUTTON_PURGE_AIR_HOLD_TIME:
		case IDC_STATIC_PURGE_AIR_HOLD_TIME:
		case IDC_STATIC_BLOCK_GRIP_INTERVAL2:
		case IDC_RADIO_SELECT_OPER_M28_WET:
		case IDC_RADIO_SELECT_OPER_M28_DRY:
		case IDC_RADIO_SELECT_OPER_M28_Z_WET:
		case IDC_STATIC_TOOL_ERROR_MSG:
		case IDC_RADIO_TOOL_ERR_OCCURED_STOP:
		case IDC_RADIO_TOOL_ERR_RESTART_FROM_TOOL_CHANGE_LINE:
		case IDC_RADIO_TOOL_ERR_OCCURED_RESTART_FROM_BEGIN:
		case IDC_RADIO_TOOL_ERR_OCCURED_START_NEXT_NC_FILE:
		case IDC_RADIO_TOOL_ERR_OCCURED_USER_CONFIRM:
		case IDC_CHECK_USING_FLOW_SENSOR:
		case IDC_STATIC_FLOW_SENSOR_TIMEOUT:
		case IDC_BUTTON_FLOW_SENSOR_TIMEOUT:
		case IDC_STATIC_NCFILE_LOADING:
		case IDC_CHECK_INVALID_NC_CODE:
		case IDC_CHECK_NC_FILE_TAG:
		case IDC_CHECK_TRANSFORM_COORDINATE:
		case IDC_CHECK_USING_SPINDLE_AIR_PURGE:
		case IDC_CHECK_USING_LOGGING:
		case IDC_STATIC_READY_POSITIONS:
		case IDC_CHECK_USE_MULTIPLE_READY_POS:
		case IDC_CHECK_USE_CONFIRMATION_BEFORE_MOVING:
		case IDC_CHECK_MACHINE_ID:
			hbr = (HBRUSH)brhBkgnd_;
			break;
		case IDC_BUTTON_CLOSE:
			hbr = (HBRUSH)brhBackButton_;
			break;
		}
	}

	return hbr;
}

void CSetupOptionDlg::OnBnClickedButtonClose()
{
	//////////////////////////////////////////////////////////////////////////
	// log
	writeLog( _T("back button click") );
	//////////////////////////////////////////////////////////////////////////
	ASSERT( pParentWnd_ );
	pParentWnd_->PostMessage( WM_SETUP, (WPARAM)SETUP_BACK, (LPARAM)0 );
}

//////////////////////////////////////////////////////////////////////////

void CSetupOptionDlg::OnBnClickedButtonSave()
{
	CString strMsg, strErrMsg;

	strMsg.Format( _T("do you want to save sw-config data in \"swconfig.ini\" file ?") );

	CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_OKCANCEL, CMsgDlg::ICON_QUEST, strMsg );
	CMsgDlg::EN_RET ret = CMsgDlgThread::GetInstance()->Wait();
	if( ret == CMsgDlg::RET_CANCEL ) {
		return ;
	}

	//////////////////////////////////////////////////////////////////////////
	// log
	writeLog( _T("save sw config data to file button click") );
	//////////////////////////////////////////////////////////////////////////

	strMsg.Format( _T("wait for save sw config data") );
	CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_WAIT, CMsgDlg::ICON_INFO, strMsg );

	// Coordinate Offset 
	if( save_sw_config_data( strErrMsg ) ) {
		updateState();	// 데이터 -> 컨트롤
	}
	else {
		// ERROR
		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strErrMsg );
		CMsgDlgThread::GetInstance()->Wait();
		return ;
	}

	//////////////////////////////////////////////////////////////////////////
	// 2020.03.24. 
	pa::PPAStatus->SetIpcCommandComplete( FALSE );
	PPNC_IPC_CLIENT->SendWPAR();
	Sleep( 100 );
	DWORD dwTime = GetTickCount();
	while( pa::PPAStatus->GetThreadState()->bIpcCmdComplete_ == FALSE ) {
		if( ( GetTickCount() - dwTime ) > 5*1000 ) {
			// 에러 
			strMsg.Format( _T("Timeout error: send purge air hold time data") );
			CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
			CMsgDlgThread::GetInstance()->Wait();
			return ;
		}
		Sleep( 100 );
	}

	//////////////////////////////////////////////////////////////////////////
	// 2023.02.02 
	// Air Limit Data 를 제어기에 저장 
	pa::PPAStatus->SetIpcCommandComplete( FALSE );
	PPNC_IPC_CLIENT->SendSALF();
	Sleep( 100 );
	dwTime = GetTickCount();
	while( pa::PPAStatus->GetThreadState()->bIpcCmdComplete_ == FALSE ) {
		if( ( GetTickCount() - dwTime ) > 5*1000 ) {
			// 에러 
			strMsg.Format( _T("Timeout error: send air limit parameter data") );
			CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
			CMsgDlgThread::GetInstance()->Wait();
			return ;
		}
		Sleep( 100 );
	}
	// Water 센서 데이터를 제어기에 저장 
	pa::PPAStatus->SetIpcCommandComplete( FALSE );
	PPNC_IPC_CLIENT->SendSFSF();
	Sleep( 100 );
	dwTime = GetTickCount();
	//	while( pa::PPAStatus->GetThreadState()->bIsClientConnected_ == FALSE ) {
	while( pa::PPAStatus->GetThreadState()->bIpcCmdComplete_ == FALSE ) {
		if( ( GetTickCount() - dwTime ) > 5*1000 ) {
			// 에러 
			strMsg.Format( _T("Timeout error: send flow sensor parameter data") );
			CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
			CMsgDlgThread::GetInstance()->Wait();
			return ;
		}
		Sleep( 100 );
	}

	// 2023.10.31 
    pa::PPAStatus->SetIpcCommandComplete(FALSE);
	PPNC_IPC_CLIENT->SendSaveFlash();
	Sleep(100);
	dwTime = GetTickCount();
	while (pa::PPAStatus->GetThreadState()->bIpcCmdComplete_ == FALSE)
	{
		if ((GetTickCount() - dwTime) > 10000)
		{
			strMsg.Format( _T("Timeout error: send save flash data") );
			CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
			CMsgDlgThread::GetInstance()->Wait();
			return ;
		}
		Sleep(500);
	}

	CMsgDlgThread::GetInstance()->Hide();
}

BOOL CSetupOptionDlg::save_sw_config_data( CString& strErrMsg )
{
	CString		strKeyName, strValueName, strTemp;
	CCEIniFile	hIniFile;
	int		nTemp;

	if( !hIniFile.Open( INI_SW_CONFIG_PATH ) ) {
		strErrMsg.Format( _T("ERROR : config file open fail (CSetupOptionDlg::save_sw_config_data()") );
		return FALSE;
	}

	UpdateData( TRUE );

	strKeyName.Format( _T("SWConfig") );

	// 1. Using. AutoLoader 
//	nTemp = chkUsingBlockAutoLoader_.GetCheck();

	// 1. Using. External OpPanel 
	nTemp = chkUsingOpPanel_.GetCheck();
	hIniFile.SetValue( strKeyName, _T("Using_OpPanel"), (int)nTemp );
	pa::PSWConfig->GetConfigData()->bUsingOpPanel = nTemp == 0 ? FALSE : TRUE;

	// 2. Using. Air Pressure Limit 
	nTemp = chkUsingAirPressureLimit_.GetCheck();
	hIniFile.SetValue( strKeyName, _T("Using_AirPressureLimit"), (int)nTemp );
	pa::PSWConfig->GetConfigData()->bUsingAirLimitSensor = nTemp == 0 ? FALSE : TRUE;

	// 5. Using. Auto Adjust Spindle Air Blow 
	nTemp = chkUsingSpindleAirPurge_.GetCheck();
	hIniFile.SetValue( strKeyName, _T("Using_SpindleAirPurge"), (int)nTemp );
	pa::PSWConfig->GetConfigData()->bUsingSpindleAirPurge = nTemp == 0 ? FALSE : TRUE;

	// 6. Low Air Pressure Interval 
	btnAirPressureInterval_.GetWindowText( strTemp );
	nTemp = _ttoi( strTemp );
	hIniFile.SetValue( strKeyName, _T("AirPressureInterval"), (int)nTemp );
	pa::PSWConfig->GetConfigData()->nAirLimitInterval = nTemp;

	// 7. Using. Detect Block Sensor 
	nTemp = chkUsingDetectBlockSensor_.GetCheck();
	hIniFile.SetValue( strKeyName, _T("Using_DetectBlockSensor"), (int)nTemp );
	pa::PSWConfig->GetConfigData()->bUsingDetectBlock = nTemp == 0 ? FALSE : TRUE;

	// 8. Block Grip Interval 
	btnBlockGripInterval_.GetWindowText( strTemp );
	nTemp = _ttoi( strTemp );
	hIniFile.SetValue( strKeyName, _T("BlockGripInterval"), (int)nTemp );
	pa::PSWConfig->GetConfigData()->nDelayGripBlock = nTemp;

	// 9. Using. Flow Sensor 
	nTemp = chkUsingFlowSensor_.GetCheck();
	hIniFile.SetValue( strKeyName, _T("Using_FlwoSensor"), (int)nTemp );
	pa::PSWConfig->GetConfigData()->bUsingFlowSensor = nTemp == 0 ? FALSE : TRUE;

	// 10. Flow Sensor Timeout 
	btnFlowSensorTimeout_.GetWindowText( strTemp );
	nTemp = _ttoi( strTemp );
	hIniFile.SetValue( strKeyName, _T("FlowSensorTimeout"), (int)nTemp );
	pa::PSWConfig->GetConfigData()->nFlowSensorTimeout = nTemp;

	btnFlowSensorStartTimeout_.GetWindowText( strTemp );
	nTemp = _ttoi( strTemp );
	hIniFile.SetValue( strKeyName, _T("FlowSensorStartTimeout"), (int)nTemp );
	pa::PSWConfig->GetConfigData()->nFlowSensorStartTimeout = nTemp;

	btnPurgeAirHoldTime_.GetWindowText(strTemp);
	nTemp = _ttoi(strTemp);
	hIniFile.SetValue(strKeyName, _T("PurgeAirHoldTime"), (int)nTemp);
	pa::PSWConfig->GetConfigData()->nPurgeAirHoldTime = nTemp;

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

	nTemp = chkTransformCoord_.GetCheck();
	hIniFile.SetValue( strKeyName, _T("Check_TransformCoord"), (int)nTemp );
	pa::PSWConfig->GetConfigData()->bTransformNcFile = (nTemp == 0) ? FALSE : TRUE;

	nTemp = chkUseMoreReadyPos_.GetCheck();
	hIniFile.SetValue( strKeyName, _T("UseMultipleReadyPos"), (int)nTemp );
	pa::PSWConfig->GetConfigData()->bUseMultipleReadyPos = (nTemp == 0) ? FALSE : TRUE;

	nTemp = chkConfirmBeforeMoving_.GetCheck();
	hIniFile.SetValue( strKeyName, _T("ConfirmBeforeMoving"), (int)nTemp );
	pa::PSWConfig->GetConfigData()->bConfirmBeforeMoving = (nTemp == 0 )? FALSE : TRUE;

	nTemp = chkUsingLogging_.GetCheck();
	hIniFile.SetValue( strKeyName, _T("Using_Logging"), (int)nTemp );
	pa::PSWConfig->GetConfigData()->nEnableOperationLog	= nTemp;				// Log option
	pa::PSWConfig->GetConfigData()->nEnableIpcCommLog	= nTemp;				// Log option
	pa::PSWConfig->GetConfigData()->nEnableThreadModeLog= nTemp;				// Log option
	pa::PSWConfig->GetConfigData()->nEnableOpPenalLog	= nTemp;				// Log option
	pa::PSWConfig->GetConfigData()->nEnableExtLog		= nTemp;	
	pa::PSWConfig->GetConfigData()->nEnableErrLog		= nTemp;

	//////////////////////////////////////////////////////////////////////////
	// 1. Using. Autoloader 
	strKeyName.Format( _T("AutoLoader") );
	nTemp = chkUsingBlockAutoLoader_.GetCheck();
	hIniFile.SetValue( strKeyName, _T("Using_AutoLoader"), (int)nTemp );
	if( pa::PAutoLoader ) 
	{
		pa::PAutoLoader->pAutoLoaderConfig_->bUsingAutoLoader = (nTemp == 0) ? FALSE : TRUE;
	}

	nTemp = chkUsingAutoloaderSensor_.GetCheck();
	hIniFile.SetValue(strKeyName, _T("Using_AutoloaderSensor"), (int)nTemp);
	pa::PSWConfig->GetConfigData()->bUsingAutoloaderSensor = (nTemp == 0) ? FALSE : TRUE;

	nTemp = chkUsingAutoloaderAirBlow_.GetCheck();
	hIniFile.SetValue(strKeyName, _T("Using_AutoloaderAirBlow"), (int)nTemp);
	pa::PSWConfig->GetConfigData()->bUsingAutoloaderAirBlow = (nTemp == 0) ? FALSE : TRUE;
	//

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
			return FALSE;
		}
		Sleep( 100 );
	}
	//////////////////////////////////////////////////////////////////////////

	return TRUE;
}

void CSetupOptionDlg::OnBnClickedButtonLoadFromFile()
{
	CString strMsg, strErrMsg;

	strMsg.Format( _T("do you want to load sw-config data from \"swconfig.ini\" file ?") );

	CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_OKCANCEL, CMsgDlg::ICON_QUEST, strMsg );
	CMsgDlg::EN_RET ret = CMsgDlgThread::GetInstance()->Wait();
	if( ret == CMsgDlg::RET_CANCEL ) {
		return ;
	}

	//////////////////////////////////////////////////////////////////////////
	// log
	writeLog( _T("loading sw config data from file button click") );
	//////////////////////////////////////////////////////////////////////////

	strMsg.Format( _T("wait for loading sw-config data") );
	CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_WAIT, CMsgDlg::ICON_INFO, strMsg );

	// Coordinate Offset 
	if( load_sw_config_data( strErrMsg ) ) {
		updateState();
	} else {
		// ERROR
		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strErrMsg );
		CMsgDlgThread::GetInstance()->Wait();
		return ;
	}

	CMsgDlgThread::GetInstance()->Hide();
}

BOOL CSetupOptionDlg::load_sw_config_data( CString& strErrMsg )
{
	CString		strKeyName, strValueName, strTemp;
	CCEIniFile	hIniFile;
	int			nTemp;

	if( !hIniFile.Open( INI_SW_CONFIG_PATH ) ) {
		strErrMsg.Format( _T("ERROR : config file open fail (CSetupOptionDlg::load_sw_config_data()") );
		return FALSE;
	}

	UpdateData( TRUE );

	strKeyName.Format( _T("SWConfig") );

	// 1. Using. External OpPanel 
	hIniFile.GetValue( strKeyName, _T("Using_OpPanel"), (int*)&nTemp );
	chkUsingOpPanel_.SetCheck( nTemp );
	pa::PSWConfig->GetConfigData()->bUsingOpPanel = nTemp==0 ? FALSE : TRUE;

	// 4. Using. Air Pressure Limit 
	hIniFile.GetValue( strKeyName, _T("Using_AirPressureLimit"), (int*)&nTemp );
	chkUsingAirPressureLimit_.SetCheck( nTemp );
	pa::PSWConfig->GetConfigData()->bUsingAirLimitSensor = nTemp==0 ? FALSE : TRUE;

	// 5. Using. Auto Adjust Spindle Air Blow 
	hIniFile.GetValue( strKeyName, _T("Using_SpindleAirPurge"), (int*)&nTemp );
	chkUsingSpindleAirPurge_.SetCheck( nTemp );
	pa::PSWConfig->GetConfigData()->bUsingSpindleAirPurge = nTemp==0 ? FALSE : TRUE;

	// 6. Low Air Pressure Interval 
	hIniFile.GetValue( strKeyName, _T("AirPressureInterval"), (int*)&nTemp );
	strTemp.Format( _T("%d"), nTemp );
	btnAirPressureInterval_.SetWindowText( strTemp );
	pa::PSWConfig->GetConfigData()->nAirLimitInterval = nTemp;

	// 7. Using. Detect Block Sensor 
	hIniFile.GetValue( strKeyName, _T("Using_DetectBlockSensor"), (int*)&nTemp );
	chkUsingDetectBlockSensor_.SetCheck( nTemp );
	pa::PSWConfig->GetConfigData()->bUsingDetectBlock = nTemp==0 ? FALSE : TRUE;

	// 8. Block Grip Interval 
	hIniFile.GetValue( strKeyName, _T("BlockGripInterval"), (int*)&nTemp );
	strTemp.Format( _T("%d"), nTemp );
	btnBlockGripInterval_.SetWindowText( strTemp );
	pa::PSWConfig->GetConfigData()->nDelayGripBlock = nTemp;

	// 9. Using. Flow Sensor 
	hIniFile.GetValue( strKeyName, _T("Using_FlwoSensor"), (int*)&nTemp );
	chkUsingFlowSensor_.SetCheck( nTemp );
	pa::PSWConfig->GetConfigData()->bUsingFlowSensor = nTemp==0 ? FALSE : TRUE;

	// 10. Flow Sensor Timeout 
	hIniFile.GetValue( strKeyName, _T("FlowSensorTimeout"), (int*)&nTemp );
	strTemp.Format( _T("%d"), nTemp );
	btnFlowSensorTimeout_.SetWindowText( strTemp );
	pa::PSWConfig->GetConfigData()->nFlowSensorTimeout = nTemp;

	hIniFile.GetValue( strKeyName, _T("FlowSensorStartTimeout"), (int*)&nTemp );
	strTemp.Format( _T("%d"), nTemp );
	btnFlowSensorStartTimeout_.SetWindowText( strTemp );
	pa::PSWConfig->GetConfigData()->nFlowSensorStartTimeout = nTemp;

	hIniFile.GetValue( strKeyName, _T("PurgeAirHoldTime"), (int*)&nTemp);
	strTemp.Format(_T("%d"), nTemp);
	btnPurgeAirHoldTime_.SetWindowText(strTemp);
	pa::PSWConfig->GetConfigData()->nPurgeAirHoldTime = nTemp;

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
	hIniFile.GetValue( strKeyName, _T("Using_Logging"), (int*)&nTemp );
	chkUsingLogging_.SetCheck( nTemp );
	pa::PSWConfig->GetConfigData()->nEnableOperationLog	= nTemp;				// Log option
	pa::PSWConfig->GetConfigData()->nEnableIpcCommLog	= nTemp;				// Log option
	pa::PSWConfig->GetConfigData()->nEnableThreadModeLog= nTemp;				// Log option
	pa::PSWConfig->GetConfigData()->nEnableOpPenalLog	= nTemp;				// Log option
	pa::PSWConfig->GetConfigData()->nEnableExtLog		= nTemp;				// Log option

	//////////////////////////////////////////////////////////////////////////
	// 1. Using. Autoloader 
	strKeyName.Format( _T("AutoLoader") );
	hIniFile.GetValue( strKeyName, _T("Using_AutoLoader"), (int*)&nTemp );
	chkUsingBlockAutoLoader_.SetCheck( nTemp );

	hIniFile.GetValue(strKeyName, _T("Using_AutoloaderSensor"), (int*)&nTemp);
	chkUsingAutoloaderSensor_.SetCheck(nTemp);
	pa::PSWConfig->GetConfigData()->bUsingAutoloaderSensor = (nTemp == 0) ? FALSE : TRUE;

	hIniFile.GetValue(strKeyName, _T("Using_AutoloaderAirBlow"), (int*)&nTemp);
	chkUsingAutoloaderAirBlow_.SetCheck(nTemp);
	pa::PSWConfig->GetConfigData()->bUsingAutoloaderAirBlow = (nTemp == 0) ? FALSE : TRUE;

	//
	hIniFile.Close();

	return TRUE;
}

void CSetupOptionDlg::OnBnClickedButtonBlockGripInterval()
{
	CNumericInputDlg dlg;
	CString	strTemp;

	btnBlockGripInterval_.GetWindowText( strTemp );

	dlg.SetIsFloatType( FALSE );
	dlg.SetPrevNumber( (int)_ttoi((LPCTSTR)strTemp) );
	dlg.SetProperty( CNumericInputDlg::PROPERTY_CALC_BUTTON );

	if( dlg.DoModal() == IDOK ) 
	{
		int nVal = (int)_ttoi( (LPCTSTR)dlg.GetNumber() );
		CString strTemp;
		strTemp.Format( _T("%d"), nVal );
		btnBlockGripInterval_.SetWindowText( strTemp );
	}
}

void CSetupOptionDlg::OnBnClickedButtonAirPressureInterval()
{
	CNumericInputDlg dlg;
	CString strTemp;

	btnAirPressureInterval_.GetWindowText( strTemp );

	dlg.SetIsFloatType( FALSE );
	dlg.SetPrevNumber( (int)_ttoi( (LPCTSTR)strTemp ) );
	dlg.SetProperty( CNumericInputDlg::PROPERTY_CALC_BUTTON );

	if( dlg.DoModal() == IDOK ) 
	{
		int nVal = (int)_ttoi( (LPCTSTR)dlg.GetNumber() );
		CString strTemp;
		strTemp.Format( _T("%d"), nVal );
		btnAirPressureInterval_.SetWindowText( strTemp );
	}
}

void CSetupOptionDlg::OnBnClickedCheckDemoMode()
{
	BOOL b = (BOOL)( chkDemoMode_.GetCheck() == 0 ? FALSE : TRUE ); 

	pa::PPAStatus->GetThreadState()->bIsDemoMode_ = b;
}

void CSetupOptionDlg::OnTimer(UINT_PTR nIDEvent)
{
	KillTimer( 1 );

	updateControlState();

	updateState_MenuButton();

	if( IsWindowVisible() == TRUE ) {
		SetTimer( 1, 200, NULL );
	}

	CDialogListPage::OnTimer(nIDEvent);
}

// stop 모드가 아닐 경우, 모든 항목을 disable 시킨다 
void CSetupOptionDlg::updateControlState()
{
	static int PREV_STATE = -1;
	int	curr_state = ( pa::PPAStatus->GetRunMode() == pa::RUNMODE_STOP ) ? 1 : 0;

	//////////////////////////////////////////////////////////////////////////
	//
	if( pa::GET_CURRENT_USERMODE() < pa::USER_MODE_MGR )
	{
		// 모든 컨트롤 disable 
		chkUsingAutoloaderSensor_.EnableWindow(FALSE);
		chkUsingAutoloaderAirBlow_.EnableWindow(FALSE);
		chkUsingBlockAutoLoader_.EnableWindow( FALSE );
		chkUsingOpPanel_.EnableWindow( FALSE );
		chkUsingDetectBlockSensor_.EnableWindow( FALSE );
		btnBlockGripInterval_.EnableWindow( FALSE );
		chkUsingFlowSensor_.EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_BUTTON_FLOW_SENSOR_TIMEOUT))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_WET))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_DRY))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_Z_WET))->EnableWindow( FALSE );
		chkUsingAirPressureLimit_.EnableWindow( FALSE );
		btnPurgeAirHoldTime_.EnableWindow(FALSE);
		chkUsingOpPanel_.EnableWindow( FALSE );
		btnAirPressureInterval_.EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_BUTTON_SAVE))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_BUTTON_LOAD_FROM_FILE))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_OCCURED_STOP))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_RESTART_FROM_TOOL_CHANGE_LINE))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_OCCURED_RESTART_FROM_BEGIN))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_OCCURED_START_NEXT_NC_FILE))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_OCCURED_USER_CONFIRM))->EnableWindow( FALSE );
		chkUsingSpindleAirPurge_.EnableWindow( FALSE );
		((CStatic*)GetDlgItem(IDC_STATIC_PURGE_AIR_HOLD_TIME))->EnableWindow(FALSE);
		((CButton*)GetDlgItem(IDC_CHECK_INVALID_NC_CODE))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_CHECK_NC_FILE_TAG))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_CHECK_TRANSFORM_COORDINATE))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_CHECK_USE_MULTIPLE_READY_POS))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_CHECK_USE_CONFIRMATION_BEFORE_MOVING))->EnableWindow( FALSE );
		chkDemoMode_.EnableWindow( FALSE );
		chkUsingFlowSensor_.EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_BUTTON_FLOW_SENSOR_TIMEOUT))->EnableWindow( FALSE );
		((CStatic*)GetDlgItem(IDC_STATIC_FLOW_SENSOR_TIMEOUT))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_CHECK_USING_LOGGING))->EnableWindow( FALSE );

		((CButton*)GetDlgItem(IDC_BUTTON_FLOW_SENSOR_START_TIMEOUT))->EnableWindow(FALSE);
		((CButton*)GetDlgItem(IDC_CHECK_MACHINE_ID))->EnableWindow(FALSE);

		// 나머지 Static Control 
		((CStatic*)GetDlgItem(IDC_STATIC_AIR_PRESSURE_INTERVAL))->EnableWindow(FALSE);
		((CStatic*)GetDlgItem(IDC_STATIC_BLOCK_GRIP_INTERVAL))->EnableWindow(FALSE);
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
		BOOL bEnableAutoLaoder = (pa::MODEL_INFO.GetAutoLoaderType() == pa::SModelInfo2::AL_TYPE_NONE) ? FALSE : TRUE;
		if( bEnableAutoLaoder == FALSE ) 
		{
			chkUsingBlockAutoLoader_.EnableWindow( bEnableAutoLaoder );
			chkUsingDetectBlockSensor_.EnableWindow( bEnableAutoLaoder );
			
			chkUsingAutoloaderSensor_.EnableWindow(FALSE);
			chkUsingAutoloaderAirBlow_.EnableWindow(FALSE);
		}
		else 
		{
			chkUsingBlockAutoLoader_.EnableWindow( curr_state );
			chkUsingDetectBlockSensor_.EnableWindow( curr_state );

			if (chkUsingBlockAutoLoader_.GetCheck() == 0)
			{
				chkUsingAutoloaderSensor_.EnableWindow(FALSE);
				chkUsingAutoloaderAirBlow_.EnableWindow(FALSE);
			}
			else 
			{
				chkUsingAutoloaderSensor_.EnableWindow(curr_state);
				chkUsingAutoloaderAirBlow_.EnableWindow(curr_state);
			}
		}

		btnBlockGripInterval_.EnableWindow( curr_state );
		((CStatic*)GetDlgItem(IDC_STATIC_BLOCK_GRIP_INTERVAL))->EnableWindow( curr_state );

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
		chkUsingBlockAutoLoader_.EnableWindow( FALSE );
		chkUsingDetectBlockSensor_.EnableWindow( FALSE );
		btnBlockGripInterval_.EnableWindow( FALSE );
		((CStatic*)GetDlgItem(IDC_STATIC_BLOCK_GRIP_INTERVAL))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_WET))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_DRY))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_Z_WET))->EnableWindow( FALSE );	
		((CStatic*)GetDlgItem(IDC_STATIC_SELECT_M28_OPERATION))->EnableWindow( FALSE );
#endif 

		chkUsingAirPressureLimit_.EnableWindow( TRUE );
		chkUsingOpPanel_.EnableWindow( curr_state );

		btnAirPressureInterval_.EnableWindow( curr_state );

		((CButton*)GetDlgItem(IDC_BUTTON_SAVE))->EnableWindow( curr_state );
		((CButton*)GetDlgItem(IDC_BUTTON_LOAD_FROM_FILE))->EnableWindow( curr_state );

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

		((CButton*)GetDlgItem(IDC_CHECK_USING_LOGGING))->EnableWindow( curr_state );

		chkDemoMode_.EnableWindow( curr_state );

		((CButton*)GetDlgItem(IDC_BUTTON_FLOW_SENSOR_START_TIMEOUT))->EnableWindow(curr_state);
		((CButton*)GetDlgItem(IDC_CHECK_MACHINE_ID))->EnableWindow(curr_state);

		//////////////////////////////////////////////////////////////////////////
		// Flow Sensor 옵션
		BOOL bEnableFlowSensor = (pa::MODEL_INFO.IsUsingFlowSensor() == 0) ? FALSE : TRUE;

		chkUsingFlowSensor_.EnableWindow( bEnableFlowSensor );
		((CButton*)GetDlgItem(IDC_BUTTON_FLOW_SENSOR_TIMEOUT))->EnableWindow( bEnableFlowSensor );
		((CStatic*)GetDlgItem(IDC_STATIC_FLOW_SENSOR_TIMEOUT))->EnableWindow( bEnableFlowSensor );

		//////////////////////////////////////////////////////////////////////////
		// PurgeAir 속성을 RND 모드에서만 변경할 수 있다 
		BOOL bPurgeEnable = FALSE;
		if (pa::GET_CURRENT_USERMODE() == pa::USER_MODE_RND)
		{
			bPurgeEnable = TRUE;
		}
		chkUsingSpindleAirPurge_.EnableWindow( bPurgeEnable );
		btnPurgeAirHoldTime_.EnableWindow( bPurgeEnable );
		((CStatic*)GetDlgItem(IDC_STATIC_PURGE_AIR_HOLD_TIME))->EnableWindow(bPurgeEnable);

		// 나머지 Static Control 
		((CStatic*)GetDlgItem(IDC_STATIC_AIR_PRESSURE_INTERVAL))->EnableWindow(TRUE);
		((CStatic*)GetDlgItem(IDC_STATIC_BLOCK_GRIP_INTERVAL))->EnableWindow(TRUE);
		((CStatic*)GetDlgItem(IDC_STATIC_SELECT_M28_OPERATION))->EnableWindow(TRUE);
		((CStatic*)GetDlgItem(IDC_STATIC_TOOL_ERROR_MSG))->EnableWindow(TRUE);
		((CStatic*)GetDlgItem(IDC_STATIC_NCFILE_LOADING))->EnableWindow(TRUE);
		((CStatic*)GetDlgItem(IDC_STATIC_READY_POSITIONS))->EnableWindow(TRUE);
	}
}

void CSetupOptionDlg::updateState_MenuButton()
{
	static int PREV_MODE = -1;
	pa::EN_RUNMODE hRunMode = pa::PPAStatus->GetRunMode();
	int is_stop_mode = ( hRunMode == pa::RUNMODE_STOP ) ? 1 : 0;

	//////////////////////////////////////////////////////////////////////////
	// 
	if( pa::GET_CURRENT_USERMODE() < pa::USER_MODE_MGR )
	{
		((CButton*)GetDlgItem(IDC_BUTTON_DOWNLOAD_TO_COLTROLLOR))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_BUTTON_SAVE))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_BUTTON_LOAD_FROM_FILE))->EnableWindow( FALSE );
		PREV_MODE = -1;
		return ;
	}
	//////////////////////////////////////////////////////////////////////////

	if( PREV_MODE != is_stop_mode )
	{
		is_stop_mode = PREV_MODE;
		BOOL bEnable		= is_stop_mode == 0 ? FALSE : TRUE;
		BOOL bDLBTN_Enable	= bEnable && bEnableDownloadButton_;
		((CButton*)GetDlgItem(IDC_BUTTON_DOWNLOAD_TO_COLTROLLOR))->EnableWindow( bDLBTN_Enable );
		((CButton*)GetDlgItem(IDC_BUTTON_SAVE))->EnableWindow( bEnable );
		((CButton*)GetDlgItem(IDC_BUTTON_LOAD_FROM_FILE))->EnableWindow( bEnable );
	}
}

void CSetupOptionDlg::OnBnClickedRadioSelectOperM28_WET()
{
	// Select WET 
	if (chkUsingBlockAutoLoader_.GetCheck() == TRUE)
	{
		chkUsingAutoloaderAirBlow_.SetCheck(TRUE);
	}
	nSelectOperationM28_ = pa::SModelInfo2::M28_TYPE_WET;
	UpdateData(FALSE);
}

void CSetupOptionDlg::OnBnClickedRadioSelectOperM28_DRY()
{
	// Select DRY
	if (chkUsingBlockAutoLoader_.GetCheck() == TRUE)
	{
		chkUsingAutoloaderAirBlow_.SetCheck(TRUE);
	}
	nSelectOperationM28_ = pa::SModelInfo2::M28_TYPE_DRY;
	UpdateData(FALSE);
}

void CSetupOptionDlg::OnBnClickedRadioSelectOperM28_ZWET()
{
	// Selet Zirconia 
	if (chkUsingAutoloaderAirBlow_.GetCheck() == TRUE)
	{
		chkUsingAutoloaderAirBlow_.SetCheck(TRUE);
	}
	nSelectOperationM28_ = pa::SModelInfo2::M28_TYPE_Z_WET; 
	UpdateData(FALSE);
}

// AutoLoader의 사용 유무를 변경할 때 마다, 툴 에러 처리 방법을 Default로 변경한다 
void CSetupOptionDlg::OnBnClickedCheckUsingBlockAutoloader()
{
	BOOL b = chkUsingBlockAutoLoader_.GetCheck();

	if( b ) 
	{
		UpdateData(TRUE);

		// AutoLoader 사용 
		chkUsingDetectBlockSensor_.SetCheck( TRUE );
		chkUsingAutoloaderSensor_.SetCheck(TRUE);
		
		// Air Blow는 WET Type일때만 선택, DRY일 경우 FALSE 
		if (nSelectOperationM28_ == 0) 
		{
			chkUsingAutoloaderAirBlow_.SetCheck(TRUE);
		} 
		else 
		{
			chkUsingAutoloaderAirBlow_.SetCheck(FALSE);
		}

		// 2017.06.19 
		//	- NC 파일 정렬 확인 
		CMsgDlg::EN_RET hRet = CMsgDlg::RET_NUM;
		CString strTemp, strMsg(_T(""));

		strTemp.Format( _T("do you want to sort nc-file list ?\n\n") );	strMsg += strTemp;
		strTemp.Format( _T(" - yes : sort nc-files\n") ); strMsg += strTemp;
		strTemp.Format( _T(" - no  : don't sort nc-files\n") ); strMsg += strTemp;
		strTemp.Format( _T(" - cancel : don't select autolaoder\n") ); strMsg += strTemp;

		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_YESNOCANCEL, CMsgDlg::ICON_QUEST, strMsg );
		hRet = CMsgDlgThread::GetInstance()->Wait();

		switch( hRet )
		{
		case CMsgDlg::RET_YES:
			pa::PNCFileMgr->SortNCFileList( TRUE );
			break;
		case CMsgDlg::RET_NO:
			break;
		case CMsgDlg::RET_CANCEL:
			// autoloader를 unselect 상태로 만든다 
			chkUsingBlockAutoLoader_.SetCheck( FALSE );
			break;
		}
	}
	else 
	{
		// chkUsingDetectBlockSensor_.SetCheck( FALSE );
		chkUsingAutoloaderSensor_.SetCheck(FALSE);
		chkUsingAutoloaderAirBlow_.SetCheck(FALSE);
	}

	UpdateData( FALSE );

}

void CSetupOptionDlg::writeLog( LPCTSTR log_msg )
{
	//////////////////////////////////////////////////////////////////////////
	// log 
	WriteLog( CLog::TYPE_OPER, 5, log_msg );
	//////////////////////////////////////////////////////////////////////////
}

void CSetupOptionDlg::OnBnClickedCheckUsingDetectBlockSensor()
{
	BOOL b = chkUsingDetectBlockSensor_.GetCheck();
	int  val = 0;

	if( b )
	{
		// Block Sensor 사용 
		val = 0;
	}
	else
	{
		// Block Sensot 미사용
		val = 1;
	}

	// 파일에 저장 
// 	CCEIniFile hIniFile;
// 	hIniFile.Open( INI_INIT_DOWNLOAD_PATH );
// 	hIniFile.SetValue( CString(_T("P5019")), CString(_T("Data")), (int)val );
// 	hIniFile.Close();

}

void CSetupOptionDlg::OnBnClickedButtonFlowSensorTimeout()
{
	CNumericInputDlg dlg;
	CString	strTemp;

	btnFlowSensorTimeout_.GetWindowText( strTemp );

	dlg.SetIsFloatType( FALSE );
	dlg.SetPrevNumber( (int)_ttoi((LPCTSTR)strTemp) );
	dlg.SetProperty( 0 );

	if( dlg.DoModal() == IDOK ) 
	{
		int nVal = (int)_ttoi( (LPCTSTR)dlg.GetNumber() );
		CString strTemp;
		strTemp.Format( _T("%d"), nVal );
		btnFlowSensorTimeout_.SetWindowText( strTemp );
	}
}

// PC에서 제어기로 데이터를 전송 한다
//	- flow sensor 사용 유무, timeout 데이터  
void CSetupOptionDlg::OnBnClickedButtonDownloadToColtrollor()
{
	CString strMsg;

	strMsg.Format( _T("not implemented !") );

	CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_WARM, strMsg );
	CMsgDlgThread::GetInstance()->Wait();

}

// 제어기에서 PC로 데이터를 전송 한다 
void CSetupOptionDlg::upload_to_pc()
{
	CString strMsg;
	DWORD	dwTime;

	//////////////////////////////////////////////////////////////////////////
	// log
	writeLog( _T("upload option data button click") );
	//////////////////////////////////////////////////////////////////////////

	strMsg.Format( _T("wait for upload option data") );
	CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_WAIT, CMsgDlg::ICON_INFO, strMsg );

	pa::PPAStatus->SetIpcCommandComplete( FALSE );
	PPNC_IPC_CLIENT->UploadOperationM28();
	Sleep( 500 );
	dwTime = GetTickCount();
	while( pa::PPAStatus->GetThreadState()->bIpcCmdComplete_ == FALSE ) {
		if( GetTickCount()-dwTime > 10000 ) {
			// 에러 
			strMsg.Format( _T("Failed to upload data") );
			CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_WARM, strMsg );
			CMsgDlgThread::GetInstance()->Wait();
			updateState();
			return ;
		}
		Sleep( 100 );
	}

	updateState();

	CMsgDlgThread::GetInstance()->Hide();
}

void CSetupOptionDlg::OnBnClickedCheckUsingFlowSensor()
{

}

void CSetupOptionDlg::OnBnClickedCheckInvalidNcCode()
{
	BOOL b = chkInvalidNcCode_.GetCheck();

	if( b ) {
		chkInvalidNcCode_.SetCheck( TRUE );
	} else {
		chkInvalidNcCode_.SetCheck( FALSE );
	}

	UpdateData( FALSE );
}

void CSetupOptionDlg::OnBnClickedCheckNcFileTag()
{
	BOOL b = chkNcFileTag_.GetCheck();

	if( b ) {
		chkNcFileTag_.SetCheck( TRUE );
	} else {
		chkNcFileTag_.SetCheck( FALSE );
	}

	UpdateData( FALSE );
}

void CSetupOptionDlg::OnBnClickedCheckTransformCoordinate()
{
	BOOL b = chkTransformCoord_.GetCheck();

	if( b ) {
		chkTransformCoord_.SetCheck( TRUE );
	} else {
		chkTransformCoord_.SetCheck( FALSE );
	}

	UpdateData( FALSE );
}

void CSetupOptionDlg::OnBnClickedCheckUsingSpindleAirPurge()
{
	BOOL b = ( chkUsingSpindleAirPurge_.GetCheck() == 0 ) ? FALSE : TRUE;

	pa::PSWConfig->GetConfigData()->bUsingSpindleAirPurge = b;

	if (b == FALSE)
	{
		// hold time을 0으로 만든다. 
		// 0으로 바꾸지 않는다
		// 		pa::PSWConfig->GetConfigData()->nPurgeAirHoldTime = 0;
		// 		CString strTemp;
		// 		strTemp.Format( _T("%d"), pa::PSWConfig->GetConfigData()->nPurgeAirHoldTime );
		// 		btnPurgeAirHoldTime_.SetWindowText( strTemp );
	}
}


void CSetupOptionDlg::PreInitDialog()
{
	CString strImageFilePath;
	CDC*	pDC = GetDC();
	CRect	rcWnd;
	GetClientRect( &CUIrectSO );
	MoveWindow(0,0,1281,648);
	//////////////////////////////////////////////////////////////////////////
	strImageFilePath.Format( _T("%s\\Background_setup.bmp"), pResourcePath_ );

	GetClientRect( &rcWnd );

	pCanvasCE_ = new hcutil::CCanvasCE();
	ASSERT(pCanvasCE_ );
	pCanvasCE_->Create( this, pDC->GetSafeHdc(), rcWnd.Width(), rcWnd.Height(), RGB(1, 1, 0) );
	pCanvasCE_->GetCanvasCELayerMgr()->Add( FALSE, RGB(0, 0, 0) );
	pCanvasCE_->GetCanvasCELayerMgr()->Add( TRUE, RGB(255, 0, 255) );

	pCanvasCE_->GetCanvasCELayerMgr()->Get( 0 )->FillSolidRect( rcWnd, pa::CLR_SETUP_OPTION );
	pCanvasCE_->GetCanvasCELayerMgr()->Get( 1 )->LoadImageFormFile( strImageFilePath, CPoint(0, 0), CPoint(rcWnd.Width(), rcWnd.Height()) );
	//////////////////////////////////////////////////////////////////////////

	ReleaseDC( pDC );
	pDC = NULL;

	CDialogListPage::PreInitDialog();
}

void CSetupOptionDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting

	if( pCanvasCE_ ) {
		pCanvasCE_->Draw( dc.m_hDC, dc.m_ps.rcPaint );
	}
}

//////////////////////////////////////////////////////////////////////////

void CSetupOptionDlg::OnBnClickedCheckUsingOpPanel()
{
}

void CSetupOptionDlg::OnBnClickedCheckUsingAirPressureLimit()
{
}

void CSetupOptionDlg::OnBnClickedCheckUsingLogging()
{
}

void CSetupOptionDlg::OnBnClickedRadioToolErrOccuredStop()
{
}

void CSetupOptionDlg::OnBnClickedRadioToolErrRestartFromToolChangeLine()
{
}

void CSetupOptionDlg::OnBnClickedRadioToolErrOccuredRestartFromBegin()
{
}

void CSetupOptionDlg::OnBnClickedRadioToolErrOccuredStartNextNcFile()
{
}

void CSetupOptionDlg::OnBnClickedRadioToolErrOccuredUserConfirm()
{
}

void CSetupOptionDlg::OnBnClickedButtonPurgeAirHoldTime()
{
	CNumericInputDlg dlg;
	CString strTemp;

	btnPurgeAirHoldTime_.GetWindowText(strTemp);

	dlg.SetIsFloatType( FALSE );
	dlg.SetPrevNumber( (int)_ttoi((LPCTSTR)strTemp) );
	dlg.SetProperty( 0 );

	if( dlg.DoModal() == IDOK ) 
	{
		int nVal = (int)_ttoi( (LPCTSTR)dlg.GetNumber() );
		CString strTemp;
		strTemp.Format( _T("%d"), nVal );
		btnPurgeAirHoldTime_.SetWindowText( strTemp );
	}
}


void CSetupOptionDlg::OnBnClickedButtonFlowSensorStartTimeout()
{
	CNumericInputDlg dlg;
	CString	strTemp;

	btnFlowSensorStartTimeout_.GetWindowText( strTemp );

	dlg.SetIsFloatType( FALSE );
	dlg.SetPrevNumber( (int)_ttoi((LPCTSTR)strTemp) );
	dlg.SetProperty( 0 );

	if( dlg.DoModal() == IDOK ) 
	{
		int nVal = (int)_ttoi( (LPCTSTR)dlg.GetNumber() );
		CString strTemp;
		strTemp.Format( _T("%d"), nVal );
		btnFlowSensorStartTimeout_.SetWindowText( strTemp );
	}
}

void CSetupOptionDlg::OnBnClickedCheckUseMultipleReadyPos()
{
	BOOL b = chkUseMoreReadyPos_.GetCheck();

	if( b ) {
		chkUseMoreReadyPos_.SetCheck( TRUE );
	} else {
		chkUseMoreReadyPos_.SetCheck( FALSE );
	}

	UpdateData( FALSE );
}

void CSetupOptionDlg::OnBnClickedCheckUseConfirmationBeforeMoving()
{
	BOOL b = chkConfirmBeforeMoving_.GetCheck();

	if( b ) {
		chkConfirmBeforeMoving_.SetCheck( TRUE );
	} else {
		chkConfirmBeforeMoving_.SetCheck( FALSE );
	}

	UpdateData( FALSE );
}

void CSetupOptionDlg::OnBnClickedCheckMachineId()
{
	BOOL b = chkMachineID_.GetCheck();
	if (b) { chkMachineID_.SetCheck(TRUE); }
	else { chkMachineID_.SetCheck(FALSE); }
	UpdateData(FALSE);
}
