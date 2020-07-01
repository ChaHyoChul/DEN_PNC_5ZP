// SetupSystemDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "SetupSystemDlg.h"
#include "MsgDlg.h"
#include "MsgDlgThread.h"
#include "FileCopyDlg.h"

//////////////////////////////////////////////////////////////////////////
// CSetupSystemDlg 대화 상자입니다.
//////////////////////////////////////////////////////////////////////////

IMPLEMENT_DYNCREATE(CSetupSystemDlg, CDialogListPage)

//////////////////////////////////////////////////////////////////////////

CSetupSystemDlg::CSetupSystemDlg(CWnd* pParent /*=NULL*/)
	: CDialogListPage(CSetupSystemDlg::IDD, pParent)
{
	pResourcePath_ = RESOURCE_2_PATH;
}

CSetupSystemDlg::~CSetupSystemDlg()
{

}

void CSetupSystemDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogListPage::DoDataExchange(pDX);
}

void CSetupSystemDlg::StartPageWork()
{
	SetTimer( 1, 1000, NULL );

	PPNC_IPC_CLIENT->UploadIPAddress();

// 	pa::SModelInfo2::EN_PA_CTRL_TYPE hPaCtrlType = pa::MODEL_INFO.GetPaCtrlType();
// 	switch( hPaCtrlType )
// 	{
// 	case pa::SModelInfo2::PA_CTRL_TYPE_2410:
// 		((CButton*)GetDlgItem(IDC_BUTTON_SET_HOME_OFFSET))->ShowWindow( SW_HIDE );		
// 		((CButton*)GetDlgItem(IDC_BUTTON_SET_HOME_OFFSET_AB))->ShowWindow( SW_HIDE );
// 		break;
// 	case pa::SModelInfo2::PA_CTRL_TYPE_1600:
// 		((CButton*)GetDlgItem(IDC_BUTTON_SET_HOME_OFFSET))->ShowWindow( SW_SHOW );		
// 		((CButton*)GetDlgItem(IDC_BUTTON_SET_HOME_OFFSET_AB))->ShowWindow( SW_SHOW );
// 		break;
// 	case 6:	// 5M
// 	default:
// 		((CButton*)GetDlgItem(IDC_BUTTON_SET_HOME_OFFSET))->ShowWindow( SW_HIDE );		
// 		((CButton*)GetDlgItem(IDC_BUTTON_SET_HOME_OFFSET_AB))->ShowWindow( SW_HIDE );
// 		break;
// 	}
// 	//////////////////////////////////////////////////////////////////////////
// 
// 	//////////////////////////////////////////////////////////////////////////
// 	// User Level에 따른 버튼 상태 변경 
// 	if( pa::GET_CURRENT_USERMODE() == pa::USER_MODE_USR )
// 	{
// 		((CButton*)GetDlgItem(IDC_BUTTON_SOFT_LIMIT))->EnableWindow( FALSE );
// 		((CButton*)GetDlgItem(IDC_BUTTON_SPINDLE_INFO))->EnableWindow( FALSE );
// 		((CButton*)GetDlgItem(IDC_BUTTON_RUN_TIME_INFO))->EnableWindow( FALSE );
// 		((CButton*)GetDlgItem(IDC_BUTTON_SET_HOME_OFFSET))->EnableWindow( FALSE );
// 		((CButton*)GetDlgItem(IDC_BUTTON_SET_HOME_OFFSET_AB))->EnableWindow( FALSE );
// 		((CButton*)GetDlgItem(IDC_BUTTON_UPGRADE))->EnableWindow( FALSE );
// 		((CButton*)GetDlgItem(IDC_BUTTON_ATC_TEST))->EnableWindow( FALSE );
// 		((CButton*)GetDlgItem(IDC_BUTTON_CHANGE_IP))->EnableWindow( FALSE );
// 	}
// 	else if( pa::GET_CURRENT_USERMODE() == pa::USER_MODE_MGR )
// 	{
// 		((CButton*)GetDlgItem(IDC_BUTTON_SOFT_LIMIT))->EnableWindow( FALSE );
// 		((CButton*)GetDlgItem(IDC_BUTTON_SPINDLE_INFO))->EnableWindow( FALSE );
// 		((CButton*)GetDlgItem(IDC_BUTTON_RUN_TIME_INFO))->EnableWindow( FALSE );
// 		((CButton*)GetDlgItem(IDC_BUTTON_SET_HOME_OFFSET))->EnableWindow( FALSE );
// 		((CButton*)GetDlgItem(IDC_BUTTON_SET_HOME_OFFSET_AB))->EnableWindow( FALSE );
// 		((CButton*)GetDlgItem(IDC_BUTTON_UPGRADE))->EnableWindow( TRUE );
// 		((CButton*)GetDlgItem(IDC_BUTTON_ATC_TEST))->EnableWindow( FALSE );
// 		((CButton*)GetDlgItem(IDC_BUTTON_CHANGE_IP))->EnableWindow( FALSE );
// 	}
// 	else if( pa::GET_CURRENT_USERMODE() == pa::USER_MODE_RND )
// 	{
// 		((CButton*)GetDlgItem(IDC_BUTTON_SOFT_LIMIT))->EnableWindow( TRUE );
// 		((CButton*)GetDlgItem(IDC_BUTTON_SPINDLE_INFO))->EnableWindow( TRUE );
// 		((CButton*)GetDlgItem(IDC_BUTTON_RUN_TIME_INFO))->EnableWindow( TRUE );
// 		((CButton*)GetDlgItem(IDC_BUTTON_SET_HOME_OFFSET))->EnableWindow( TRUE );
// 		((CButton*)GetDlgItem(IDC_BUTTON_SET_HOME_OFFSET_AB))->EnableWindow( TRUE );
// 		((CButton*)GetDlgItem(IDC_BUTTON_UPGRADE))->EnableWindow( TRUE );
// 		((CButton*)GetDlgItem(IDC_BUTTON_ATC_TEST))->EnableWindow( TRUE );
// 		((CButton*)GetDlgItem(IDC_BUTTON_CHANGE_IP))->EnableWindow( TRUE );
// 	}
// 	//////////////////////////////////////////////////////////////////////////

	//////////////////////////////////////////////////////////////////////////
	// User Level에 따른 버튼 상태 변경 
	if( pa::GET_CURRENT_USERMODE() == pa::USER_MODE_USR )
	{
		((CButton*)GetDlgItem(IDC_BUTTON_SOFT_LIMIT))->ShowWindow( FALSE );
		((CButton*)GetDlgItem(IDC_BUTTON_SPINDLE_INFO))->ShowWindow( TRUE );
		((CButton*)GetDlgItem(IDC_BUTTON_RUN_TIME_INFO))->ShowWindow( TRUE );
		//((CButton*)GetDlgItem(IDC_BUTTON_UPGRADE))->ShowWindow( FALSE );
		((CButton*)GetDlgItem(IDC_BUTTON_ATC_TEST))->ShowWindow( FALSE );
		((CButton*)GetDlgItem(IDC_BUTTON_CHANGE_IP))->ShowWindow( FALSE );
	}
	else if( pa::GET_CURRENT_USERMODE() == pa::USER_MODE_MGR )
	{
		((CButton*)GetDlgItem(IDC_BUTTON_SOFT_LIMIT))->ShowWindow( TRUE );
		((CButton*)GetDlgItem(IDC_BUTTON_SPINDLE_INFO))->ShowWindow( TRUE );
		((CButton*)GetDlgItem(IDC_BUTTON_RUN_TIME_INFO))->ShowWindow( TRUE );
		//((CButton*)GetDlgItem(IDC_BUTTON_UPGRADE))->ShowWindow( TRUE );
		((CButton*)GetDlgItem(IDC_BUTTON_ATC_TEST))->ShowWindow( FALSE );
		((CButton*)GetDlgItem(IDC_BUTTON_CHANGE_IP))->ShowWindow( TRUE );
	}
	else if( pa::GET_CURRENT_USERMODE() == pa::USER_MODE_RND )
	{
		((CButton*)GetDlgItem(IDC_BUTTON_SOFT_LIMIT))->ShowWindow( TRUE );
		((CButton*)GetDlgItem(IDC_BUTTON_SPINDLE_INFO))->ShowWindow( TRUE );
		((CButton*)GetDlgItem(IDC_BUTTON_RUN_TIME_INFO))->ShowWindow( TRUE );
		//((CButton*)GetDlgItem(IDC_BUTTON_UPGRADE))->ShowWindow( TRUE );
		((CButton*)GetDlgItem(IDC_BUTTON_ATC_TEST))->ShowWindow( TRUE );
		((CButton*)GetDlgItem(IDC_BUTTON_CHANGE_IP))->ShowWindow( TRUE );
	}
	// 5Zc는 upgrade를 사용하지 않음 
	((CButton*)GetDlgItem(IDC_BUTTON_UPGRADE))->ShowWindow(FALSE);
	//////////////////////////////////////////////////////////////////////////

	pa::SModelInfo2::EN_PA_CTRL_TYPE hPaCtrlType = pa::MODEL_INFO.GetPaCtrlType();
	switch( hPaCtrlType )
	{
	case pa::SModelInfo2::PA_CTRL_TYPE_2410:
		((CButton*)GetDlgItem(IDC_BUTTON_SET_HOME_OFFSET))->ShowWindow( SW_HIDE );		
		((CButton*)GetDlgItem(IDC_BUTTON_SET_HOME_OFFSET_AB))->ShowWindow( SW_HIDE );
		break;
	case pa::SModelInfo2::PA_CTRL_TYPE_1600:
		if (pa::GET_CURRENT_USERMODE() == pa::USER_MODE_RND)
		{
			((CButton*)GetDlgItem(IDC_BUTTON_SET_HOME_OFFSET))->ShowWindow( SW_SHOW );		
			((CButton*)GetDlgItem(IDC_BUTTON_SET_HOME_OFFSET_AB))->ShowWindow( SW_SHOW );
		}

		else
		{
			((CButton*)GetDlgItem(IDC_BUTTON_SET_HOME_OFFSET))->ShowWindow( SW_HIDE );		
			((CButton*)GetDlgItem(IDC_BUTTON_SET_HOME_OFFSET_AB))->ShowWindow( SW_HIDE );
		}
		break;
	case 6:	// 5M
	default:
		((CButton*)GetDlgItem(IDC_BUTTON_SET_HOME_OFFSET))->ShowWindow( SW_HIDE );		
		((CButton*)GetDlgItem(IDC_BUTTON_SET_HOME_OFFSET_AB))->ShowWindow( SW_HIDE );
		break;
	}

	display_program_version();
}

