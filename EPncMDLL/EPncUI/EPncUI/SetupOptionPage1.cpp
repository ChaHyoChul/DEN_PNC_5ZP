// SetupOptionPage1.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "SetupOptionPage1.h"
#include "MsgDlgThread.h"
#include "NumericInputDlg.h"

// CSetupOptionPage1 대화 상자입니다.

IMPLEMENT_DYNCREATE(CSetupOptionPage1, CDialogListPage)

CSetupOptionPage1::CSetupOptionPage1(CWnd* pParent /*=NULL*/)
	: CDialogListPage(CSetupOptionPage1::IDD, pParent)
{
	bEnableDownloadButton_ = FALSE;
}
 
CSetupOptionPage1::~CSetupOptionPage1()
{
}

void CSetupOptionPage1::DoDataExchange(CDataExchange* pDX)
{
	CDialogListPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CHECK_USING_BLOCK_AUTOLOADER, chkUsingAutoloader_);

	DDX_Control(pDX, IDC_CHECK_USING_AUTOLOADER_SENSOR, chkUsingAutoloaderSensor_);
	DDX_Control(pDX, IDC_CHECK_USING_AIR_BLOW, chkUsingAutoloaderAirBlow_);
	DDX_Control(pDX, IDC_CHECK_USING_OP_PANEL, chkUsingOpPanel_);
	DDX_Control(pDX, IDC_CHECK_USING_AIR_PRESSURE_LIMIT, chkUsingAirPressureLimit_);
	DDX_Control(pDX, IDC_CHECK_USING_SPINDLE_AIR_PURGE, chkUsingSpindleAirPurge_);
	DDX_Control(pDX, IDC_BUTTON_PURGE_AIR_HOLD_TIME, btnPurgeAirHoldTime_);
	DDX_Control(pDX, IDC_BUTTON_AIR_PRESSURE_INTERVAL, btnAirPressureInterval_);
	DDX_Control(pDX, IDC_CHECK_USING_DETECT_BLOCK_SENSOR, chkUsingDetectBlockSensor_);
	DDX_Control(pDX, IDC_BUTTON_BLOCK_GRIP_INTERVAL, btnBlockGripInterval_);
	DDX_Control(pDX, IDC_CHECK_USING_FLOW_SENSOR, chkUsingFlowSensor_);
	DDX_Control(pDX, IDC_BUTTON_FLOW_SENSOR_START_TIMEOUT, btnFlowSensorStartTimeout_);
	DDX_Control(pDX, IDC_BUTTON_FLOW_SENSOR_TIMEOUT, btnFlowSensorTimeout_);
	DDX_Control(pDX, IDC_CHECK_USING_LOGGING, chkUsingLogging_);
}

void CSetupOptionPage1::StartPageWork()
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

void CSetupOptionPage1::StopPageWork()
{
	KillTimer( 1 );
}

void CSetupOptionPage1::UpdatePage()
{

}

