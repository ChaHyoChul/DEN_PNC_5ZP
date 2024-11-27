// SetupAutoLoaderManualPage2Dlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "SetupAutoLoaderManualPage2Dlg.h"
#include "MsgDlgThread.h"

//////////////////////////////////////////////////////////////////////////

#define SHOW_CONFIRM_DIALOG( msg )															\
	CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_OKCANCEL, CMsgDlg::ICON_QUEST, msg );	\
	if( CMsgDlgThread::GetInstance()->Wait() == CMsgDlg::RET_CANCEL ) {						\
		return ;																			\
	}																						\
	msg.Format( _T("wait...") );															\
	CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_WAIT, CMsgDlg::ICON_INFO, msg );		\

#define HIDE_CONFIRM_DIALOG()				\
	CMsgDlgThread::GetInstance()->Hide();	\

#define MOTION_DONE_OR_ERR_CHECK()	\
	while( TRUE ) {										\
		if( theApp.MotionDone(TRUE) ) {					\
			break;										\
		}												\
		if( pa::PPAStatus->GetRunMode() == pa::RUNMODE_ERROR ) {	\
			HIDE_CONFIRM_DIALOG()		\
			return;						\
		}								\
		Sleep(200);						\
	}									\
	Sleep(500);							\
	if( pa::PPAStatus->GetRunMode() == pa::RUNMODE_ERROR ) {	\
		HIDE_CONFIRM_DIALOG()			\
		return;							\
	}		

#define MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(macro_no)	\
	while( TRUE ) {										\
		if( theApp.MotionDone(macro_no, TRUE) ) {		\
			break;										\
		}												\
		if( pa::PPAStatus->GetRunMode() == pa::RUNMODE_ERROR ) {	\
			HIDE_CONFIRM_DIALOG()		\
			return;						\
		}								\
		Sleep(200);						\
	}									\
	Sleep(500);							\
	if( pa::PPAStatus->GetRunMode() == pa::RUNMODE_ERROR ) {	\
		HIDE_CONFIRM_DIALOG()			\
		return;							\
	}									\

//////////////////////////////////////////////////////////////////////////
// CSetupAutoLoaderManualPage2Dlg 대화 상자입니다.

IMPLEMENT_DYNCREATE(CSetupAutoLoaderManualPage2Dlg, CDialogListPage)

CSetupAutoLoaderManualPage2Dlg::CSetupAutoLoaderManualPage2Dlg(CWnd* pParent /*=NULL*/)
	: CDialogListPage(CSetupAutoLoaderManualPage2Dlg::IDD, pParent)
{

}

CSetupAutoLoaderManualPage2Dlg::~CSetupAutoLoaderManualPage2Dlg()
{
}

void CSetupAutoLoaderManualPage2Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogListPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_SLOT_INDEX, cboSelBlockNo_);
}

void CSetupAutoLoaderManualPage2Dlg::StartPageWork()
{
	reset_block_select_combobox();
	SetTimer(1, 200, NULL);
	nRecentRun_ManualButton_ = -1; 
}

void CSetupAutoLoaderManualPage2Dlg::StopPageWork()
{
	KillTimer(1);
}

void CSetupAutoLoaderManualPage2Dlg::UpdatePage()
{

}

void CSetupAutoLoaderManualPage2Dlg::writeLog( LPCTSTR log_msg )
{
	WriteLog( CLog::TYPE_OPER, 8, log_msg );
}

// 블록의 개수에 맞게 Combobox의 항목 개수를 업데이트 한다 
void CSetupAutoLoaderManualPage2Dlg::reset_block_select_combobox()
{
	int nNumBlock = pa::PAutoLoader->GetNumBlock();
	CString strTemp;

	cboSelBlockNo_.ResetContent();

	for (int i = 0; i<nNumBlock; i++)
	{
		strTemp.Format(_T("%d"), i+1);
		cboSelBlockNo_.AddString(strTemp);
	}
}

//////////////////////////////////////////////////////////////////////////

BEGIN_MESSAGE_MAP(CSetupAutoLoaderManualPage2Dlg, CDialogListPage)
	ON_WM_DESTROY()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_BUTTON_STEP_01, &CSetupAutoLoaderManualPage2Dlg::OnBnClickedButtonStep01)
	ON_BN_CLICKED(IDC_BUTTON_STEP_02, &CSetupAutoLoaderManualPage2Dlg::OnBnClickedButtonStep02)
	ON_BN_CLICKED(IDC_BUTTON_STEP_03, &CSetupAutoLoaderManualPage2Dlg::OnBnClickedButtonStep03)
	ON_BN_CLICKED(IDC_BUTTON_STEP_04, &CSetupAutoLoaderManualPage2Dlg::OnBnClickedButtonStep04)
	ON_BN_CLICKED(IDC_BUTTON_STEP_05, &CSetupAutoLoaderManualPage2Dlg::OnBnClickedButtonStep05)
	ON_BN_CLICKED(IDC_BUTTON_STEP_06, &CSetupAutoLoaderManualPage2Dlg::OnBnClickedButtonStep06)
	ON_BN_CLICKED(IDC_BUTTON_STEP_07, &CSetupAutoLoaderManualPage2Dlg::OnBnClickedButtonStep07)
	ON_BN_CLICKED(IDC_BUTTON_STEP_08, &CSetupAutoLoaderManualPage2Dlg::OnBnClickedButtonStep08)
	ON_BN_CLICKED(IDC_BUTTON_STEP_09, &CSetupAutoLoaderManualPage2Dlg::OnBnClickedButtonStep09)
	ON_BN_CLICKED(IDC_BUTTON_STEP_10, &CSetupAutoLoaderManualPage2Dlg::OnBnClickedButtonStep10)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BUTTON_AL_TEST, &CSetupAutoLoaderManualPage2Dlg::OnBnClickedButtonAlTest)
END_MESSAGE_MAP()

//////////////////////////////////////////////////////////////////////////
// CSetupAutoLoaderManualPage2Dlg 메시지 처리기입니다.

BOOL CSetupAutoLoaderManualPage2Dlg::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE))
		return TRUE;

	return CDialogListPage::PreTranslateMessage(pMsg);
}