void CSetupSystemDlg::StopPageWork()
{
	KillTimer( 1 );
}

//////////////////////////////////////////////////////////////////////////

BEGIN_MESSAGE_MAP(CSetupSystemDlg, CDialogListPage)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BUTTON_CLOSE, &CSetupSystemDlg::OnBnClickedButtonClose)
	ON_WM_CTLCOLOR()
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BUTTON_SOFT_LIMIT, &CSetupSystemDlg::OnBnClickedButtonSoftLimit)
	ON_WM_SHOWWINDOW()
	ON_BN_CLICKED(IDC_BUTTON_SPINDLE_INFO, &CSetupSystemDlg::OnBnClickedButtonSpindleInfo)
	ON_BN_CLICKED(IDC_BUTTON_UPGRADE, &CSetupSystemDlg::OnBnClickedButtonUpgrade)
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_BUTTON_SET_HOME_OFFSET, &CSetupSystemDlg::OnBnClickedButtonSetHomeOffset)
	ON_BN_CLICKED(IDC_BUTTON_SET_HOME_OFFSET_AB, &CSetupSystemDlg::OnBnClickedButtonSetHomeOffsetAb)
	ON_BN_CLICKED(IDC_BUTTON_RUN_TIME_INFO, &CSetupSystemDlg::OnBnClickedButtonRunTimeInfo)
	ON_BN_CLICKED(IDC_BUTTON_CHANGE_IP, &CSetupSystemDlg::OnBnClickedButtonChangeIp)
	ON_BN_CLICKED(IDC_BUTTON_ATC_TEST, &CSetupSystemDlg::OnBnClickedButtonAtcTest)