// 컨트롤러 상태를 표시 한다 
void CSetupOptionPage1::updateState()
{
	CString strTemp;
	BOOL bUsingAutolaoder = pa::PAutoLoader->IsUsingAutoLoader();

// 	chkUsingAutoloader_.SetCheck( pa::PAutoLoader->IsUsingAutoLoader() );
// 	chkUsingAutoloaderSensor_.SetCheck(pa::PSWConfig->GetConfigData()->bUsingAutoloaderSensor);
// 	chkUsingAutoloaderAirBlow_.SetCheck(pa::PSWConfig->GetConfigData()->bUsingAutoloaderAirBlow);
	chkUsingAutoloader_.SetCheck(bUsingAutolaoder);
	chkUsingAutoloaderSensor_.SetCheck(pa::PSWConfig->GetConfigData()->bUsingAutoloaderSensor);
	chkUsingAutoloaderAirBlow_.SetCheck(pa::PSWConfig->GetConfigData()->bUsingAutoloaderAirBlow);
	//chkUsingAutoloaderSensor_.EnableWindow(bUsingAutolaoder);
	//chkUsingAutoloaderAirBlow_.EnableWindow(bUsingAutolaoder);

	chkUsingOpPanel_.SetCheck( pa::PSWConfig->GetConfigData()->bUsingOpPanel );

	chkUsingDetectBlockSensor_.SetCheck( pa::PSWConfig->GetConfigData()->bUsingDetectBlock );

	chkUsingAirPressureLimit_.SetCheck( pa::PSWConfig->GetConfigData()->bUsingAirLimitSensor );

	strTemp.Format( _T("%d"), pa::PSWConfig->GetConfigData()->nDelayGripBlock );
	btnBlockGripInterval_.SetWindowText( strTemp );

	strTemp.Format( _T("%d"), pa::PSWConfig->GetConfigData()->nAirLimitInterval );
	btnAirPressureInterval_.SetWindowText( strTemp );

	chkUsingFlowSensor_.SetCheck( pa::PSWConfig->GetConfigData()->bUsingFlowSensor );

	strTemp.Format( _T("%d"), pa::PSWConfig->GetConfigData()->nFlowSensorTimeout );
	btnFlowSensorTimeout_.SetWindowText( strTemp );
	strTemp.Format(_T("%d"), pa::PSWConfig->GetConfigData()->nFlowSensorStartTimeout);
	btnFlowSensorStartTimeout_.SetWindowText(strTemp);

	chkUsingSpindleAirPurge_.SetCheck( pa::PSWConfig->GetConfigData()->bUsingSpindleAirPurge );
	strTemp.Format(_T("%d"), pa::PSWConfig->GetConfigData()->nPurgeAirHoldTime);
	btnPurgeAirHoldTime_.SetWindowText(strTemp);

	chkUsingLogging_.SetCheck(TRUE);

	UpdateData( FALSE );	
}

void CSetupOptionPage1::upload_to_pc()
{

}

void CSetupOptionPage1::writeLog(LPCTSTR log_msg)
{
	//////////////////////////////////////////////////////////////////////////
	// log 
	WriteLog( CLog::TYPE_OPER, 5, log_msg );
	//////////////////////////////////////////////////////////////////////////
}

void CSetupOptionPage1::updateControlState()
{
	static int PREV_STATE = -1;
	int	curr_state = ( pa::PPAStatus->GetRunMode() == pa::RUNMODE_STOP ) ? 1 : 0;

	//////////////////////////////////////////////////////////////////////////
	//
	if( pa::GET_CURRENT_USERMODE() < pa::USER_MODE_MGR )
	{
		// 모든 컨트롤 disable 
		chkUsingAutoloader_.EnableWindow( FALSE );
		chkUsingAutoloaderSensor_.EnableWindow(FALSE);
		chkUsingAutoloaderAirBlow_.EnableWindow(FALSE);
		chkUsingOpPanel_.EnableWindow( FALSE );
		chkUsingDetectBlockSensor_.EnableWindow( FALSE );
		btnBlockGripInterval_.EnableWindow( FALSE );
		chkUsingFlowSensor_.EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_BUTTON_FLOW_SENSOR_TIMEOUT))->EnableWindow( FALSE );
//		((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_WET))->EnableWindow( FALSE );
// 		((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_DRY))->EnableWindow( FALSE );
// 		((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_Z_WET))->EnableWindow( FALSE );
		chkUsingAirPressureLimit_.EnableWindow( FALSE );
		btnPurgeAirHoldTime_.EnableWindow(FALSE);
		chkUsingOpPanel_.EnableWindow( FALSE );
		btnAirPressureInterval_.EnableWindow( FALSE );