BOOL CSetupAutoLoaderManualPage2Dlg::OnInitDialog()
{
	CDialogListPage::OnInitDialog();

	CRect rcTemp;
	CRect recbutton; 
	GetClientRect( &CUIrectSALM );
	MoveWindow(0,0,895, 457);
	GetClientRect( &rcTemp );

	brhBkgnd_.CreateSolidBrush( pa::CLR_SETUP_AUTOLOADER );
	brhRecentRun_.CreateSolidBrush( RGB(0, 128, 0) );
	fntOperButton_.CreateFont(
		14, 0, 
		0, 0, FW_BOLD,
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") ); //_T("Courier New") ); //_T("MS Sans Serif") );

	fntEdit_.CreateFont(
		18, 0, 
		0, 0, FW_BOLD,
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") ); //_T("Courier New") ); //_T("MS Sans Serif") );

	init_repos_control();
	init_font_control();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CSetupAutoLoaderManualPage2Dlg::OnDestroy()
{
	brhBkgnd_.DeleteObject();
	brhRecentRun_.DeleteObject();
	fntOperButton_.DeleteObject();
	fntEdit_.DeleteObject();

	CDialogListPage::OnDestroy();
}

void CSetupAutoLoaderManualPage2Dlg::init_repos_control()
{
	CRect	recbutton; 

	hcutil::reposstatic((CStatic*)GetDlgItem(IDC_STATIC_SLOT_INDEX), this, &recbutton, &CUIrectSALM);
	hcutil::reposcombo((CComboBox*)GetDlgItem(IDC_COMBO_SLOT_INDEX), this, &recbutton, &CUIrectSALM);

	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_STEP_01), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_STEP_02), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_STEP_03), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_STEP_04), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_STEP_05), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_STEP_06), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_STEP_07), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_STEP_08), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_STEP_09), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_STEP_10), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_AL_TEST), this, &recbutton, &CUIrectSALM);
}

void CSetupAutoLoaderManualPage2Dlg::init_font_control()
{
	((CStatic*)GetDlgItem(IDC_STATIC_SLOT_INDEX))->SetFont(&fntEdit_, TRUE);
	((CComboBox*)GetDlgItem(IDC_COMBO_SLOT_INDEX))->SetFont(&fntEdit_, TRUE);

	((CButton*)GetDlgItem(IDC_BUTTON_STEP_01))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_STEP_02))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_STEP_03))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_STEP_04))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_STEP_05))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_STEP_06))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_STEP_07))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_STEP_08))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_STEP_09))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_STEP_10))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_AL_TEST))->SetFont(&fntOperButton_, TRUE);
}

HBRUSH CSetupAutoLoaderManualPage2Dlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogListPage::OnCtlColor(pDC, pWnd, nCtlColor);

	if (nCtlColor == 4) {
		hbr = (HBRUSH)brhBkgnd_;
	}
	else {
		if( pWnd->GetDlgCtrlID() == IDC_STATIC_SLOT_INDEX  ) {
			pDC->SetBkMode( TRANSPARENT );
			return (HBRUSH)brhBkgnd_;
		}

// 		int nID = pWnd->GetDlgCtrlID();
// 		int nTemp = -1;
// 		switch( nID ) 
// 		{
// 		case IDC_BUTTON_STEP_01: nTemp = 0; break; 
// 		case IDC_BUTTON_STEP_02: nTemp = 1; break; 
// 		case IDC_BUTTON_STEP_03: nTemp = 2; break; 
// 		case IDC_BUTTON_STEP_04: nTemp = 3; break; 
// 		case IDC_BUTTON_STEP_05: nTemp = 4; break; 
// 		case IDC_BUTTON_STEP_06: nTemp = 5; break; 
// 		case IDC_BUTTON_STEP_07: nTemp = 6; break; 
// 		case IDC_BUTTON_STEP_08: nTemp = 7; break; 
// 		case IDC_BUTTON_STEP_09: nTemp = 8; break; 
// 		case IDC_BUTTON_STEP_10: nTemp = 9; break; 
// 		}
// 
// 		if( nRecentRun_ManualButton_ == nTemp ) {
// 			hbr = (HBRUSH)brhRecentRun_;
// 		}
	}

	return hbr;
}

void CSetupAutoLoaderManualPage2Dlg::updateManualButton()
{
	((CButton*)GetDlgItem(IDC_BUTTON_STEP_01))->Invalidate(FALSE);	
	((CButton*)GetDlgItem(IDC_BUTTON_STEP_02))->Invalidate(FALSE);	
	((CButton*)GetDlgItem(IDC_BUTTON_STEP_03))->Invalidate(FALSE);	
	((CButton*)GetDlgItem(IDC_BUTTON_STEP_04))->Invalidate(FALSE);	
	((CButton*)GetDlgItem(IDC_BUTTON_STEP_05))->Invalidate(FALSE);	
	((CButton*)GetDlgItem(IDC_BUTTON_STEP_06))->Invalidate(FALSE);	
	((CButton*)GetDlgItem(IDC_BUTTON_STEP_07))->Invalidate(FALSE);	
	((CButton*)GetDlgItem(IDC_BUTTON_STEP_08))->Invalidate(FALSE);	
	((CButton*)GetDlgItem(IDC_BUTTON_STEP_09))->Invalidate(FALSE);	
	((CButton*)GetDlgItem(IDC_BUTTON_STEP_10))->Invalidate(FALSE);	
}

//////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////

void CSetupAutoLoaderManualPage2Dlg::OnBnClickedButtonStep01()
{
	int nBlockNo = cboSelBlockNo_.GetCurSel();
	CString strMsg;

	if( nBlockNo < 0 ) 
	{
		return ;
	}

	strMsg.Format( _T("do you want to moving STEP #01 ?\nget block from cassette (%d)"), nBlockNo+1 );
	SHOW_CONFIRM_DIALOG( strMsg )

	nRecentRun_ManualButton_ = 0;
	updateManualButton();

	//////////////////////////////////////////////////////////////////////////
	// log
	CString strLog;
	strLog.Format( _T("step #01 : get block from cassette (%d)"), nBlockNo+1 );
	writeLog( strLog );
	//////////////////////////////////////////////////////////////////////////

	if (!checkIfValidState(MANUAL_STEP_01)) 
	{
		return;
	}
	PPNC_IPC_CLIENT->ALR_GetBlockFromCassette( nBlockNo+1 );	// M751
	Sleep( 500 );
	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M751)
	HIDE_CONFIRM_DIALOG()
}