END_MESSAGE_MAP()

//////////////////////////////////////////////////////////////////////////
// CSetupSystemDlg 메시지 처리기입니다.
//////////////////////////////////////////////////////////////////////////

BOOL CSetupSystemDlg::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE))
		return TRUE;

	if (pMsg->message == WM_LBUTTONUP)
	{
		if (pMsg->hwnd == GetDlgItem(IDC_BUTTON_CLOSE)->GetSafeHwnd())
		{
			OnBnClickedButtonClose();
		}

		else if (pMsg->hwnd == GetDlgItem(IDC_BUTTON_SOFT_LIMIT)->GetSafeHwnd())
		{
			OnBnClickedButtonSoftLimit();
		}

		else if (pMsg->hwnd == GetDlgItem(IDC_BUTTON_SPINDLE_INFO)->GetSafeHwnd())
		{
			OnBnClickedButtonSpindleInfo();
		}

		else if (pMsg->hwnd == GetDlgItem(IDC_BUTTON_UPGRADE)->GetSafeHwnd())
		{
			OnBnClickedButtonUpgrade();
		}

		else if (pMsg->hwnd == GetDlgItem(IDC_BUTTON_SET_HOME_OFFSET)->GetSafeHwnd())
		{
			OnBnClickedButtonSetHomeOffset();
		}

		else if (pMsg->hwnd == GetDlgItem(IDC_BUTTON_SET_HOME_OFFSET_AB)->GetSafeHwnd())
		{
			OnBnClickedButtonSetHomeOffsetAb();
		}

		else if (pMsg->hwnd == GetDlgItem(IDC_BUTTON_RUN_TIME_INFO)->GetSafeHwnd())
		{
			OnBnClickedButtonRunTimeInfo();
		}

		else if (pMsg->hwnd == GetDlgItem(IDC_BUTTON_CHANGE_IP)->GetSafeHwnd())
		{
			OnBnClickedButtonChangeIp();
		}

		else if (pMsg->hwnd == GetDlgItem(IDC_BUTTON_ATC_TEST)->GetSafeHwnd())
		{
			OnBnClickedButtonAtcTest();
		}
	}


	return CDialogListPage::PreTranslateMessage(pMsg);
}