// 		((CButton*)GetDlgItem(IDC_BUTTON_SAVE))->EnableWindow( FALSE );
// 		((CButton*)GetDlgItem(IDC_BUTTON_LOAD_FROM_FILE))->EnableWindow( FALSE );
// 		((CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_OCCURED_STOP))->EnableWindow( FALSE );
// 		((CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_RESTART_FROM_TOOL_CHANGE_LINE))->EnableWindow( FALSE );
// 		((CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_OCCURED_RESTART_FROM_BEGIN))->EnableWindow( FALSE );
// 		((CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_OCCURED_START_NEXT_NC_FILE))->EnableWindow( FALSE );
// 		((CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_OCCURED_USER_CONFIRM))->EnableWindow( FALSE );
		chkUsingSpindleAirPurge_.EnableWindow( FALSE );
		((CStatic*)GetDlgItem(IDC_STATIC_PURGE_AIR_HOLD_TIME))->EnableWindow(FALSE);
//		((CButton*)GetDlgItem(IDC_CHECK_INVALID_NC_CODE))->EnableWindow( FALSE );
// 		((CButton*)GetDlgItem(IDC_CHECK_NC_FILE_TAG))->EnableWindow( FALSE );
// 		((CButton*)GetDlgItem(IDC_CHECK_TRANSFORM_COORDINATE))->EnableWindow( FALSE );
// 		((CButton*)GetDlgItem(IDC_CHECK_USE_MULTIPLE_READY_POS))->EnableWindow( FALSE );
// 		((CButton*)GetDlgItem(IDC_CHECK_USE_CONFIRMATION_BEFORE_MOVING))->EnableWindow( FALSE );
// 		chkDemoMode_.EnableWindow( FALSE );
		chkUsingFlowSensor_.EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_BUTTON_FLOW_SENSOR_TIMEOUT))->EnableWindow( FALSE );
		((CStatic*)GetDlgItem(IDC_STATIC_FLOW_SENSOR_TIMEOUT))->EnableWindow( FALSE );
		((CButton*)GetDlgItem(IDC_CHECK_USING_LOGGING))->EnableWindow( FALSE );

		((CButton*)GetDlgItem(IDC_BUTTON_FLOW_SENSOR_START_TIMEOUT))->EnableWindow(FALSE);
// 		((CButton*)GetDlgItem(IDC_CHECK_MACHINE_ID))->EnableWindow(FALSE);

		// 나머지 Static Control 
		((CStatic*)GetDlgItem(IDC_STATIC_AIR_PRESSURE_INTERVAL))->EnableWindow(FALSE);
		((CStatic*)GetDlgItem(IDC_STATIC_BLOCK_GRIP_INTERVAL))->EnableWindow(FALSE);