void CSetupAutoLoaderManualPage2Dlg::OnBnClickedButtonStep02()
{
	CString strMsg;

	strMsg.Format( _T("do you want to moving to STEP #02 ?\nmove xy-stage to block load position" ) );
	SHOW_CONFIRM_DIALOG( strMsg )

	nRecentRun_ManualButton_ = 1;
	updateManualButton();

	//////////////////////////////////////////////////////////////////////////
	// log
	writeLog( _T("step #02 : move xy-stage to block load position") );
	//////////////////////////////////////////////////////////////////////////

// 	if (!checkIfValidState(MANUAL_STEP_02)) 
// 	{
// 		return;
// 	}
// 
// 	if( pa::PPAStatus->GetPAStatus()->bInput[pa::IN20020_AutoLoader_PNC_Gripper_Up] == 0 ) 
// 	{
// 		//strMsg.Format( _T("XY Stage의 핸드가 Down 상태 입니다") );
// 		strMsg.Format( _T("xy stage's hand is down. hand up and try again") );
// 		WriteLog_EXT( strMsg );
// 
// 		CMsgDlgThread::GetInstance()->Show(CMsgDlg::TYPE_WAIT, CMsgDlg::ICON_ERROR, strMsg );
// 		CMsgDlgThread::GetInstance()->Wait();
// 		return ;
// 	}

// 	PPNC_IPC_CLIENT->XYS_Geipper_Ungrip();			// M782 
// 	Sleep( 500 );
// 	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M782)
	PPNC_IPC_CLIENT->ALR_BlockExchangePosiiton_M892();	// C축 로딩 위치 (AL) M892 
	Sleep(500);
	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M892);

	PPNC_IPC_CLIENT->XYS_MoveBlockLoadPos( 0 );		// Load 위치 M783 
	Sleep( 500 );
	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M783)

	HIDE_CONFIRM_DIALOG()
}

void CSetupAutoLoaderManualPage2Dlg::OnBnClickedButtonStep03()
{
	CString strMsg;
	BOOL	bError = FALSE;

	strMsg.Format( _T("do you want to moving to STEP #03 ?\nextend arm to xy-stage") );
	SHOW_CONFIRM_DIALOG( strMsg )

	nRecentRun_ManualButton_ = 2;
	updateManualButton();

	//////////////////////////////////////////////////////////////////////////
	// log
	writeLog( _T("step #03 : extend arm to xy-stage") );
	//////////////////////////////////////////////////////////////////////////

// 	if (!checkIfValidState(MANUAL_STEP_03)) {
// 		return;
// 	}

	// X-Y Stage 의 위치가 Loading 위치이고,
	// 	double	xpos = pmac::PState->GetPmacState()->fPosition[pmac::AXIS_X];
	// 	double	ypos = pmac::PState->GetPmacState()->fPosition[pmac::AXIS_Y];
	// 	double	fx = fabs( xpos - pmac::PSWConfig->GetConfigData()->fTeachiingPoint[pmac::TEACHING_POINT_BLOCK_LOADER][pmac::AXIS_X] );
	// 	double	fy = fabs( ypos - pmac::PSWConfig->GetConfigData()->fTeachiingPoint[pmac::TEACHING_POINT_BLOCK_LOADER][pmac::AXIS_Y] );
// 	double	xpos = pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_X];
// 	double	ypos = pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_Y];
// 	double	fx = fabs( xpos - pa::PSWConfig->GetConfigData()->fTeachingPoint[pa::TEACHING_POINT_BLOCK_LOADER][pa::AXIS_X] );
// 	double	fy = fabs( ypos - pa::PSWConfig->GetConfigData()->fTeachingPoint[pa::TEACHING_POINT_BLOCK_LOADER][pa::AXIS_Y] );

// 	if( fx>1.0 || fy>1.0 ) 
// 	{
// 		//strMsg.Format( _T("XY State Robot의 위치가 Loading 위치가 아닙니다") );
// 		strMsg.Format( _T("xy-stage robot is not loading position") );
// 		WriteLog_EXT( strMsg );
// 		bError = TRUE;
// 	}
// 	else if( pa::PPAStatus->GetPAStatus()->bInput[pa::IN20019_AutoLoader_PNC_Gripper_Ungrip] != 1 ) {
// 		//strMsg.Format( _T("XY State Robot의 Gripper가 Ungrip 상태가 아닙니다") );
// 		strMsg.Format( _T("xy-stage robot's gripper is not upgrip") );
// 		WriteLog_EXT( strMsg );
// 		bError = TRUE;
// 	}

	if( !bError ) {
// 		PPNC_IPC_CLIENT->ALR_LoadingBlockToXYStage( 0 );	// Load 위치 M785
// 		Sleep( 500 );
// 
// //		MOTION_DONE_OR_ERR_CHECK()
// 		MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M785)
// 		HIDE_CONFIRM_DIALOG()
		 
		PPNC_IPC_CLIENT->ALR_OpenDoor();					// Side door를 연다 
		Sleep(500);
		MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M771);

		PPNC_IPC_CLIENT->ALR_Rotate_XYStage();				// AL hand를 대기 위치로 보낸다 
		Sleep(500);
		MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M776);

		HIDE_CONFIRM_DIALOG()
	} 
	else {
		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
		CMsgDlgThread::GetInstance()->Wait();
	}
}