BOOL CSetupSystemDlg::OnInitDialog()
{
	CDialogListPage::OnInitDialog();

	//////////////////////////////////////////////////////////////////////////
	brhBackButton_.CreateSolidBrush( pa::CLR_BUTTON_BACK );
	brhStaticBg_.CreateSolidBrush( RGB(190, 190, 190) );

	//////////////////////////////////////////////////////////////////////////
	fntMenuButton_.CreateFont(
		22, 0, 
		0, 0, FW_BOLD,
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") ); //_T("Courier New") ); //_T("MS Sans Serif") );

	((CButton*)GetDlgItem(IDC_BUTTON_CLOSE))->SetFont( &fntMenuButton_, TRUE );

	CRect recbutton;
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_CLOSE), this, &recbutton, &CUIrectSS);

	//////////////////////////////////////////////////////////////////////////
	fntButton_.CreateFont(
		25, 0, 
		0, 0, FW_BOLD,
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") ); //_T("Courier New") ); //_T("MS Sans Serif") );

	fntStatic_.CreateFont(
		20, 0, 
		0, 0, FW_NORMAL,
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") ); //_T("Courier New") ); //_T("MS Sans Serif") );

	((CButton*)GetDlgItem(IDC_BUTTON_SOFT_LIMIT))->SetFont( &fntButton_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_SPINDLE_INFO))->SetFont( &fntButton_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_RUN_TIME_INFO))->SetFont( &fntButton_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_UPGRADE))->SetFont( &fntButton_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_SET_HOME_OFFSET))->SetFont( &fntButton_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_SET_HOME_OFFSET_AB))->SetFont( &fntButton_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_ATC_TEST))->SetFont( &fntButton_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_CHANGE_IP))->SetFont( &fntButton_, TRUE );

	((CStatic*)GetDlgItem(IDC_STATIC_EPNCUI_VER))->SetFont( &fntStatic_, TRUE );
	((CStatic*)GetDlgItem(IDC_STATIC_IP_ADDRESS))->SetFont( &fntStatic_, TRUE );
	((CStatic*)GetDlgItem(IDC_STATIC_IO_MAP_VERSION))->SetFont( &fntStatic_, TRUE );
	((CStatic*)GetDlgItem(IDC_STATIC_PA_CONTROLLER_VER))->SetFont( &fntStatic_, TRUE );
	((CStatic*)GetDlgItem(IDC_STATIC_PA_CONTROLLER_DATE))->SetFont( &fntStatic_, TRUE );

	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_SOFT_LIMIT), this, &recbutton, &CUIrectSS);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_SPINDLE_INFO), this, &recbutton, &CUIrectSS);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_RUN_TIME_INFO), this, &recbutton, &CUIrectSS);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_UPGRADE), this, &recbutton, &CUIrectSS);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_SET_HOME_OFFSET), this, &recbutton, &CUIrectSS);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_SET_HOME_OFFSET_AB), this, &recbutton, &CUIrectSS);
	// hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_ATC_TEST), this, &recbutton, &CUIrectSS);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_CHANGE_IP), this, &recbutton, &CUIrectSS);

	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON1), this, &recbutton, &CUIrectSS);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON5), this, &recbutton, &CUIrectSS);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON7), this, &recbutton, &CUIrectSS);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON14), this, &recbutton, &CUIrectSS);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON15), this, &recbutton, &CUIrectSS);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON18), this, &recbutton, &CUIrectSS);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON21), this, &recbutton, &CUIrectSS);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON22), this, &recbutton, &CUIrectSS);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON25), this, &recbutton, &CUIrectSS);

	hcutil::reposstatic( (CStatic*)GetDlgItem(IDC_STATIC_EPNCUI_VER), this, &recbutton, &CUIrectSS);
	hcutil::reposstatic( (CStatic*)GetDlgItem(IDC_STATIC_IP_ADDRESS), this, &recbutton, &CUIrectSS);
	hcutil::reposstatic( (CStatic*)GetDlgItem(IDC_STATIC_IO_MAP_VERSION), this, &recbutton, &CUIrectSS);
	hcutil::reposstatic( (CStatic*)GetDlgItem(IDC_STATIC_PA_CONTROLLER_VER), this, &recbutton, &CUIrectSS);
	hcutil::reposstatic( (CStatic*)GetDlgItem(IDC_STATIC_PA_CONTROLLER_DATE), this, &recbutton, &CUIrectSS);

	//////////////////////////////////////////////////////////////////////////

	((CButton*)GetDlgItem(IDC_BUTTON_UPGRADE))->ShowWindow(SW_HIDE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CSetupSystemDlg::OnDestroy()
{
	brhBackButton_.DeleteObject();
	brhStaticBg_.DeleteObject();

	fntMenuButton_.DeleteObject();

	fntButton_.DeleteObject();

	if( pCanvasCE_ ) {
		delete pCanvasCE_;
		pCanvasCE_ = NULL;
	}

	CDialogListPage::OnDestroy();
}

//void CSetupSystemDlg::OnBnClickedButtonEmoReset()
//{
//	if( pa::PPAStatus->GetRunMode() == pa::RUNMODE_ERROR ) {
//		//////////////////////////////////////////////////////////////////////////
//		// log
//		writeLog( _T("reset button click") );
//		//////////////////////////////////////////////////////////////////////////
//		// Reset
//		PPNC_IPC_CLIENT->ErrorReset();
//	} else {
//		//////////////////////////////////////////////////////////////////////////
//		// log
//		writeLog( _T("emo button click") );
//		//////////////////////////////////////////////////////////////////////////
//		// EMO
//		PPNC_IPC_CLIENT->Emergency();
//	}
//}

void CSetupSystemDlg::OnBnClickedButtonClose()
{
	//////////////////////////////////////////////////////////////////////////
	// log
	writeLog( _T("back button click") );
	//////////////////////////////////////////////////////////////////////////
	ASSERT( pParentWnd_ );
	pParentWnd_->PostMessage( WM_SETUP, (WPARAM)SETUP_BACK, (LPARAM)0 );
}

void CSetupSystemDlg::writeLog( LPCTSTR log_msg )
{
	//////////////////////////////////////////////////////////////////////////
	// log 
	WriteLog( CLog::TYPE_OPER, 6, log_msg );
	//////////////////////////////////////////////////////////////////////////
}

HBRUSH CSetupSystemDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogListPage::OnCtlColor(pDC, pWnd, nCtlColor);

	if( nCtlColor == 4 ) {
		hbr = hbr;
	}
	else {
		UINT nCtrlID = pWnd->GetDlgCtrlID();
		switch( nCtrlID )
		{
		case IDC_BUTTON_CLOSE:
			return (HBRUSH)brhBackButton_;
			break;

		case IDC_STATIC_EPNCUI_VER:
		case IDC_STATIC_PA_CONTROLLER_VER:
		case IDC_STATIC_PA_CONTROLLER_DATE:
		case IDC_STATIC_IP_ADDRESS:
		case IDC_STATIC_IO_MAP_VERSION:
		case IDC_BUTTON_SET_HOME_OFFSET:
		case IDC_BUTTON_SET_HOME_OFFSET_AB:
			pDC->SetBkMode( TRANSPARENT );
			pDC->SetTextColor( RGB(0, 0, 0) );
			return (HBRUSH)brhStaticBg_;
			break;
		}
	}

	return hbr;
}