//		((CStatic*)GetDlgItem(IDC_STATIC_SELECT_M28_OPERATION))->EnableWindow(FALSE);
//		((CStatic*)GetDlgItem(IDC_STATIC_TOOL_ERROR_MSG))->EnableWindow(FALSE);
// 		((CStatic*)GetDlgItem(IDC_STATIC_NCFILE_LOADING))->EnableWindow(FALSE);
// 		((CStatic*)GetDlgItem(IDC_STATIC_READY_POSITIONS))->EnableWindow(FALSE);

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
			chkUsingAutoloader_.EnableWindow( bEnableAutoLaoder );
			chkUsingDetectBlockSensor_.EnableWindow( bEnableAutoLaoder );

			chkUsingAutoloaderSensor_.EnableWindow(FALSE);
			chkUsingAutoloaderAirBlow_.EnableWindow(FALSE);
		}
		else 
		{
			chkUsingAutoloader_.EnableWindow( curr_state );
			chkUsingDetectBlockSensor_.EnableWindow( curr_state );

			if (chkUsingAutoloader_.GetCheck() == 0)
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

//		((CStatic*)GetDlgItem(IDC_STATIC_SELECT_M28_OPERATION))->EnableWindow( curr_state );	//
// 		switch( pa::MODEL_INFO.GetM28Type() )
// 		{
// 		case pa::SModelInfo2::M28_TYPE_WET:
// 			((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_WET))->EnableWindow( curr_state );			// WET
// 			((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_DRY))->EnableWindow( FALSE );				// DRY
// 			((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_Z_WET))->EnableWindow( FALSE );				// Zirconia WET 
// 			break;
// 		case pa::SModelInfo2::M28_TYPE_DRY:
// 			((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_WET))->EnableWindow( FALSE );				// WET
// 			((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_DRY))->EnableWindow( curr_state );			// DRY
// 			((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_Z_WET))->EnableWindow( FALSE );				// Zirconia WET 
// 			break;
// 		case pa::SModelInfo2::M28_TYPE_Z_WET:
// 			((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_WET))->EnableWindow( FALSE );				// WET
// 			((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_DRY))->EnableWindow( FALSE );				// DRY
// 			((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_Z_WET))->EnableWindow( curr_state );		// Zirconia WET 
// 			break; 
// 		case pa::SModelInfo2::M28_TYPE_SELECT:
// 		default:
// 			((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_WET))->EnableWindow( curr_state );			// WET
// 			((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_DRY))->EnableWindow( curr_state );			// DRY
// 			((CButton*)GetDlgItem(IDC_RADIO_SELECT_OPER_M28_Z_WET))->EnableWindow( curr_state );		// Zirconia WET 
// 			break;
// 		}
#else 
		chkUsingAutoloader_.EnableWindow( FALSE );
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

// 		((CButton*)GetDlgItem(IDC_BUTTON_SAVE))->EnableWindow( curr_state );
// 		((CButton*)GetDlgItem(IDC_BUTTON_LOAD_FROM_FILE))->EnableWindow( curr_state );

//		((CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_OCCURED_STOP))->EnableWindow( curr_state );
// 		((CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_RESTART_FROM_TOOL_CHANGE_LINE))->EnableWindow( curr_state );
//		((CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_OCCURED_RESTART_FROM_BEGIN))->EnableWindow( curr_state );
// 		((CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_OCCURED_START_NEXT_NC_FILE))->EnableWindow( curr_state );
//		((CButton*)GetDlgItem(IDC_RADIO_TOOL_ERR_OCCURED_USER_CONFIRM))->EnableWindow( curr_state );

//		((CButton*)GetDlgItem(IDC_CHECK_INVALID_NC_CODE))->EnableWindow( curr_state );
// 		((CButton*)GetDlgItem(IDC_CHECK_NC_FILE_TAG))->EnableWindow( curr_state );
// 		((CButton*)GetDlgItem(IDC_CHECK_TRANSFORM_COORDINATE))->EnableWindow( curr_state );
// 		((CButton*)GetDlgItem(IDC_CHECK_USE_MULTIPLE_READY_POS))->EnableWindow( curr_state );
// 		((CButton*)GetDlgItem(IDC_CHECK_USE_CONFIRMATION_BEFORE_MOVING))->EnableWindow( curr_state );

		((CButton*)GetDlgItem(IDC_CHECK_USING_LOGGING))->EnableWindow( curr_state );

// 		chkDemoMode_.EnableWindow( curr_state );

		((CButton*)GetDlgItem(IDC_BUTTON_FLOW_SENSOR_START_TIMEOUT))->EnableWindow(curr_state);
// 		((CButton*)GetDlgItem(IDC_CHECK_MACHINE_ID))->EnableWindow(curr_state);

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
// 		((CStatic*)GetDlgItem(IDC_STATIC_SELECT_M28_OPERATION))->EnableWindow(TRUE);
//		((CStatic*)GetDlgItem(IDC_STATIC_TOOL_ERROR_MSG))->EnableWindow(TRUE);
//		((CStatic*)GetDlgItem(IDC_STATIC_NCFILE_LOADING))->EnableWindow(TRUE);
// 		((CStatic*)GetDlgItem(IDC_STATIC_READY_POSITIONS))->EnableWindow(TRUE);
	}	
}

//////////////////////////////////////////////////////////////////////////