void CSetupAutoLoaderManualPage2Dlg::OnBnClickedButtonStep04()
{
	CString strMsg;
	// 	BOOL	bError = FALSE;

	strMsg.Format( _T("do you want to moving to STEP #04 ?\nreturn arm to cassette") );
	SHOW_CONFIRM_DIALOG( strMsg );

	nRecentRun_ManualButton_ = 3;
	updateManualButton();

	//////////////////////////////////////////////////////////////////////////
	// log
	writeLog( _T("step #04: return arm to cassette") );
	//////////////////////////////////////////////////////////////////////////

// 	if (!checkIfValidState(MANUAL_STEP_04)) {
// 		return;
// 	}

// 	//////////////////////////////////////////////////////////////////////////
// 	// xy-stage hand로 블록을 잡고
// 	PPNC_IPC_CLIENT->XYS_Gripper_Grip();	// M781 
// 	Sleep( 500 );
// 	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M781)
// 
// 	// autoloader hand를 풀어준다
// 	PPNC_IPC_CLIENT->ALR_Gripper_Ungrip();	// M778 
// 	Sleep( 500 );
// 	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M778)
// 
// 	//////////////////////////////////////////////////////////////////////////
// 	// autoloader hand를 cassette 방향으로 돌린다 
// 	PPNC_IPC_CLIENT->ALR_ReturnArmToAcssette( 0 );	// Load 위치 M786
// 	Sleep(500);
// 	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M786)

	PPNC_IPC_CLIENT->BlockClamp( FALSE );
	Sleep(500);
	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M774)

	PPNC_IPC_CLIENT->ALR_Hand_Forward();
	Sleep(500);
	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M774)

	PPNC_IPC_CLIENT->ALR_Gripper_Ungrip();
	Sleep(500);
	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M778)

	PPNC_IPC_CLIENT->ALR_HandRetrect_M883(); 
	Sleep(500);
	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M883)

	HIDE_CONFIRM_DIALOG()
}

void CSetupAutoLoaderManualPage2Dlg::OnBnClickedButtonStep05()
{
	CString strMsg;

	strMsg.Format( _T("do you want to moving to STEP #05 ?\nput block to machining position") );
	SHOW_CONFIRM_DIALOG( strMsg );

	nRecentRun_ManualButton_ = 4;
	updateManualButton();

	//////////////////////////////////////////////////////////////////////////
	// log 
	writeLog( _T("step #05 : put block to machining position") );
	//////////////////////////////////////////////////////////////////////////

// 	if (!checkIfValidState(MANUAL_STEP_05)) {
// 		return;
// 	}

	//////////////////////////////////////////////////////////////////////////
	// xy-stage의 hand가 down 되어 있는지 확인 
// 	if( pa::PPAStatus->GetPAStatus()->bInput[pa::IN20020_AutoLoader_PNC_Gripper_Up] == 0 ) {
// 		strMsg.Format( _T("xy-stage's hand is down ! retry after hand up.") );
// 		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
// 		CMsgDlgThread::GetInstance()->Wait();
// 		return ;
// 	}

	//////////////////////////////////////////////////////////////////////////
	// 가공 룸 ungrip
// 	PPNC_IPC_CLIENT->BlockClamp( FALSE );
// 	Sleep( 500 );
// 	MOTION_DONE_OR_ERR_CHECK()

	//////////////////////////////////////////////////////////////////////////
	// 가공 스테이지에 블록이 있는지 확인 
	//	if( pmac::PState->GetPmacState()->nIn16_DetectedBlock != 0 ) {
// 	if( pa::PPAStatus->GetPAStatus()->bInput[pa::IN20017_DetectedBlock] != 0 ) {
// 		// 블록이 있음 
// 		strMsg.Format( _T("xy-stage have block ! retry after remove block.") );
// 		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
// 		CMsgDlgThread::GetInstance()->Wait();
// 		return ;
// 	}

// 	//////////////////////////////////////////////////////////////////////////
// 	// 블록 이송 
// 	PPNC_IPC_CLIENT->XYS_MoveBlockWorkPos();	// M784
// 	Sleep( 500 );
// 	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M784)
// 
// 	PPNC_IPC_CLIENT->XYS_Gripper_Donw();		// M780 
// 	Sleep( 500 );
// 	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M780)
// 
// 	PPNC_IPC_CLIENT->XYS_Geipper_Ungrip();		// M782
// 	Sleep( 500 );
// 	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M782)
// 
// 	PPNC_IPC_CLIENT->XYS_Gripper_Up();			// M779 
// 	Sleep( 500 );
// 	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M779)
// 
// 	//////////////////////////////////////////////////////////////////////////
// 	// 가공 룸 grip
// 	PPNC_IPC_CLIENT->BlockClamp( TRUE );
// 	Sleep( 500 );
// 	MOTION_DONE_OR_ERR_CHECK()

	PPNC_IPC_CLIENT->ALR_Rotate_Cassette();
	Sleep(500);
	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M775)

	PPNC_IPC_CLIENT->ALR_CloseDoor();
	Sleep(500);
	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M772)

	HIDE_CONFIRM_DIALOG()
}

//////////////////////////////////////////////////////////////////////////


void CSetupAutoLoaderManualPage2Dlg::OnBnClickedButtonStep06()
{
	CString strMsg;

	strMsg.Format( _T("do you want to moving to STEP #06 ?\nget block from machining position") );
	SHOW_CONFIRM_DIALOG( strMsg )

		nRecentRun_ManualButton_ = 5;
	updateManualButton();

	//////////////////////////////////////////////////////////////////////////
	// log 
	writeLog( _T("step #06 : get block from machining position") );
	//////////////////////////////////////////////////////////////////////////

// 	if (!checkIfValidState(MANUAL_STEP_06)) {
// 		return;
// 	}

	//////////////////////////////////////////////////////////////////////////
	// xy-stage의 hand가 down 되어 있는지 확인 
// 	if( pa::PPAStatus->GetPAStatus()->bInput[pa::IN20020_AutoLoader_PNC_Gripper_Up] == 0 ) {
// 		strMsg.Format( _T("xy-stage's hand is down ! retry after hand up.") );
// 		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
// 		CMsgDlgThread::GetInstance()->Wait();
// 		return ;
// 	}

	//////////////////////////////////////////////////////////////////////////
	// 가공 룸 ungrip
// 	PPNC_IPC_CLIENT->BlockClamp( FALSE );
// 	Sleep( 500 );
// 	MOTION_DONE_OR_ERR_CHECK()

	//////////////////////////////////////////////////////////////////////////
	// 가공 스테이지에 블록이 있는지 확인 
	//	if( pmac::PState->GetPmacState()->nIn16_DetectedBlock == 0 ) {
// 	if( pa::PPAStatus->GetPAStatus()->bInput[pa::IN20017_DetectedBlock] == 0 ) {
// 		// 블록이 없음 
// 		strMsg.Format( _T("xy-stage's have not block !") );
// 		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
// 		CMsgDlgThread::GetInstance()->Wait();
// 		return ;
// 	}

	//////////////////////////////////////////////////////////////////////////
	// 블록 이송 
// 	PPNC_IPC_CLIENT->XYS_Geipper_Ungrip();		// M782 
// 	Sleep( 500 );
// 	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M782)
// 
// 	PPNC_IPC_CLIENT->XYS_MoveBlockWorkPos();	// M784 
// 	Sleep( 500 );
// 	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M784)
// 
// 	PPNC_IPC_CLIENT->XYS_Gripper_Donw();		// M780 
// 	Sleep( 500 );
// 	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M780)
// 
// 	PPNC_IPC_CLIENT->XYS_Gripper_Grip();		// M781 
// 	Sleep( 500 );
// 	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M781)
// 
// 	PPNC_IPC_CLIENT->XYS_Gripper_Up();			// M779 
// 	Sleep( 500 );
// 	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M779)
// 
// 	//////////////////////////////////////////////////////////////////////////
// 	// 가공룸 Grip 
// 	PPNC_IPC_CLIENT->BlockClamp(TRUE); 
// 	Sleep(500);
// 	MOTION_DONE_OR_ERR_CHECK() 
// 	//////////////////////////////////////////////////////////////////////////

	PPNC_IPC_CLIENT->ALR_BlockExchangePosition();	// M792 
	Sleep(500);
	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M792)

	PPNC_IPC_CLIENT->XYS_MoveBlockLoadPos(0);		// M783 
	Sleep(500);
	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M783)

	HIDE_CONFIRM_DIALOG()
}