void CSetupSystemDlg::OnTimer(UINT_PTR nIDEvent)
{
	if( nIDEvent == 1 ) 
	{
		KillTimer( 1 );

		updateButtonState();

		if( IsWindowVisible() ) {
			SetTimer( 1, 200, NULL );
		}
	}

	CDialogListPage::OnTimer(nIDEvent);
}

void CSetupSystemDlg::updateButtonState()
{

}

void CSetupSystemDlg::display_program_version()
{
	CString strTemp;

	strTemp.Format( _T("PNC Version : %s"), pa::PPAStatus->GetThreadState()->szUIProgVersion );
	((CStatic *)GetDlgItem( IDC_STATIC_EPNCUI_VER ))->SetWindowText( strTemp );

	strTemp.Format( _T("PA Controller Version : %s"), pa::PPAStatus->GetThreadState()->szPAControllerVersion );
	((CStatic *)GetDlgItem( IDC_STATIC_PA_CONTROLLER_VER ))->SetWindowText( strTemp );

	strTemp.Format( _T("Ip Address : %s"),  pa::PPAStatus->GetThreadState()->szIpAddress );
	((CStatic *)GetDlgItem( IDC_STATIC_IP_ADDRESS ))->SetWindowText( strTemp );

	strTemp.Format(_T("PA Controller Date : %d-%d-%d"), 
		pa::PPAStatus->GetThreadState()->nPAYear, 
		pa::PPAStatus->GetThreadState()->nPAMonth, 
		pa::PPAStatus->GetThreadState()->nPADay);
	((CStatic *)GetDlgItem(IDC_STATIC_PA_CONTROLLER_DATE))->SetWindowText(strTemp);

#ifdef _PA_G2400_
	strTemp.Format( _T("I/O Map Version : PA_G2400") );
#endif 
#ifdef _PA_G1600_
	strTemp.Format( _T("I/O Map Version : PA_G1600") );
#endif 
	((CStatic *)GetDlgItem( IDC_STATIC_IO_MAP_VERSION ))->SetWindowText( strTemp );
}