BEGIN_MESSAGE_MAP(CSetupOptionPage1, CDialogListPage)
	ON_WM_DESTROY()
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_BUTTON_PURGE_AIR_HOLD_TIME, &CSetupOptionPage1::OnBnClickedButtonPurgeAirHoldTime)
	ON_BN_CLICKED(IDC_BUTTON_AIR_PRESSURE_INTERVAL, &CSetupOptionPage1::OnBnClickedButtonAirPressureInterval)
	ON_BN_CLICKED(IDC_BUTTON_BLOCK_GRIP_INTERVAL, &CSetupOptionPage1::OnBnClickedButtonBlockGripInterval)
	ON_BN_CLICKED(IDC_BUTTON_FLOW_SENSOR_START_TIMEOUT, &CSetupOptionPage1::OnBnClickedButtonFlowSensorStartTimeout)
	ON_BN_CLICKED(IDC_BUTTON_FLOW_SENSOR_TIMEOUT, &CSetupOptionPage1::OnBnClickedButtonFlowSensorTimeout)
	ON_BN_CLICKED(IDC_CHECK_USING_BLOCK_AUTOLOADER, &CSetupOptionPage1::OnBnClickedCheckUsingBlockAutoloader)
	ON_BN_CLICKED(IDC_CHECK_USING_SPINDLE_AIR_PURGE, &CSetupOptionPage1::OnBnClickedCheckUsingSpindleAirPurge)
	ON_BN_CLICKED(IDC_CHECK_USING_DETECT_BLOCK_SENSOR, &CSetupOptionPage1::OnBnClickedCheckUsingDetectBlockSensor)
	ON_BN_CLICKED(IDC_CHECK_USING_FLOW_SENSOR, &CSetupOptionPage1::OnBnClickedCheckUsingFlowSensor)
END_MESSAGE_MAP()

// CSetupOptionPage1 메시지 처리기입니다.

BOOL CSetupOptionPage1::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE))
		return TRUE;

	return CDialogListPage::PreTranslateMessage(pMsg);
}

void CSetupOptionPage1::PreInitDialog()
{
	GetClientRect( &CUIrectSO );

	CDialogListPage::PreInitDialog();
}

BOOL CSetupOptionPage1::OnInitDialog()
{
	CDialogListPage::OnInitDialog();

	initControl(); 

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CSetupOptionPage1::OnDestroy()
{
	fntCheckBox_.DeleteObject();
	fntButton_.DeleteObject();

	CDialogListPage::OnDestroy();
}

void CSetupOptionPage1::OnPaint()
{
	CPaintDC dc(this); 

}

HBRUSH CSetupOptionPage1::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogListPage::OnCtlColor(pDC, pWnd, nCtlColor);

	pDC->SetBkMode(TRANSPARENT);

	if (nCtlColor==4) {
		hbr = (HBRUSH)brhBkgnd_;
	} else {
		int nID = pWnd->GetDlgCtrlID();
		switch (nID)
		{
		case IDC_CHECK_USING_BLOCK_AUTOLOADER:
		case IDC_CHECK_USING_AUTOLOADER_SENSOR:
		case IDC_CHECK_USING_AIR_BLOW:
		case IDC_CHECK_USING_OP_PANEL:
		case IDC_CHECK_USING_AIR_PRESSURE_LIMIT:
		case IDC_CHECK_USING_SPINDLE_AIR_PURGE:
		case IDC_BUTTON_PURGE_AIR_HOLD_TIME:
		case IDC_BUTTON_AIR_PRESSURE_INTERVAL:
		case IDC_CHECK_USING_DETECT_BLOCK_SENSOR:
		case IDC_BUTTON_BLOCK_GRIP_INTERVAL:
		case IDC_CHECK_USING_FLOW_SENSOR:
		case IDC_BUTTON_FLOW_SENSOR_START_TIMEOUT:
		case IDC_BUTTON_FLOW_SENSOR_TIMEOUT:
		case IDC_CHECK_USING_LOGGING:

		case IDC_STATIC_PURGE_AIR_HOLD_TIME:
		case IDC_STATIC_AIR_PRESSURE_INTERVAL:
		case IDC_STATIC_BLOCK_GRIP_INTERVAL:
		case IDC_STATIC_FLOW_SENSOR_TIMEOUT:
			hbr = (HBRUSH)brhBkgnd_; 
			break;
		}
	}

	return hbr;
}