void CSetupAutoLoaderManualPage2Dlg::OnBnClickedButtonStep07()
{
	CString strMsg;

	strMsg.Format( _T("do you want to moving to STEP #07 ?\nmove block to unload position") );
	SHOW_CONFIRM_DIALOG( strMsg )

	nRecentRun_ManualButton_ = 6;
	updateManualButton();

	//////////////////////////////////////////////////////////////////////////
	// log 
	writeLog( _T("step #07 : move block to unload position") );
	//////////////////////////////////////////////////////////////////////////

// 	if (!checkIfValidState(MANUAL_STEP_07)) {
// 		return;
// 	}

// 	if( pa::PPAStatus->GetPAStatus()->bInput[pa::IN20020_AutoLoader_PNC_Gripper_Up] == 0 ) {
// 		strMsg.Format( _T("XY-Stage's hand is down") );
// 		writeLog( strMsg );
// 		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_WAIT, CMsgDlg::ICON_ERROR, strMsg );
// 		CMsgDlgThread::GetInstance()->Wait();
// 		return ;
// 	}

// 	PPNC_IPC_CLIENT->XYS_MoveBlockLoadPos( 1 );		// Unload 위치 M783 
// 	Sleep( 500 );
// 	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M783)

	PPNC_IPC_CLIENT->ALR_Gripper_Ungrip();	// M778 
	Sleep(500);
	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M778)

	PPNC_IPC_CLIENT->ALR_OpenDoor();		// M771 
	Sleep(500);
	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M771)

	PPNC_IPC_CLIENT->ALR_Rotate_XYStage();	// M776 
	Sleep(500);
	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M776)

	HIDE_CONFIRM_DIALOG();
}

void CSetupAutoLoaderManualPage2Dlg::OnBnClickedButtonStep08()
{
	CString strMsg;
	BOOL	bError = FALSE;

	strMsg.Format( _T("do you want to moving to STEP #08 ?\nextend arm to xy-stage") );
	SHOW_CONFIRM_DIALOG( strMsg )

	nRecentRun_ManualButton_ = 7;
	updateManualButton();

	//////////////////////////////////////////////////////////////////////////
	// log 
	writeLog( _T("step #08 : extend arm to xy-stage") );
	//////////////////////////////////////////////////////////////////////////

// 	if (!checkIfValidState(MANUAL_STEP_08)) {
// 		return;
// 	}

	// X-Y Stage 의 위치가 Loading 위치이고,
	// 	double	xpos = pmac::PState->GetPmacState()->fPosition[pmac::AXIS_X];
	// 	double	ypos = pmac::PState->GetPmacState()->fPosition[pmac::AXIS_Y];
	// 	double	fx = fabs( xpos - pmac::PSWConfig->GetConfigData()->fTeachiingPoint[pmac::TEACHING_POINT_BLOCK_LOADER][pmac::AXIS_X] );
	// 	double	fy = fabs( ypos - pmac::PSWConfig->GetConfigData()->fTeachiingPoint[pmac::TEACHING_POINT_BLOCK_LOADER][pmac::AXIS_Y] );
// 	double	xpos = pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_X];
// 	double	ypos = pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_Y];
// 	double	fx = fabs( xpos - pa::PSWConfig->GetConfigData()->fTeachingPoint[pa::TEACHING_POINT_BLOCK_UNLOADER][pa::AXIS_X] );
// 	double	fy = fabs( ypos - pa::PSWConfig->GetConfigData()->fTeachingPoint[pa::TEACHING_POINT_BLOCK_UNLOADER][pa::AXIS_Y] );
// 
// 	if( fx>1.0 || fy>1.0 ) 
// 	{
// 		//strMsg.Format( _T("XY State Robot의 위치가 Loading 위치가 아닙니다") );
// 		strMsg.Format( _T("xy's stage robot's position is not block loading position") );
// 		WriteLog_EXT( strMsg );
// 		bError = TRUE;
// 
// 		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
// 		CMsgDlgThread::GetInstance()->Wait();
// 		return ;
// 	}

// 	PPNC_IPC_CLIENT->ALR_Gripper_Ungrip();			// M778 
// 	Sleep( 500 );
// 	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M778)
// 
// 	PPNC_IPC_CLIENT->ALR_ExtendArmToStage( 1 );		// Unload 위치 M785 
// 	Sleep( 500 );
// 	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M785)

	PPNC_IPC_CLIENT->ALR_HandExtend_M883();		// 
	Sleep(500);
	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M883)

	PPNC_IPC_CLIENT->ALR_Gripper_Grip();		
	Sleep(500);
	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M777)

	PPNC_IPC_CLIENT->ALR_Hand_Backward();		
	Sleep(500);
	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M773)

	HIDE_CONFIRM_DIALOG()
}