void CSetupSystemDlg::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogListPage::OnShowWindow(bShow, nStatus);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if( bShow ) {
		PPNC_IPC_CLIENT->UploadIPAddress();
		display_program_version();
	}
}

// Soft-Limt 설정 다이얼로그를 띄운다 
#include "SetupSystemSoftLimitDlg.h"
void CSetupSystemDlg::OnBnClickedButtonSoftLimit()
{
	CSetupSystemSoftLimitDlg dlg;
	dlg.DoModal();
}

// SpindleInfo 다이얼로그를 띄운다 
#include "SetupSystemToolInfoDlg.h"
void CSetupSystemDlg::OnBnClickedButtonSpindleInfo()
{
	CSetupSystemToolInfoDlg dlg;
	dlg.DoModal();
}

// USB의 EPnc_Upgrade 폴더에 upgrade.ini 파일을 확인
//	필요한 파일이 다 있는지 확인 한 후, 
//	SD Memory의 Upgrade 폴더에 복사 한다 
// 다시 식작할때, 
//	Startup 프로그래에서 업그레이드 파일이 있는지 확인 한 후 있으면 복사 하고
//	파일을 모두 삭제 한다
// 2016.12.15 
//	장비 ID번호를 사용해서 enpc_upgrade_modelname 폴더를 찾도록 수정한다 
void CSetupSystemDlg::OnBnClickedButtonUpgrade()
{
	//////////////////////////////////////////////////////////////////////////
	// 	CString strFilePath( _T("/하드 디스크/epnc_upgrade/") );
	// 2016.12.15 추가/수정 
//	CString strModelName = pa::PSWConfig->GetConfigData()->szModelName;
//	TCHAR	*pModelName = pa::PSWConfig->GetConfigData()->szModelName + 5;	// remove "MAXX "
	TCHAR	*pModelName = pa::MODEL_INFO.GetModelName() + 5;		// remove "MAXX "
// 	CString strFilePath( _T("/하드 디스크/epnc_upgrade_") );
// 	strFilePath += strModelName + CString( _T("/") );
	CString	strFilePath;
	strFilePath.Format( _T("/하드 디스크/epnc_upgrade_%s/"), pModelName );
	//////////////////////////////////////////////////////////////////////////

	CString strIniFilePath = strFilePath + CString( _T("upgrade.ini") );
	CString strMsg;
	BOOL	bError = FALSE;

	//////////////////////////////////////////////////////////////////////////
	// 1. ini 파일이 있는지 확인한다 
	if( !hcutil::IsExistFile( strIniFilePath ) ) {
		strMsg.Format( _T("Not found upgrade.ini file") );
		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
		CMsgDlgThread::GetInstance()->Wait();
		return ;
	}

	//////////////////////////////////////////////////////////////////////////
	// 2. ini 파일에 등장하는, 업그이드 파일이 있는지 확인한다 
	CCEIniFile	hIniFile;
	CString		strKeyName, strValueName;
	CString		strTemp;
	int			nNumFile;

	CString strCopyingFiles[100];
	int		nNumCopyingFiles = 0;

	hIniFile.Open( strIniFilePath );
	
	strKeyName.Format( _T("copy") );
	hIniFile.GetValue( strKeyName, _T("num"), (int*)&nNumFile );

	strCopyingFiles[0].Format( _T("upgrade.ini") );

	for( int i = 0; i<nNumFile; i++ )
	{
		strValueName.Format( _T("file_%d_src"), i+1 );
		hIniFile.GetValue( strKeyName, strValueName, (CString*)&strTemp );
		strCopyingFiles[i+1] = strTemp;

		// 파일이 있는지 확인. 하나라도 없으면 에러. 
		strTemp = strFilePath + strTemp;
		if( !hcutil::IsExistFile( strTemp ) ) {
			bError = TRUE;
			break;
		}
	}
	if( bError ) {
		strMsg.Format( _T("Upgrade file not found.\r\n(") );
		strMsg += strTemp;
		strMsg += CString( _T(")") );
		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
		CMsgDlgThread::GetInstance()->Wait();
		hIniFile.Close();
		return ;
	}

	//////////////////////////////////////////////////////////////////////////
	// 3, 파일을 복사할지 여부를 확인한다 
	strMsg.Format( _T("Do you want to upgrade program ?") );
	CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_OKCANCEL, CMsgDlg::ICON_QUEST, strMsg );
	CMsgDlg::EN_RET hRet = CMsgDlgThread::GetInstance()->Wait();
	if( hRet == CMsgDlg::RET_CANCEL ) {
		hIniFile.Close();
		return;
	}

	//////////////////////////////////////////////////////////////////////////
	// 4. SD에 Upgrade 폴더가 없을 경우, 폴더를 만든다 
	CString strDestFolder( UPGRADE_PATH );
	if( !hcutil::IsExistDir( strDestFolder ) ) {
		CreateDirectory( strDestFolder, NULL );
		Sleep( 500 ); // 500msec 대기 
		if( !hcutil::IsExistDir( strDestFolder ) ) {
			// 에러 
			strMsg.Format( _T("Fail to create upgrade folder at SD Card") );
			CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
			CMsgDlgThread::GetInstance()->Wait();
			hIniFile.Close();
			return ;
		}
	}

	//////////////////////////////////////////////////////////////////////////
	// 5. 파일을 Upgrade 폴더에 복사 한다 
	CFileCopyDlg dlg;

	nNumCopyingFiles = nNumFile + 1;	// upgrade.ini 파일 포함 

	dlg.SetSrcFileName(strCopyingFiles, nNumCopyingFiles );
	dlg.SetSrcPath( strFilePath );
	dlg.SetDstPath( strDestFolder );
	dlg.DoModal();

	hIniFile.Close();
}