//////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////

void CSetupOptionPage1::initControl()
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

	chkUsingAutoloader_.SetFont(&fntCheckBox_, TRUE);
	chkUsingAutoloaderSensor_.SetFont(&fntCheckBox_, TRUE);
	chkUsingAutoloaderAirBlow_.SetFont(&fntCheckBox_, TRUE);
	chkUsingOpPanel_.SetFont(&fntCheckBox_, TRUE);
	chkUsingAirPressureLimit_.SetFont(&fntCheckBox_, TRUE);
	chkUsingSpindleAirPurge_.SetFont(&fntCheckBox_, TRUE);
	((CStatic*)GetDlgItem(IDC_STATIC_PURGE_AIR_HOLD_TIME))->SetFont(&fntCheckBox_, TRUE);
	btnPurgeAirHoldTime_.SetFont(&fntButton_, TRUE);
	((CStatic*)GetDlgItem(IDC_STATIC_AIR_PRESSURE_INTERVAL))->SetFont(&fntCheckBox_, TRUE);
	btnAirPressureInterval_.SetFont(&fntButton_, TRUE);
	chkUsingDetectBlockSensor_.SetFont(&fntCheckBox_, TRUE);
	((CStatic*)GetDlgItem(IDC_STATIC_BLOCK_GRIP_INTERVAL))->SetFont(&fntCheckBox_, TRUE);
	btnBlockGripInterval_.SetFont(&fntButton_, TRUE);
	chkUsingFlowSensor_.SetFont(&fntCheckBox_, TRUE);
	((CStatic*)GetDlgItem(IDC_STATIC_FLOW_SENSOR_TIMEOUT))->SetFont(&fntCheckBox_, TRUE);
	btnFlowSensorStartTimeout_.SetFont(&fntButton_, TRUE);
	btnFlowSensorTimeout_.SetFont(&fntButton_, TRUE);
}

void CSetupOptionPage1::OnBnClickedButtonPurgeAirHoldTime()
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

void CSetupOptionPage1::OnBnClickedButtonAirPressureInterval()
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

void CSetupOptionPage1::OnBnClickedButtonBlockGripInterval()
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

void CSetupOptionPage1::OnBnClickedButtonFlowSensorStartTimeout()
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

void CSetupOptionPage1::OnBnClickedButtonFlowSensorTimeout()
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

//////////////////////////////////////////////////////////////////////////