void CSetupAutoLoaderManualPage2Dlg::OnBnClickedButtonStep09()
{
	CString strMsg;

	strMsg.Format( _T("do you want to moving to STEP #09 ?\nrotate arm to cassette") );
	SHOW_CONFIRM_DIALOG( strMsg )

	nRecentRun_ManualButton_ = 8;
	updateManualButton();

	//////////////////////////////////////////////////////////////////////////
	// log 
	writeLog( _T("step #09 : rotate arm to cassette") );
	//////////////////////////////////////////////////////////////////////////

// 	if (!checkIfValidState(MANUAL_STEP_09)) {
// 		return;
// 	}

// 	//////////////////////////////////////////////////////////////////////////
// 	// xy-stage hand로 블록을 놓고
// 	PPNC_IPC_CLIENT->XYS_Geipper_Ungrip();		// M782 
// 	Sleep( 500 );
// 	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M782)
// 
// 	//////////////////////////////////////////////////////////////////////////
// 	// autoloader gripper... grip
// 	PPNC_IPC_CLIENT->ALR_Gripper_Grip();		// M777
// 	Sleep( 500 );
// 	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M777)
// 
// 	//////////////////////////////////////////////////////////////////////////
// 	// autoloader hand를 cassette 방향으로 돌린다 
// 	PPNC_IPC_CLIENT->ALR_ReturnArmToAcssette( 1 );		// Unload 위치 M786 
// 	Sleep( 500 );
// 	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M786)

	PPNC_IPC_CLIENT->ALR_Rotate_Cassette();
	Sleep(500);
	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M775) 

	PPNC_IPC_CLIENT->ALR_CloseDoor(); 
	Sleep(500);
	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M772)

	HIDE_CONFIRM_DIALOG()
}

void CSetupAutoLoaderManualPage2Dlg::OnBnClickedButtonStep10()
{
	int nBlockNo = cboSelBlockNo_.GetCurSel();
	CString strMsg;

	if( nBlockNo < 0 ) {
		return ;
	}

	strMsg.Format( _T("do you want to moving to STEP #10 ?\nput block from cassette (%d)"), nBlockNo+1 );
	SHOW_CONFIRM_DIALOG( strMsg )

	nRecentRun_ManualButton_ = 9;
	updateManualButton();

	//////////////////////////////////////////////////////////////////////////
	// log
	CString strLog;
	strLog.Format( _T("step #10 : put block from cassette (%d)"), nBlockNo+1 );
	writeLog( strLog );
	//////////////////////////////////////////////////////////////////////////

// 	if (!checkIfValidState(MANUAL_STEP_10)) {
// 		return;
// 	}

	PPNC_IPC_CLIENT->ALR_PutBlockToCassette( nBlockNo+1 );		// M752 
	Sleep( 500 );
	MOTION_DONE_OR_ERR_CHECK_WITH_MACRO(pa::CMD_M752)

	HIDE_CONFIRM_DIALOG()
}

//////////////////////////////////////////////////////////////////////////