#include "SetupSystemMultiOriginDlg.h"
//void CSetupSystemDlg::OnBnClickedButtonMultiOrigin()
//{
//	CSetupSystemMultiOriginDlg dlg;
//	dlg.DoModal();
//}

void CSetupSystemDlg::PreInitDialog()
{
	CString strImageFilePath;
	CDC*	pDC = GetDC();
	CRect	rcWnd;
	GetClientRect( &CUIrectSS );
	MoveWindow(0,0,1279,648);

	//////////////////////////////////////////////////////////////////////////
	strImageFilePath.Format( _T("%s\\Background_setup.bmp"), pResourcePath_ );

	GetClientRect( &rcWnd );

	pCanvasCE_ = new hcutil::CCanvasCE();
	ASSERT(pCanvasCE_ );
	pCanvasCE_->Create( this, pDC->GetSafeHdc(), rcWnd.Width(), rcWnd.Height(), RGB(1, 1, 0) );
	pCanvasCE_->GetCanvasCELayerMgr()->Add( FALSE, RGB(0, 0, 0) );
	pCanvasCE_->GetCanvasCELayerMgr()->Add( TRUE, RGB(255, 0, 255) );

	pCanvasCE_->GetCanvasCELayerMgr()->Get( 0 )->FillSolidRect( rcWnd, RGB(190, 190, 190) );
	pCanvasCE_->GetCanvasCELayerMgr()->Get( 1 )->LoadImageFormFile( strImageFilePath, CPoint(0, 0), CPoint(rcWnd.Width(), rcWnd.Height()) );
	//////////////////////////////////////////////////////////////////////////

	ReleaseDC( pDC );
	pDC = NULL;

	CDialogListPage::PreInitDialog();
}

void CSetupSystemDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting

	if( pCanvasCE_ ) {
		pCanvasCE_->Draw( dc.m_hDC, dc.m_ps.rcPaint );
	}
}

// 2017.08.31. 원점재설정 기능 추가 
#include "ResetOriginDlg.h"
void CSetupSystemDlg::OnBnClickedButtonSetHomeOffset()
{
// 	CString strMsg;
// 
// 	strMsg.Format( _T("do you want to set home offset ?") );
// 	CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_OKCANCEL, CMsgDlg::ICON_INFO, strMsg );
// 	CMsgDlg::EN_RET hRet = CMsgDlgThread::GetInstance()->Wait();
// 
// 	if( hRet == CMsgDlg::RET_OK )
// 	{
// 		// 명령 전송 
// 		PPNC_IPC_CLIENT->SetHomeOffset();
// 	}

	CString strMsg;

	strMsg.Format( _T("checking softlimit data...") );
	CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_WAIT, CMsgDlg::ICON_INFO, strMsg );

	//////////////////////////////////////////////////////////////////////////
	// softlimit 데이터를 업로드 해 놓는다 
	// 이 후 이 데이터를 사용한다 (축별로 비교) 
	DWORD	dwTime = GetTickCount();
	double	fSoftLimit[pa::AXIS_NUM][2];
	PPNC_IPC_CLIENT->UploadSoftLimit();
	Sleep( 500 );
	while( pa::PPAStatus->GetThreadState()->bIpcCmdComplete_ == FALSE ) {
		if( GetTickCount() - dwTime > 10000 ) {
			// Timeout 에러 
			strMsg.Format( _T("timeout error occured !") );
			CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
			CMsgDlgThread::GetInstance()->Wait();
			return ;
		}
		Sleep(100);
	}
	for( int i=0; i<pa::AXIS_NUM; i++ ) {
		fSoftLimit[i][0] = pa::PPAStatus->GetThreadState()->fSoftLimit_[i][0];
		fSoftLimit[i][1] = pa::PPAStatus->GetThreadState()->fSoftLimit_[i][1];

		CString strLog;
		strLog.Format( _T("softlimit[%d] : %.3f %.3f"), i, fSoftLimit[i][0], fSoftLimit[i][1] );
		writeLog( strLog );
	}
	CMsgDlgThread::GetInstance()->Hide();

	//////////////////////////////////////////////////////////////////////////
	//
	CResetOriginDlg dlg;
	dlg.DoModal();
}

void CSetupSystemDlg::OnBnClickedButtonSetHomeOffsetAb()
{
	CString strMsg;

	strMsg.Format( _T("do you want to set home offset (A/B axis) ?") );
	CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_OKCANCEL, CMsgDlg::ICON_INFO, strMsg );
	CMsgDlg::EN_RET hRet = CMsgDlgThread::GetInstance()->Wait();

	if( hRet == CMsgDlg::RET_OK )
	{
		// 명령 전송 
		PPNC_IPC_CLIENT->SetHomeOffsetAB();
	}
}

// RunTimeInfo 다이얼로그를 띄운다
#include "SetupSystemRunTimeInfoDlg.h"
void CSetupSystemDlg::OnBnClickedButtonRunTimeInfo()
{
	CSetupSystemRunTimeInfoDlg dlg;
	dlg.DoModal();
}

// Change I/P 다이얼로그를 띄운다 
#include "SetupSystemChangeIPDlg.h"
void CSetupSystemDlg::OnBnClickedButtonChangeIp()
{
	CSetupSystemChangeIPDlg dlg;
	dlg.DoModal();
}

//
#include "SetupSystemATCTestDlg.h"
void CSetupSystemDlg::OnBnClickedButtonAtcTest()
{
	CSetupSystemATCTestDlg dlg;
	dlg.DoModal();
}