void CSetupOptionPage1::Save(LPCTSTR filename)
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

	// 2. Using. External OpPanel 
	nTemp = chkUsingOpPanel_.GetCheck();
	hIniFile.SetValue( strKeyName, _T("Using_OpPanel"), (int)nTemp );
	pa::PSWConfig->GetConfigData()->bUsingOpPanel = nTemp == 0 ? FALSE : TRUE;

	// 3. Using. Air Pressure Limit 
	nTemp = chkUsingAirPressureLimit_.GetCheck();
	hIniFile.SetValue( strKeyName, _T("Using_AirPressureLimit"), (int)nTemp );
	pa::PSWConfig->GetConfigData()->bUsingAirLimitSensor = nTemp == 0 ? FALSE : TRUE;

	// 4. Using. Auto Adjust Spindle Air Blow 
	nTemp = chkUsingSpindleAirPurge_.GetCheck();
	hIniFile.SetValue( strKeyName, _T("Using_SpindleAirPurge"), (int)nTemp );
	pa::PSWConfig->GetConfigData()->bUsingSpindleAirPurge = nTemp == 0 ? FALSE : TRUE;

	// 5. Low Air Pressure Interval 
	btnAirPressureInterval_.GetWindowText( strTemp );
	nTemp = _ttoi( strTemp );
	hIniFile.SetValue( strKeyName, _T("AirPressureInterval"), (int)nTemp );
	pa::PSWConfig->GetConfigData()->nAirLimitInterval = nTemp;

	// 6. Using. Detect Block Sensor 
	nTemp = chkUsingDetectBlockSensor_.GetCheck();
	hIniFile.SetValue( strKeyName, _T("Using_DetectBlockSensor"), (int)nTemp );
	pa::PSWConfig->GetConfigData()->bUsingDetectBlock = nTemp == 0 ? FALSE : TRUE;

	// 7. Block Grip Interval 
	btnBlockGripInterval_.GetWindowText( strTemp );
	nTemp = _ttoi( strTemp );
	hIniFile.SetValue( strKeyName, _T("BlockGripInterval"), (int)nTemp );
	pa::PSWConfig->GetConfigData()->nDelayGripBlock = nTemp;

	// 8. Using. Flow Sensor 
	nTemp = chkUsingFlowSensor_.GetCheck();
	hIniFile.SetValue( strKeyName, _T("Using_FlwoSensor"), (int)nTemp );
	pa::PSWConfig->GetConfigData()->bUsingFlowSensor = nTemp == 0 ? FALSE : TRUE;

	// 9. Flow Sensor Timeout 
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

	// 1. Using. AutoLoader 
	strKeyName.Format( _T("AutoLoader") );
	nTemp = chkUsingAutoloader_.GetCheck();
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

	hIniFile.Close();
}

void CSetupOptionPage1::Load(LPCTSTR filename)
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

	// 2. Using. External OpPanel 
	hIniFile.GetValue( strKeyName, _T("Using_OpPanel"), (int*)&nTemp );
	chkUsingOpPanel_.SetCheck( nTemp );
	pa::PSWConfig->GetConfigData()->bUsingOpPanel = nTemp==0 ? FALSE : TRUE;

	// 3. Using. Air Pressure Limit 
	hIniFile.GetValue( strKeyName, _T("Using_AirPressureLimit"), (int*)&nTemp );
	chkUsingAirPressureLimit_.SetCheck( nTemp );
	pa::PSWConfig->GetConfigData()->bUsingAirLimitSensor = nTemp==0 ? FALSE : TRUE;

	// 4. Using. Auto Adjust Spindle Air Blow 
	hIniFile.GetValue( strKeyName, _T("Using_SpindleAirPurge"), (int*)&nTemp );
	chkUsingSpindleAirPurge_.SetCheck( nTemp );
	pa::PSWConfig->GetConfigData()->bUsingSpindleAirPurge = nTemp==0 ? FALSE : TRUE;

	// 5. Low Air Pressure Interval 
	hIniFile.GetValue( strKeyName, _T("AirPressureInterval"), (int*)&nTemp );
	strTemp.Format( _T("%d"), nTemp );
	btnAirPressureInterval_.SetWindowText( strTemp );
	pa::PSWConfig->GetConfigData()->nAirLimitInterval = nTemp;

	// 6. Using. Detect Block Sensor 
	hIniFile.GetValue( strKeyName, _T("Using_DetectBlockSensor"), (int*)&nTemp );
	chkUsingDetectBlockSensor_.SetCheck( nTemp );
	pa::PSWConfig->GetConfigData()->bUsingDetectBlock = nTemp==0 ? FALSE : TRUE;

	// 7. Block Grip Interval 
	hIniFile.GetValue( strKeyName, _T("BlockGripInterval"), (int*)&nTemp );
	strTemp.Format( _T("%d"), nTemp );
	btnBlockGripInterval_.SetWindowText( strTemp );
	pa::PSWConfig->GetConfigData()->nDelayGripBlock = nTemp;

	// 8. Using. Flow Sensor 
	hIniFile.GetValue( strKeyName, _T("Using_FlwoSensor"), (int*)&nTemp );
	chkUsingFlowSensor_.SetCheck( nTemp );
	pa::PSWConfig->GetConfigData()->bUsingFlowSensor = nTemp==0 ? FALSE : TRUE;

	// 9. Flow Sensor Timeout 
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

	//////////////////////////////////////////////////////////////////////////
	// 1. Using. Autoloader 
	strKeyName.Format( _T("AutoLoader") );
	hIniFile.GetValue( strKeyName, _T("Using_AutoLoader"), (int*)&nTemp );
	chkUsingAutoloader_.SetCheck( nTemp );
	pa::PAutoLoader->SetUsingAutoLoader(nTemp);

	hIniFile.GetValue(strKeyName, _T("Using_AutoloaderSensor"), (int*)&nTemp);
	chkUsingAutoloaderSensor_.SetCheck(nTemp);
	pa::PSWConfig->GetConfigData()->bUsingAutoloaderSensor = (nTemp == 0) ? FALSE : TRUE;

	hIniFile.GetValue(strKeyName, _T("Using_AutoloaderAirBlow"), (int*)&nTemp);
	chkUsingAutoloaderAirBlow_.SetCheck(nTemp);
	pa::PSWConfig->GetConfigData()->bUsingAutoloaderAirBlow = (nTemp == 0) ? FALSE : TRUE;

	//
	hIniFile.Close();

	updateState();
}