BOOL CSetupAutoLoaderManualPage2Dlg::checkIfValidState(MANUAL_STEP manualStep)
{
	BOOL AutoLoader_ROT_ARM_ToCassette = pa::PPAStatus->GetPAStatus()->bInput[pa::IN20029_AutoLoader_ROT_ToCassette];
	BOOL AutoLoader_RET_ARM = pa::PPAStatus->GetPAStatus()->bInput[pa::IN20024_AutoLoader_Hand_Backword];

	// 20241126 아래 센서 반전 
	BOOL AutoLoader_Sensing_Block = pa::PPAStatus->GetPAStatus()->bInput[pa::IN20028_AutoLoader_BlockExitCheck];
// 	BOOL AutoLoader_Sensing_Block = !(pa::PPAStatus->GetPAStatus()->bInput[pa::IN20028_AutoLoader_BlockExitCheck]);

// 	BOOL AutoLoader_PNC_Sensing_Item = pa::PPAStatus->GetPAStatus()->bInput[pa::IN20016_AutoLoader_PNC_Sensing_Item];
// 	BOOL AutoLoader_PNC_Gripper_Up = pa::PPAStatus->GetPAStatus()->bInput[pa::IN20020_AutoLoader_PNC_Gripper_Up];
// 	BOOL AutoLoader_PNC_Gripper_Ungrip = pa::PPAStatus->GetPAStatus()->bInput[pa::IN20019_AutoLoader_PNC_Gripper_Ungrip];
	BOOL DetectedBlock = pa::PPAStatus->GetPAStatus()->bInput[pa::IN20017_DetectedBlock];
	BOOL bUsingAutoloaderHandExtendSensor = (pa::MODEL_INFO.IsUsingAutoloaderHandExtendSensor() == 0) ? FALSE : TRUE;
	CString strMsg;

	switch (manualStep) {
		case MANUAL_STEP_01:
			// TODO: refactor this
			if (!AutoLoader_ROT_ARM_ToCassette) {
				strMsg = getManualErrorMessage(AL_HAND_FACE_WORKSPACE);
			} else if (!AutoLoader_RET_ARM) {
				strMsg = getManualErrorMessage(AL_HAND_FORWARD);
			} else if (AutoLoader_Sensing_Block) {
				strMsg = getManualErrorMessage(AL_HAND_SENSING_ITEM);
			} else {
				return TRUE;
			}
			break;
		case MANUAL_STEP_02:
// 			if (AutoLoader_PNC_Sensing_Item) {
// 				strMsg = getManualErrorMessage(XY_GRIPPER_SENSING_ITEM);
// 			} else if (!AutoLoader_PNC_Gripper_Up) {
// 				strMsg = getManualErrorMessage(XY_GRIPPER_DOWN);
// 			} else {
// 				return TRUE;
// 			}
			return TRUE;
			break;
		case MANUAL_STEP_03: {
			double	xpos = pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_X];
			double	ypos = pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_Y];
			double	fx = fabs( xpos - pa::PSWConfig->GetConfigData()->fTeachingPoint[pa::TEACHING_POINT_BLOCK_LOADER][pa::AXIS_X] );
			double	fy = fabs( ypos - pa::PSWConfig->GetConfigData()->fTeachingPoint[pa::TEACHING_POINT_BLOCK_LOADER][pa::AXIS_Y] );

			BOOL XYGripperReady = fx < 1.0 && fy < 1.0;

			if (!XYGripperReady) {
				strMsg = getManualErrorMessage(XY_GRIPPER_NOT_IN_EXCHANGE_POSITION);
			} else if (!AutoLoader_ROT_ARM_ToCassette) {
				strMsg = getManualErrorMessage(AL_HAND_FACE_WORKSPACE);
			} else if (!AutoLoader_RET_ARM) {
				strMsg = getManualErrorMessage(AL_HAND_FORWARD);
			} else if (!AutoLoader_Sensing_Block) {
				strMsg = getManualErrorMessage(AL_HAND_NOT_SENSING_ITEM);
// 			} else if (!AutoLoader_PNC_Gripper_Ungrip) {
// 				strMsg = getManualErrorMessage(XY_GRIPPER_GRIP);
// 			} else if (AutoLoader_PNC_Sensing_Item) {
// 				strMsg = getManualErrorMessage(XY_GRIPPER_SENSING_ITEM);
			} else {
				return TRUE;
			}
			break;
							 }
		case MANUAL_STEP_04:
			if ( AutoLoader_RET_ARM) {
				strMsg = getManualErrorMessage(AL_HAND_BACKWARD);
// 			} else if (!AutoLoader_PNC_Gripper_Up) {
// 				strMsg = getManualErrorMessage(XY_GRIPPER_DOWN);
// 				//} else if (!AutoLoader_Sensing_Block) {
			} else if (bUsingAutoloaderHandExtendSensor && !AutoLoader_Sensing_Block) {
				strMsg = getManualErrorMessage(AL_HAND_NOT_SENSING_ITEM);
// 			} else if (!AutoLoader_PNC_Sensing_Item) {
// 				strMsg = getManualErrorMessage(XY_GRIPPER_NOT_SENSING_ITEM);
			} else {
				return TRUE;
			}
			break;
		case MANUAL_STEP_05:
			// 2023.12.09 
			// if (!AutoLoader_PNC_Sensing_Item) {
			if (pa::MODEL_INFO.GetBlockPositionSensorType() == 0)
			{
// 				if (AutoLoader_PNC_Sensing_Item) {
// 					strMsg = getManualErrorMessage(XY_GRIPPER_NOT_SENSING_ITEM);
// 				} else if (!AutoLoader_PNC_Gripper_Up) {
// 					strMsg = getManualErrorMessage(XY_GRIPPER_DOWN);
// 				} else 
				if (DetectedBlock) {
					strMsg = getManualErrorMessage(WS_SENSING_ITEM);
				} else {
					return TRUE;
				}
			}
			else 
			{
// 				if (!AutoLoader_PNC_Sensing_Item) {
// 					strMsg = getManualErrorMessage(XY_GRIPPER_NOT_SENSING_ITEM);
// 				} else if (!AutoLoader_PNC_Gripper_Up) {
// 					strMsg = getManualErrorMessage(XY_GRIPPER_DOWN);
// 				} else 
				if (DetectedBlock) {
					strMsg = getManualErrorMessage(WS_SENSING_ITEM);
				} else {
					return TRUE;
				}
			}
			break;
		case MANUAL_STEP_06:
			if (!DetectedBlock) {
				strMsg = getManualErrorMessage(WS_NOT_SENSING_ITEM);
// 			} else if (AutoLoader_PNC_Sensing_Item) {
// 				strMsg = getManualErrorMessage(XY_GRIPPER_SENSING_ITEM);
// 			} else if (!AutoLoader_PNC_Gripper_Up) {
// 				strMsg = getManualErrorMessage(XY_GRIPPER_DOWN);
			} else {
				return TRUE;
			}
			break;
		case MANUAL_STEP_07:
			// 2023.12.28 
// 			if (pa::MODEL_INFO.GetBlockPositionSensorType() == 0)
// 			{
// 				if (AutoLoader_PNC_Sensing_Item) {
// 					strMsg = getManualErrorMessage(XY_GRIPPER_NOT_SENSING_ITEM);
// 				} else if (!AutoLoader_PNC_Gripper_Up) {
// 					strMsg = getManualErrorMessage(XY_GRIPPER_DOWN);
// 				} else {
// 					return TRUE;
// 				}
// 			}
// 			else 
// 			{
// 				if (!AutoLoader_PNC_Sensing_Item) {
// 					strMsg = getManualErrorMessage(XY_GRIPPER_NOT_SENSING_ITEM);
// 				} else if (!AutoLoader_PNC_Gripper_Up) {
// 					strMsg = getManualErrorMessage(XY_GRIPPER_DOWN);
// 				} else {
// 					return TRUE;
// 				}
// 			}
			return TRUE;
			break;
		case MANUAL_STEP_08: {
			double	xpos = pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_X];
			double	ypos = pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_Y];
			double	fx = fabs( xpos - pa::PSWConfig->GetConfigData()->fTeachingPoint[pa::TEACHING_POINT_BLOCK_UNLOADER][pa::AXIS_X] );
			double	fy = fabs( ypos - pa::PSWConfig->GetConfigData()->fTeachingPoint[pa::TEACHING_POINT_BLOCK_UNLOADER][pa::AXIS_Y] );

			BOOL XYGripperReady = fx < 1.0 && fy < 1.0;

			if (!XYGripperReady) {
				strMsg = getManualErrorMessage(XY_GRIPPER_NOT_IN_EXCHANGE_POSITION);
			} else if (!AutoLoader_ROT_ARM_ToCassette) {
				strMsg = getManualErrorMessage(AL_HAND_FACE_WORKSPACE);
			} else if (!AutoLoader_RET_ARM) {
				strMsg = getManualErrorMessage(AL_HAND_FORWARD);
				//			} else if (AutoLoader_Sensing_Block) {
			} else if (bUsingAutoloaderHandExtendSensor && AutoLoader_Sensing_Block) {
				strMsg = getManualErrorMessage(AL_HAND_SENSING_ITEM);
			} else {
				return TRUE;
			}
			break;
							 }
		case MANUAL_STEP_09:
			if ( AutoLoader_RET_ARM) {
				strMsg = getManualErrorMessage(AL_HAND_BACKWARD);
// 			} else if (!AutoLoader_PNC_Sensing_Item) {
// 				strMsg = getManualErrorMessage(XY_GRIPPER_NOT_SENSING_ITEM);
// 			} else if (!AutoLoader_PNC_Gripper_Up) {
// 				strMsg = getManualErrorMessage(XY_GRIPPER_DOWN);
			} else if (AutoLoader_Sensing_Block) {
				strMsg = getManualErrorMessage(AL_HAND_SENSING_ITEM);
			} else {
				return TRUE;
			}
			break;
		case MANUAL_STEP_10:
			if (!AutoLoader_ROT_ARM_ToCassette) {
				strMsg = getManualErrorMessage(AL_HAND_FACE_WORKSPACE);
			} else if (!AutoLoader_RET_ARM) {
				strMsg = getManualErrorMessage(AL_HAND_FORWARD);
			} else if (!AutoLoader_Sensing_Block) {
				strMsg = getManualErrorMessage(AL_HAND_NOT_SENSING_ITEM);
			} else {
				return TRUE;
			}
			break;
	}

	WriteLog_EXT( strMsg );
	CMsgDlgThread::GetInstance()->Show(CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
	CMsgDlgThread::GetInstance()->Wait();

	return FALSE;
}