void CSetupOptionPage1::OnBnClickedCheckUsingBlockAutoloader()
{
	BOOL b = chkUsingAutoloader_.GetCheck();

	if( b ) 
	{
		UpdateData(TRUE);

		// AutoLoader 사용 
		//chkUsingDetectBlockSensor_.EnableWindow(TRUE);
		//chkUsingAutoloaderSensor_.EnableWindow(TRUE);
		//chkUsingDetectBlockSensor_.SetCheck( TRUE );
		//chkUsingAutoloaderSensor_.SetCheck(TRUE);

		chkUsingAutoloaderSensor_.EnableWindow(TRUE);
		chkUsingAutoloaderAirBlow_.EnableWindow(TRUE);
		chkUsingAutoloaderSensor_.SetCheck(TRUE);
		chkUsingAutoloaderAirBlow_.SetCheck(TRUE);


// 		// Air Blow는 WET Type일때만 선택, DRY일 경우 FALSE 
// 		if (nSelectOperationM28_ == 0) 
// 		{
// 			chkUsingAutoloaderAirBlow_.SetCheck(TRUE);
// 		} 
// 		else 
// 		{
// 			chkUsingAutoloaderAirBlow_.SetCheck(FALSE);
// 		}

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
			chkUsingAutoloader_.SetCheck( FALSE );
			chkUsingAutoloaderSensor_.SetCheck(FALSE);
			chkUsingAutoloaderAirBlow_.SetCheck(FALSE);
			break;
		}
	}
	else 
	{
// 		chkUsingDetectBlockSensor_.EnableWindow(FALSE);
// 		chkUsingAutoloaderSensor_.EnableWindow(FALSE);
// 		// chkUsingDetectBlockSensor_.SetCheck( FALSE );
// 		chkUsingAutoloaderSensor_.SetCheck(FALSE);
// 		chkUsingAutoloaderAirBlow_.SetCheck(FALSE);
		chkUsingAutoloaderSensor_.EnableWindow(FALSE);
		chkUsingAutoloaderAirBlow_.EnableWindow(FALSE);
		chkUsingAutoloaderSensor_.SetCheck(FALSE);
		chkUsingAutoloaderAirBlow_.SetCheck(FALSE);
	}

	UpdateData( FALSE );
}

void CSetupOptionPage1::OnBnClickedCheckUsingSpindleAirPurge()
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

void CSetupOptionPage1::OnBnClickedCheckUsingDetectBlockSensor()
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

void CSetupOptionPage1::OnBnClickedCheckUsingFlowSensor()
{

}