CString CSetupAutoLoaderManualPage2Dlg::getManualErrorMessage(MANUAL_STEP_ERR manualStepErr)
{
	CString errMsg;
	switch (manualStepErr) {
		case AL_HAND_FACE_CASSETTE:
			return CString(_T("AutoLoader hand is facing the cassette. Please check orientation of the hand."));
		case AL_HAND_FACE_WORKSPACE:
			return CString(_T("AutoLoader hand is facing the workspace. Please check orientation of the hand."));
		case AL_HAND_FORWARD:
			return CString(_T("AutoLoader hand is at the forward position. Please pull in the hand before proceeding."));
		case AL_HAND_BACKWARD:
			return CString(_T("AutoLoader hand is at the backward position. Please pull out the hand before proceeding."));
		case AL_HAND_SENSING_ITEM:
			return CString(_T("There is an item inside the AutoLoader hand. Please clear the item before proceeding."));
		case AL_HAND_NOT_SENSING_ITEM:
			return CString(_T("There is no item inside the AutoLoader hand. Please get the item before proceeding."));

		case XY_GRIPPER_SENSING_ITEM:
			return CString(_T("There is an item inside the XY Gripper. Please clear the item before proceeding."));
		case XY_GRIPPER_NOT_SENSING_ITEM:
			return CString(_T("There is no item inside the XY Gripper. Please get the item before proceeding."));
		case XY_GRIPPER_UP:
			return CString(_T("XY gripper is in its UP position. Please check the state of the grippper before proceeding."));
		case XY_GRIPPER_DOWN:
			return CString(_T("XY gripper is in its DOWN position. Please check the state of the grippper before proceeding."));
		case XY_GRIPPER_GRIP:
			return CString(_T("XY gripper is in its GRIP position. Please UNGRIP the grippper before proceeding."));
		case XY_GRIPPER_UNGRIP:
			return CString(_T("XY gripper is in its UNGRIP position. Please GRIP the grippper before proceeding."));
		case XY_GRIPPER_NOT_IN_EXCHANGE_POSITION:
			return CString(_T("XY gripper is not at the exchange position. Please check the position of the grippper before proceeding."));

		case WS_SENSING_ITEM:
			return CString(_T("There is an item inside the Work Space. Please clear the item before proceeding."));
		case WS_NOT_SENSING_ITEM:
			return CString(_T("There is no item inside the Work Space. Please get the item before proceeding."));
	}

	return CString(_T("Unknown Error"));
}

void CSetupAutoLoaderManualPage2Dlg::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent == 1)
	{
		KillTimer(1); 

		update_button_state();

		if (IsWindowVisible())
		{
			SetTimer(1, 200, NULL);	
		}
	}

	CDialogListPage::OnTimer(nIDEvent);
}

void CSetupAutoLoaderManualPage2Dlg::update_button_state()
{
	static int PREV_BTN_STATE = -1;
	int	curr_btn_state = 1; 
	BOOL bEnable = FALSE;

	BOOL c1 = pa::PPAStatus->GetRunMode() != pa::RUNMODE_STOP;	// running
	BOOL c2 = pa::PPAStatus->GetPAStatus()->nRunStatus != pa::PA_RUN_STATUS_IDLE;	// running 
	BOOL c3 = pa::PPAStatus->GetPAStatus()->nServoHomeState != 1;	// not ready 
//	BOOL c4 = !theApp.IsMotorStop();	// running 
	BOOL c4 = !theApp.MotionDone(TRUE);

	TRACE(_T("%d %d %d %d\n"), c1, c2, c3, c4);
	curr_btn_state = (c1 || c2 || c3 || c4) ? 0 : 1;

	if (PREV_BTN_STATE != curr_btn_state)
	{
		PREV_BTN_STATE = curr_btn_state; 
		bEnable = (curr_btn_state == 0) ? FALSE : TRUE;

		cboSelBlockNo_.EnableWindow(bEnable);
		((CButton *)GetDlgItem(IDC_BUTTON_STEP_01))->EnableWindow( bEnable );
		((CButton *)GetDlgItem(IDC_BUTTON_STEP_02))->EnableWindow( bEnable );
		((CButton *)GetDlgItem(IDC_BUTTON_STEP_03))->EnableWindow( bEnable );
		((CButton *)GetDlgItem(IDC_BUTTON_STEP_04))->EnableWindow( bEnable );
		((CButton *)GetDlgItem(IDC_BUTTON_STEP_05))->EnableWindow( bEnable );
		((CButton *)GetDlgItem(IDC_BUTTON_STEP_06))->EnableWindow( bEnable );
		((CButton *)GetDlgItem(IDC_BUTTON_STEP_07))->EnableWindow( bEnable );
		((CButton *)GetDlgItem(IDC_BUTTON_STEP_08))->EnableWindow( bEnable );
		((CButton *)GetDlgItem(IDC_BUTTON_STEP_09))->EnableWindow( bEnable );
		((CButton *)GetDlgItem(IDC_BUTTON_STEP_10))->EnableWindow( bEnable );
	}
}

//////////////////////////////////////////////////////////////////////////
// Autoloader 롱런 테스트 p
#include "AutoloaderLongRunTestDlg.h"
void CSetupAutoLoaderManualPage2Dlg::OnBnClickedButtonAlTest()
{
	CAutoloaderLongRunTestDlg dlg;
	dlg.DoModal();
}

