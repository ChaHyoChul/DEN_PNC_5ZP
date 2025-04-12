// SetupAutoLoaderManualPage1Dlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "SetupAutoLoaderManualPage1Dlg.h"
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

#define MOTION_DONE_OR_ERR_CHECK()			\
	while( TRUE ) {							\
		if( theApp.MotionDone(TRUE) ) {		\
			break;							\
		}									\
		if( pa::PPAStatus->GetRunMode() == pa::RUNMODE_ERROR ) {	\
			HIDE_CONFIRM_DIALOG()	\
			return;	\
		}	\
		Sleep(100);	\
	}	\
	Sleep(500);	\
	if( pa::PPAStatus->GetRunMode() == pa::RUNMODE_ERROR ) {	\
		HIDE_CONFIRM_DIALOG()	\
		return;	\
	}	\

//////////////////////////////////////////////////////////////////////////
// CSetupAutoLoaderManualPage1Dlg 대화 상자입니다.

IMPLEMENT_DYNCREATE(CSetupAutoLoaderManualPage1Dlg, CDialogListPage)

CSetupAutoLoaderManualPage1Dlg::CSetupAutoLoaderManualPage1Dlg(CWnd* pParent /*=NULL*/)
	: CDialogListPage(CSetupAutoLoaderManualPage1Dlg::IDD, pParent)
{
	pTitleBar_ALRManual_ = NULL;
	pTitleBar_XYRManual_ = NULL;
}

CSetupAutoLoaderManualPage1Dlg::~CSetupAutoLoaderManualPage1Dlg()
{
}

void CSetupAutoLoaderManualPage1Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogListPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_SLOT_INDEX, cboSelBlockNo_);
}

//////////////////////////////////////////////////////////////////////////

void CSetupAutoLoaderManualPage1Dlg::StartPageWork()
{
	nPREV_BARCODE_ = -1;
	reset_block_select_combobox();

	SetTimer(1, 200, NULL);
}

void CSetupAutoLoaderManualPage1Dlg::StopPageWork()
{
	KillTimer(1);
}

void CSetupAutoLoaderManualPage1Dlg::UpdatePage()
{

}

// 블록의 개수에 맞게 Combobox의 항목 개수를 업데이트 한다 
void CSetupAutoLoaderManualPage1Dlg::reset_block_select_combobox()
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
BEGIN_MESSAGE_MAP(CSetupAutoLoaderManualPage1Dlg, CDialogListPage)
	ON_WM_DESTROY()
	ON_WM_CTLCOLOR()
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BUTTON_ALR_SLOT_POSITION, &CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlrSlotPosition)
	ON_BN_CLICKED(IDC_BUTTON_ALR_EXCHANGE_POSITION, &CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlrExchangePosition)
	ON_BN_CLICKED(IDC_BUTTON_ALR_BLOCK_SENSING_POSITION, &CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlrBlockSensingPosition)
	ON_BN_CLICKED(IDC_BUTTON_BARCODE_SENSING_POSITION, &CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonBarcodeSensingPosition)
	ON_BN_CLICKED(IDC_BUTTON_ALR_DOOR_OPEN, &CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlrDoorOpen)
	ON_BN_CLICKED(IDC_BUTTON_ALR_DOOR_CLOSE, &CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlrDoorClose)
	ON_BN_CLICKED(IDC_BUTTON_ALR_GRIPPER_GRIP, &CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlrGripperGrip)
	ON_BN_CLICKED(IDC_BUTTON_ALR_GRIPPER_UNGRIP, &CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlrGripperUngrip)
	ON_BN_CLICKED(IDC_BUTTON_ALR_HAND_FORWARD, &CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlrHandForward)
	ON_BN_CLICKED(IDC_BUTTON_ALR_HAND_BACKWARD, &CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlrHandBackward)
	ON_BN_CLICKED(IDC_BUTTON_ALR_ROTATE_CASSETTE, &CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlrRotateCassette)
	ON_BN_CLICKED(IDC_BUTTON_ALR_ROTATE_XYSTATE, &CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlrRotateXystate)
	ON_BN_CLICKED(IDC_BUTTON_AL_BARCODE, &CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlBarcode)
	ON_BN_CLICKED(IDC_BUTTON_XYS_MOVE_EXCHANGING_POS, &CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonXysMoveExchangingPos)
	ON_BN_CLICKED(IDC_BUTTON_XYS_MOVE_MACHINING_POS, &CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonXysMoveMachiningPos)
	ON_BN_CLICKED(IDC_BUTTON_XYS_GRIPPER_GRIP, &CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonXysGripperGrip)
	ON_BN_CLICKED(IDC_BUTTON_XYS_GRIPPER_UNGRIP_, &CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonXysGripperUngrip)
	ON_BN_CLICKED(IDC_BUTTON_XYS_GRIPPER_UP, &CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonXysGripperUp)
	ON_BN_CLICKED(IDC_BUTTON_XYS_GRIPPER_DOWN, &CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonXysGripperDown)
	ON_BN_CLICKED(IDC_BUTTON_XYS_GRIPPER_TO_CASSETTE, &CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonXysGripperToCassette)
	ON_BN_CLICKED(IDC_BUTTON_XYS_GRIPPER_TO_WORKSPACE, &CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonXysGripperToWorkspace)
	ON_BN_CLICKED(IDC_BUTTON_WORK_SPACE_BLOCK_CLAMP, &CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonWorkSpaceBlockClamp)
	ON_BN_CLICKED(IDC_BUTTON_WORK_SPACE_BLOCK_UNCLAMP, &CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonWorkSpaceBlockUnclamp)
	ON_BN_CLICKED(IDC_BUTTON_ALR_ARM_FORWARD, &CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlrArmForward)
	ON_BN_CLICKED(IDC_BUTTON_ALR_ARM_BACKWARD2, &CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlrArmBackward2)
	ON_BN_CLICKED(IDC_BUTTON_ALR_EXCHANGE_POSITION_HOLDER_RETURN, &CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlrExchangePositionHolderReturn)
	ON_BN_CLICKED(IDC_BUTTON_ALR_FIRST_SLOT_POSITION, &CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlrFirstSlotPosition)
	ON_BN_CLICKED(IDC_BUTTON_ALR_AUTOKOADER_INIT_POSITION, &CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlrAutokoaderInitPosition)
END_MESSAGE_MAP()

//////////////////////////////////////////////////////////////////////////
// CSetupAutoLoaderManualPage1Dlg 메시지 처리기입니다.

BOOL CSetupAutoLoaderManualPage1Dlg::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE))
		return TRUE;

	return CDialogListPage::PreTranslateMessage(pMsg);
}

BOOL CSetupAutoLoaderManualPage1Dlg::OnInitDialog()
{
	CDialogListPage::OnInitDialog();

	CRect	rcTemp;
	GetClientRect( &CUIrectSALM );
	MoveWindow(0,0,895, 457);
	GetClientRect( &rcTemp );

	brhBkgnd_.CreateSolidBrush( pa::CLR_SETUP_AUTOLOADER );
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
		0, 0, FW_BOLD, //FW_NORMAL, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") ); //_T("Courier New") ); //_T("MS Sans Serif") );

	init_repos_control();
	init_font_control();
	init_titlebar_wnd();
	init_sensor_state_wnd();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CSetupAutoLoaderManualPage1Dlg::OnDestroy()
{
	brhBkgnd_.DeleteObject();
	fntOperButton_.DeleteObject();
	fntEdit_.DeleteObject();

	if (pTitleBar_ALRManual_ != NULL) {
		pTitleBar_ALRManual_->DestroyWindow();
		delete pTitleBar_ALRManual_;
		pTitleBar_ALRManual_ = NULL;
	}
	if (pTitleBar_XYRManual_ != NULL) {
		pTitleBar_XYRManual_->DestroyWindow();
		delete pTitleBar_XYRManual_;
		pTitleBar_XYRManual_ = NULL;
	}

	CDialogListPage::OnDestroy();
}

void CSetupAutoLoaderManualPage1Dlg::init_repos_control()
{
	CRect	recbutton; 

	hcutil::reposstatic((CStatic*)GetDlgItem(IDC_STATIC_TITLE_AL_ROBOT), this, &recbutton, &CUIrectSALM);
	hcutil::reposstatic((CStatic*)GetDlgItem(IDC_STATIC_TITLE_XY_ROBOT), this, &recbutton, &CUIrectSALM);

	// reposition 
	hcutil::reposstatic((CStatic*)GetDlgItem(IDC_STATIC_SLOT_INDEX), this, &recbutton, &CUIrectSALM);
	hcutil::reposcombo((CComboBox*)GetDlgItem(IDC_COMBO_SLOT_INDEX), this, &recbutton, &CUIrectSALM);

	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_ALR_SLOT_POSITION), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_ALR_EXCHANGE_POSITION), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_ALR_BLOCK_SENSING_POSITION), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_BARCODE_SENSING_POSITION), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_ALR_DOOR_OPEN), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_ALR_DOOR_CLOSE), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_ALR_GRIPPER_GRIP), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_ALR_GRIPPER_UNGRIP), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_ALR_HAND_FORWARD), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_ALR_HAND_BACKWARD), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_ALR_ROTATE_CASSETTE), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_ALR_ROTATE_XYSTATE), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_AL_BARCODE), this, &recbutton, &CUIrectSALM);
	hcutil::reposedit( (CEdit*)GetDlgItem(IDC_EDIT_AL_BARCODE), this, &recbutton, &CUIrectSALM);

	hcutil::reposstatic( (CStatic*)GetDlgItem(IDC_STATIC_ALR_DOOR_OPEN), this, &recbutton, &CUIrectSALM);
	hcutil::reposstatic( (CStatic*)GetDlgItem(IDC_STATIC_ALR_DOOR_CLOSE), this, &recbutton, &CUIrectSALM);
	hcutil::reposstatic( (CStatic*)GetDlgItem(IDC_STATIC_ALR_GRIPPER_GRIP), this, &recbutton, &CUIrectSALM);
	hcutil::reposstatic( (CStatic*)GetDlgItem(IDC_STATIC_ALR_EXIST_BLOCK), this, &recbutton, &CUIrectSALM);
	hcutil::reposstatic( (CStatic*)GetDlgItem(IDC_STATIC_ALR_GRIPPER_UNGRIP), this, &recbutton, &CUIrectSALM);
	hcutil::reposstatic( (CStatic*)GetDlgItem(IDC_STATIC_ALR_HAND_FORWARD), this, &recbutton, &CUIrectSALM);
	hcutil::reposstatic( (CStatic*)GetDlgItem(IDC_STATIC_ALR_HAND_BACKWARD), this, &recbutton, &CUIrectSALM);
	hcutil::reposstatic( (CStatic*)GetDlgItem(IDC_STATIC_ALR_ROTATE_CASSETTE), this, &recbutton, &CUIrectSALM);
	hcutil::reposstatic( (CStatic*)GetDlgItem(IDC_STATIC_ALR_ROTATE_XYSTAGE), this, &recbutton, &CUIrectSALM);

	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_XYS_MOVE_EXCHANGING_POS), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_ALR_EXCHANGE_POSITION_HOLDER_RETURN), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_XYS_MOVE_MACHINING_POS), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_XYS_GRIPPER_GRIP), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_XYS_GRIPPER_UNGRIP_), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_XYS_GRIPPER_UP), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_XYS_GRIPPER_DOWN), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_XYS_GRIPPER_TO_CASSETTE), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_XYS_GRIPPER_TO_WORKSPACE), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_WORK_SPACE_BLOCK_CLAMP), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_WORK_SPACE_BLOCK_UNCLAMP), this, &recbutton, &CUIrectSALM);

	hcutil::reposstatic( (CStatic*)GetDlgItem(IDC_STATIC_XYS_GRIPPER_GRIP), this, &recbutton, &CUIrectSALM);
	hcutil::reposstatic( (CStatic*)GetDlgItem(IDC_STATIC_XYS_GRIPPER_UNGRIP), this, &recbutton, &CUIrectSALM);
	hcutil::reposstatic( (CStatic*)GetDlgItem(IDC_STATIC_XYS_GRIPPER_UP), this, &recbutton, &CUIrectSALM);
	hcutil::reposstatic( (CStatic*)GetDlgItem(IDC_STATIC_XYS_GRIPPER_DOWN), this, &recbutton, &CUIrectSALM);
	hcutil::reposstatic( (CStatic*)GetDlgItem(IDC_STATIC_XYS_GRIPPER_TO_CASSETTE), this, &recbutton, &CUIrectSALM);
	hcutil::reposstatic( (CStatic*)GetDlgItem(IDC_STATIC_XYS_GRIPPER_TO_WORKSPACE), this, &recbutton, &CUIrectSALM);

	hcutil::reposstatic( (CStatic*)GetDlgItem(IDC_STATIC_ALR_ARM_FORWARD), this, &recbutton, &CUIrectSALM);	
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_ALR_ARM_FORWARD), this, &recbutton, &CUIrectSALM);
	hcutil::reposstatic( (CStatic*)GetDlgItem(IDC_STATIC_ALR_ARM_BACKWARD), this, &recbutton, &CUIrectSALM);	
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_ALR_ARM_BACKWARD2), this, &recbutton, &CUIrectSALM);

	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_ALR_FIRST_SLOT_POSITION), this, &recbutton, &CUIrectSALM);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_ALR_AUTOKOADER_INIT_POSITION), this, &recbutton, &CUIrectSALM);
}

void CSetupAutoLoaderManualPage1Dlg::init_font_control()
{
	((CStatic*)GetDlgItem(IDC_STATIC_SLOT_INDEX))->SetFont(&fntEdit_, TRUE);
	((CComboBox*)GetDlgItem(IDC_COMBO_SLOT_INDEX))->SetFont(&fntEdit_, TRUE);

	((CButton*)GetDlgItem(IDC_BUTTON_ALR_SLOT_POSITION))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_ALR_EXCHANGE_POSITION))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_ALR_EXCHANGE_POSITION_HOLDER_RETURN))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_ALR_BLOCK_SENSING_POSITION))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_BARCODE_SENSING_POSITION))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_ALR_DOOR_OPEN))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_ALR_DOOR_CLOSE))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_ALR_GRIPPER_GRIP))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_ALR_GRIPPER_UNGRIP))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_ALR_HAND_FORWARD))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_ALR_HAND_BACKWARD))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_ALR_ROTATE_CASSETTE))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_ALR_ROTATE_XYSTATE))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_AL_BARCODE))->SetFont(&fntOperButton_, TRUE);
	
	((CEdit*)GetDlgItem(IDC_EDIT_AL_BARCODE))->SetFont(&fntEdit_, TRUE);

	((CButton*)GetDlgItem(IDC_BUTTON_XYS_MOVE_EXCHANGING_POS))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_XYS_MOVE_MACHINING_POS))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_XYS_GRIPPER_GRIP))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_XYS_GRIPPER_UNGRIP_))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_XYS_GRIPPER_UP))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_XYS_GRIPPER_DOWN))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_XYS_GRIPPER_TO_CASSETTE))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_XYS_GRIPPER_TO_WORKSPACE))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_WORK_SPACE_BLOCK_CLAMP))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_WORK_SPACE_BLOCK_UNCLAMP))->SetFont(&fntOperButton_, TRUE);

	((CButton*)GetDlgItem(IDC_BUTTON_ALR_ARM_FORWARD))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_ALR_ARM_BACKWARD2))->SetFont(&fntOperButton_, TRUE);

	((CButton*)GetDlgItem(IDC_BUTTON_ALR_FIRST_SLOT_POSITION))->SetFont(&fntOperButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_ALR_AUTOKOADER_INIT_POSITION))->SetFont(&fntOperButton_, TRUE);
}

void CSetupAutoLoaderManualPage1Dlg::init_titlebar_wnd()
{
	CRect rcTemp;

	hcutil::GetControlPos(IDC_STATIC_TITLE_AL_ROBOT, this, &rcTemp, TRUE);
	pTitleBar_ALRManual_ = new CTitleBarWnd();
	ASSERT( pTitleBar_ALRManual_ );
	pTitleBar_ALRManual_->InitResource( CString( _T("AutoLoader Manual Operation")), pa::CLR_SETUP_AUTOLOADER, RGB(32, 32, 32), RGB(32, 32, 32), CSize(8, 16) );
	pTitleBar_ALRManual_->Create( this, rcTemp, IDC_STATIC_TITLE_AL_ROBOT );

	hcutil::GetControlPos( IDC_STATIC_TITLE_XY_ROBOT, this, &rcTemp, TRUE );
	pTitleBar_XYRManual_ = new CTitleBarWnd();
	ASSERT( pTitleBar_XYRManual_ );
	pTitleBar_XYRManual_->InitResource( CString( _T("X-Y Stage Manual Operation")), pa::CLR_SETUP_AUTOLOADER, RGB(32, 32, 32), RGB(32, 32, 32), CSize(8, 16) );
	pTitleBar_XYRManual_->Create( this, rcTemp, IDC_STATIC_TITLE_XY_ROBOT );
}

void CSetupAutoLoaderManualPage1Dlg::init_sensor_state_wnd()
{
	nSS_ID[SS_ALR_DOOR_OPEN]		= IDC_STATIC_ALR_DOOR_OPEN; 
	nSS_ID[SS_ALR_DOOR_CLOSE]		= IDC_STATIC_ALR_DOOR_CLOSE; 
	nSS_ID[SS_ALR_GRIPPER_GRIP]		= IDC_STATIC_ALR_GRIPPER_GRIP; 
	nSS_ID[SS_ALR_GRIPPER_UNGRIP]	= IDC_STATIC_ALR_GRIPPER_UNGRIP; 
	nSS_ID[SS_ALR_HAND_FORWARD]		= IDC_STATIC_ALR_HAND_FORWARD; 
	nSS_ID[SS_ALR_HAND_BACKWARD]	= IDC_STATIC_ALR_HAND_BACKWARD; 
	nSS_ID[SS_ALR_ROTATE_CASSETTE]	= IDC_STATIC_ALR_ROTATE_CASSETTE; 
	nSS_ID[SS_ALR_ROTATE_XYSTAGE]	= IDC_STATIC_ALR_ROTATE_XYSTAGE; 
	nSS_ID[SS_XYS_GRIPPER_GRIP]		= IDC_STATIC_XYS_GRIPPER_GRIP;		//	IDC_BUTTON_XYS_GRIPPER_GRIP; 
	nSS_ID[SS_XYS_GRIPPER_UNGRIP]	= IDC_STATIC_XYS_GRIPPER_UNGRIP;	//	IDC_BUTTON_XYS_GRIPPER_UNGRIP_; 
	nSS_ID[SS_XYS_GRIPPER_UP]		= IDC_STATIC_XYS_GRIPPER_UP;		//	IDC_BUTTON_XYS_GRIPPER_UP; 
	nSS_ID[SS_XYS_GRIPPER_DOWN]		= IDC_STATIC_XYS_GRIPPER_DOWN;		//	IDC_BUTTON_XYS_GRIPPER_DOWN; 
	nSS_ID[SS_XYS_GRIPPER_TO_CASSETTE] = IDC_STATIC_XYS_GRIPPER_TO_CASSETTE;
	nSS_ID[SS_XYS_GRIPPER_TO_WORKSPACE]= IDC_STATIC_XYS_GRIPPER_TO_WORKSPACE;
	nSS_ID[SS_ALR_GRIP_EXIST_BLOCK]	= IDC_STATIC_ALR_EXIST_BLOCK; 

	nSS_ID[SS_ALR_ARM_FORWORD] = IDC_STATIC_ALR_ARM_FORWARD; 
	nSS_ID[SS_ALR_ARM_BACKWARD]= IDC_STATIC_ALR_ARM_BACKWARD;

	CRect rcTemp;
	BOOL bReverseSignal[] = {
		FALSE, FALSE, FALSE, FALSE, FALSE, 
		FALSE, FALSE, FALSE, FALSE, 
		FALSE, FALSE, FALSE, FALSE, 
		FALSE, FALSE, 
		FALSE, FALSE
	};

	//////////////////////////////////////////////////////////////////////////

	for( int i = 0; i<SS_NUM; i++ ) {
		hcutil::GetControlPos(  nSS_ID[i], this, &rcTemp, TRUE );
		pSensorStateWnd_[i] = new CSensorStateWnd();
		ASSERT( pSensorStateWnd_[i] );
		pSensorStateWnd_[i]->Create( this, rcTemp, bReverseSignal[i] );
		pSensorStateWnd_[i]->SetWindowPos( &wndTop, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE );
	}

	pSensorStateWnd_[SS_XYS_GRIPPER_GRIP]->ShowWindow(SW_HIDE);
	pSensorStateWnd_[SS_XYS_GRIPPER_UNGRIP]->ShowWindow(SW_HIDE);
	pSensorStateWnd_[SS_XYS_GRIPPER_UP]->ShowWindow(SW_HIDE);
	pSensorStateWnd_[SS_XYS_GRIPPER_DOWN]->ShowWindow(SW_HIDE);
	pSensorStateWnd_[SS_XYS_GRIPPER_TO_CASSETTE]->ShowWindow(SW_HIDE);
	pSensorStateWnd_[SS_XYS_GRIPPER_TO_WORKSPACE]->ShowWindow(SW_HIDE);
}

HBRUSH CSetupAutoLoaderManualPage1Dlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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
	}

	return hbr;
}

void CSetupAutoLoaderManualPage1Dlg::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent == 1)
	{
		KillTimer(1);

		update_sensor_state();
		update_button_state();
		update_barcode_state();

		if (IsWindowVisible())
		{
			SetTimer(1, 200, NULL);
		}
	}

	CDialogListPage::OnTimer(nIDEvent);
}

void CSetupAutoLoaderManualPage1Dlg::update_sensor_state()
{
	static int OFF = 0;
	static int PREV_STATE[SS_NUM] = { -1, -1, -1, -1,  -1, -1, -1, -1,  -1, -1, -1, -1,  -1, -1, -1, -1, -1 };
	static int* REF_DATA[SS_NUM] = 
	{
		&(pa::PPAStatus->GetPAStatus()->bInput[pa::IN20022_SideDoorOpen]), // _AutoLoader_PNC_Door_Open]), 
		&(pa::PPAStatus->GetPAStatus()->bInput[pa::IN20023_SideDoorClose]), 
		//&(pa::PPAStatus->GetPAStatus()->bInput[pa::IN20028_AutoLoader_BlockExitCheck]), // _AutoLoader_Sensing_Block]), 
		&(pa::PPAStatus->GetPAStatus()->bInput[pa::IN20026_Autoloader_Hand_GripperGrip]),
		&(pa::PPAStatus->GetPAStatus()->bInput[pa::IN20027_Autoloader_Hand_GripperUngrip]), // _AutoLoader_Gripper_Ungrip]), 
		&(pa::PPAStatus->GetPAStatus()->bInput[pa::IN20024_AutoLoader_Hand_Backword]), // _AutoLoader_RET_ARM]),
		&(pa::PPAStatus->GetPAStatus()->bInput[pa::IN20025_AutoLoader_Hand_Forword]), // _AutoLoader_EXT_ARM]),
		&(pa::PPAStatus->GetPAStatus()->bInput[pa::IN20029_AutoLoader_ROT_ToCassette]), // _AutoLoader_ROT_ARM_ToCassette]), 
		&(pa::PPAStatus->GetPAStatus()->bInput[pa::IN20030_AutoLoader_ROT_ToPNC]), // AutoLoader_ROT_ARM_ToPNC]), 		
		&OFF, // &(pa::PPAStatus->GetPAStatus()->bInput[pa::IN20018_AutoLoader_PNC_Gripper_Grip]), 
		&OFF, // &(pa::PPAStatus->GetPAStatus()->bInput[pa::IN20019_AutoLoader_PNC_Gripper_Ungrip]), 
		&OFF, // &(pa::PPAStatus->GetPAStatus()->bInput[pa::IN20020_AutoLoader_PNC_Gripper_Up]), 
		&OFF, // &(pa::PPAStatus->GetPAStatus()->bInput[pa::IN20021_AutoLoader_PNC_Gripper_Down]), 
		&OFF, // &(pa::PPAStatus->GetPAStatus()->bInput[pa::IN20012_VacuumSelectRoom_]),		// 5Z는 Vacuum select, 5AWC는 Z축 Rotate
		&OFF, // &(pa::PPAStatus->GetPAStatus()->bInput[pa::IN20011_VacuumSelectSpindle_]),	//
		&(pa::PPAStatus->GetPAStatus()->bInput[pa::IN20028_AutoLoader_BlockExitCheck]), 
		&(pa::PPAStatus->GetPAStatus()->bInput[pa::IN20021_AutoLoader_Arm_Forword]), 
		&(pa::PPAStatus->GetPAStatus()->bInput[pa::IN20020_AutoLoader_Arm_Backword]) 
	};
	int curr_state[SS_NUM];

	for( int i = 0; i<SS_NUM; i++ ) 
	{
		if( PREV_STATE[i] != *REF_DATA[i] ) 
		{
			PREV_STATE[i] = *REF_DATA[i];
			pSensorStateWnd_[i]->SetState( (CSensorStateWnd::EN_STATE)PREV_STATE[i] );
		}
	}
}

void CSetupAutoLoaderManualPage1Dlg::update_button_state()
{
	static int PREV_BTN_STATE = -1; 
	int		curr_btn_state = 0;
	BOOL	bEnable = FALSE;

	BOOL c1 = pa::PPAStatus->GetRunMode() != pa::RUNMODE_STOP;
	BOOL c2 = pa::PPAStatus->GetPAStatus()->nRunStatus != pa::PA_RUN_STATUS_IDLE;
	BOOL c3 = pa::PPAStatus->GetPAStatus()->nServoHomeState != 1;
	BOOL c4 = FALSE; //theApp.IsMotorStop();	// running 

	curr_btn_state = (c1 || c2 || c3 || c4) ? 0 : 1; 

	if (PREV_BTN_STATE != curr_btn_state)
	{
		PREV_BTN_STATE = curr_btn_state;
		bEnable = (curr_btn_state == 0) ? FALSE : TRUE;

		cboSelBlockNo_.EnableWindow(bEnable);
		((CButton*)GetDlgItem(IDC_BUTTON_ALR_SLOT_POSITION))->EnableWindow(bEnable);
		((CButton*)GetDlgItem(IDC_BUTTON_ALR_EXCHANGE_POSITION))->EnableWindow(bEnable);
		((CButton*)GetDlgItem(IDC_BUTTON_ALR_EXCHANGE_POSITION_HOLDER_RETURN))->EnableWindow(bEnable);
		((CButton*)GetDlgItem(IDC_BUTTON_ALR_BLOCK_SENSING_POSITION))->EnableWindow(bEnable);
		((CButton*)GetDlgItem(IDC_BUTTON_BARCODE_SENSING_POSITION))->EnableWindow(bEnable);
		((CButton*)GetDlgItem(IDC_BUTTON_ALR_DOOR_OPEN))->EnableWindow(bEnable);
		((CButton*)GetDlgItem(IDC_BUTTON_ALR_DOOR_CLOSE))->EnableWindow(bEnable);
		((CButton*)GetDlgItem(IDC_BUTTON_ALR_GRIPPER_GRIP))->EnableWindow(bEnable);
		((CButton*)GetDlgItem(IDC_BUTTON_ALR_GRIPPER_UNGRIP))->EnableWindow(bEnable);
		((CButton*)GetDlgItem(IDC_BUTTON_ALR_HAND_FORWARD))->EnableWindow(bEnable);
		((CButton*)GetDlgItem(IDC_BUTTON_ALR_HAND_BACKWARD))->EnableWindow(bEnable);
		((CButton*)GetDlgItem(IDC_BUTTON_ALR_ROTATE_CASSETTE))->EnableWindow(bEnable);
		((CButton*)GetDlgItem(IDC_BUTTON_ALR_ROTATE_XYSTATE))->EnableWindow(bEnable);
		((CButton*)GetDlgItem(IDC_BUTTON_AL_BARCODE))->EnableWindow(bEnable);

		((CButton*)GetDlgItem(IDC_BUTTON_XYS_MOVE_EXCHANGING_POS))->EnableWindow(bEnable);
		((CButton*)GetDlgItem(IDC_BUTTON_XYS_MOVE_MACHINING_POS))->EnableWindow(bEnable);
		((CButton*)GetDlgItem(IDC_BUTTON_XYS_GRIPPER_GRIP))->EnableWindow(bEnable);
		((CButton*)GetDlgItem(IDC_BUTTON_XYS_GRIPPER_UNGRIP_))->EnableWindow(bEnable);
		((CButton*)GetDlgItem(IDC_BUTTON_XYS_GRIPPER_UP))->EnableWindow(bEnable);
		((CButton*)GetDlgItem(IDC_BUTTON_XYS_GRIPPER_DOWN))->EnableWindow(bEnable);

		((CButton*)GetDlgItem(IDC_BUTTON_ALR_ARM_FORWARD))->EnableWindow(bEnable);
		((CButton*)GetDlgItem(IDC_BUTTON_ALR_ARM_BACKWARD2))->EnableWindow(bEnable);

		((CButton*)GetDlgItem(IDC_BUTTON_ALR_FIRST_SLOT_POSITION))->EnableWindow(bEnable);
		((CButton*)GetDlgItem(IDC_BUTTON_ALR_AUTOKOADER_INIT_POSITION))->EnableWindow(bEnable);

		if (pa::MODEL_INFO.IsUsingXYStageGripperRotate() == 1) {
			((CButton*)GetDlgItem(IDC_BUTTON_XYS_GRIPPER_TO_CASSETTE))->EnableWindow(bEnable);
			((CButton*)GetDlgItem(IDC_BUTTON_XYS_GRIPPER_TO_WORKSPACE))->EnableWindow(bEnable);
		}
		else {
			((CButton*)GetDlgItem(IDC_BUTTON_XYS_GRIPPER_TO_CASSETTE))->EnableWindow(FALSE);
			((CButton*)GetDlgItem(IDC_BUTTON_XYS_GRIPPER_TO_WORKSPACE))->EnableWindow(FALSE);
		}
		((CButton*)GetDlgItem(IDC_BUTTON_WORK_SPACE_BLOCK_CLAMP))->EnableWindow(bEnable);
		((CButton*)GetDlgItem(IDC_BUTTON_WORK_SPACE_BLOCK_UNCLAMP))->EnableWindow(bEnable);
	}

	// 현재 위치에 따라 hand forword 버튼의 상태를 변경 한다 
	if (curr_btn_state == 1)
	{
		double	first_pos = pa::PAutoLoader->GetTeachingPoint( pa::AUTOLOADER_TP_FIRST_BLOCK_POS ) - pa::PAutoLoader->GetTeachingPoint( pa::AUTOLOADER_TP_GETPUT_DN_STROKE );
		double	block_pitch = pa::PAutoLoader->GetTeachingPoint( pa::AUTOLOADER_TP_BLOCK_PITCH );
		double	jump_pitch = pa::PAutoLoader->GetTeachingPoint( pa::AUTOLOADER_TP_SLOT_JUMP_DIST );
		int		jump_index = (int)(pa::PAutoLoader->GetTeachingPoint( pa::AUTOLOADER_TP_SLOT_JUMP_NUMBER ));
		double	z_pos = pa::PPAStatus->GetPAStatus()->fAutoLoaderPosition;

		bEnable = FALSE;

		for( int i = 0; i<pa::PAutoLoader->GetNumBlock(); i++ ) {
			double pos = first_pos + (block_pitch * i) + (( i >= jump_index ) ? jump_pitch : 0.0);
			if( z_pos > pos-2.5 && z_pos < pos+2.5 ) {
				bEnable = TRUE;
				break;
			}
		}
		
		// 20241125 
		if (bEnable == FALSE)
		{
			double fStart = pa::PAutoLoader->GetTeachingPoint(pa::AUTOLOADER_TP_ROTATION_POS);
			double fGetPut_Down_Strock = pa::PAutoLoader->GetTeachingPoint(pa::AUTOLOADER_TP_GETPUT_DN_STROKE);
			double	z_pos = pa::PPAStatus->GetPAStatus()->fAutoLoaderPosition;

			if (z_pos < (fStart + 1.0) && z_pos > (fStart - fGetPut_Down_Strock - 1.0)) { 
				bEnable = TRUE; 
			}
		}

		((CButton*)GetDlgItem(IDC_BUTTON_ALR_HAND_FORWARD))->EnableWindow(bEnable);
	}
}


void CSetupAutoLoaderManualPage1Dlg::update_barcode_state()
{
	int nCurrBarcode = pa::PPAStatus->GetThreadState()->nBarcode_Data; 
	
	if (nPREV_BARCODE_ != nCurrBarcode) 
	{
		nPREV_BARCODE_ = nCurrBarcode;
		CString strBarcode;
		strBarcode.Format(_T("%d"), nPREV_BARCODE_);
		((CEdit*)GetDlgItem(IDC_EDIT_AL_BARCODE))->SetWindowText(strBarcode);
	}
}

//////////////////////////////////////////////////////////////////////////

void CSetupAutoLoaderManualPage1Dlg::writeLog(LPCTSTR log_msg)
{
	WriteLog( CLog::TYPE_OPER, 8, log_msg );
}

//////////////////////////////////////////////////////////////////////////

// 선택된 slot 위치로 이동한다 
void CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlrSlotPosition()
{
}

// workspace 교환 위치로 이동한다 
// 20241126 
//	- 현재 위치가 Exchange 위치이면, 방향과 핸드 상태에 관계 없이 이동한다 
void CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlrExchangePosition()
{
	CString strMsg; 

	double fStart = pa::PAutoLoader->GetTeachingPoint(pa::AUTOLOADER_TP_ROTATION_POS);
	double fGetPut_Down_Strock = pa::PAutoLoader->GetTeachingPoint(pa::AUTOLOADER_TP_GETPUT_DN_STROKE);
	double z_pos = pa::PPAStatus->GetPAStatus()->fAutoLoaderPosition;
	BOOL flag = FALSE;

	if (z_pos < (fStart + 1.0) && z_pos > (fStart - fGetPut_Down_Strock - 1.0)) 
	{
		flag = TRUE;
	}

	if (flag == FALSE)
	{
		// 핸드가 카세트를 향하고 있는지?
		if( pa::PPAStatus->GetPAStatus()->bInput[pa::IN20029_AutoLoader_ROT_ToCassette] == 0 ) 
		{
			strMsg.Format( _T("The robot's hand must face the cassette") );
			WriteLog_EXT( strMsg );
			CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
			CMsgDlgThread::GetInstance()->Wait();
			return ;
		}
		//핸드가 접혀 있는지?
		if( pa::PPAStatus->GetPAStatus()->bInput[pa::IN20024_AutoLoader_Hand_Backword]==0 ) 
		{
			// strMsg.Format( _T("핸드가 Forward 상태 입니다") );
			strMsg.Format( _T("the robot hand is forward state") );
			WriteLog_EXT( strMsg );
			CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
			CMsgDlgThread::GetInstance()->Wait();
			return ;
		}
	}

	strMsg.Format( _T("do you want to move to block exchange position ?"));
	SHOW_CONFIRM_DIALOG( strMsg )

	CString strLog;
	strLog.Format( _T("move to block exchange position"));
	writeLog( strLog );

// 	PPNC_IPC_CLIENT->ALR_BlockExchangePosition();	// M792 
// 	Sleep( 500 );
	PPNC_IPC_CLIENT->ALR_BlockExchangePositionHolderReturn();	// M892 
	Sleep( 500 );

	MOTION_DONE_OR_ERR_CHECK()
	HIDE_CONFIRM_DIALOG()
}

void CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlrExchangePositionHolderReturn()
{
	CString strMsg; 

	double fStart = pa::PAutoLoader->GetTeachingPoint(pa::AUTOLOADER_TP_ROTATION_POS);
	double fGetPut_Down_Strock = pa::PAutoLoader->GetTeachingPoint(pa::AUTOLOADER_TP_GETPUT_DN_STROKE);
	double z_pos = pa::PPAStatus->GetPAStatus()->fAutoLoaderPosition;
	BOOL flag = FALSE;

	if (z_pos < (fStart + 1.0) && z_pos > (fStart - fGetPut_Down_Strock - 1.0)) 
	{
		flag = TRUE;
	}

	if (flag == FALSE)
	{
		// 핸드가 카세트를 향하고 있는지?
		if( pa::PPAStatus->GetPAStatus()->bInput[pa::IN20029_AutoLoader_ROT_ToCassette] == 0 ) 
		{
			strMsg.Format( _T("The robot's hand must face the cassette") );
			WriteLog_EXT( strMsg );
			CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
			CMsgDlgThread::GetInstance()->Wait();
			return ;
		}
		//핸드가 접혀 있는지?
		if( pa::PPAStatus->GetPAStatus()->bInput[pa::IN20024_AutoLoader_Hand_Backword]==0 ) 
		{
			// strMsg.Format( _T("핸드가 Forward 상태 입니다") );
			strMsg.Format( _T("the robot hand is forward state") );
			WriteLog_EXT( strMsg );
			CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
			CMsgDlgThread::GetInstance()->Wait();
			return ;
		}
	}

	strMsg.Format( _T("do you want to move to block exchange position ?"));
	SHOW_CONFIRM_DIALOG( strMsg )

	CString strLog;
	strLog.Format( _T("move to block exchange position"));
	writeLog( strLog );

// 	PPNC_IPC_CLIENT->ALR_BlockExchangePositionHolderReturn();	// M892 
// 	Sleep( 500 );
	PPNC_IPC_CLIENT->ALR_BlockExchangePosition();	// M792 
	Sleep( 500 );

	MOTION_DONE_OR_ERR_CHECK()
	HIDE_CONFIRM_DIALOG()
}


// 선택된 slot의 block sensing 위치로 이동한다 
void CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlrBlockSensingPosition()
{
	int nBlockNo = get_selected_index();
	CString strMsg;

	// 핸드가 카세트를 향하고 있는지?
	if( pa::PPAStatus->GetPAStatus()->bInput[pa::IN20029_AutoLoader_ROT_ToCassette] == 0 ) 
	{
		strMsg.Format( _T("The robot's hand must face the cassette") );
		WriteLog_EXT( strMsg );
		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
		CMsgDlgThread::GetInstance()->Wait();
		return ;
	}
	//핸드가 접혀 있는지?
	if( pa::PPAStatus->GetPAStatus()->bInput[pa::IN20024_AutoLoader_Hand_Backword]==0 ) 
	{
		// strMsg.Format( _T("핸드가 Forward 상태 입니다") );
		strMsg.Format( _T("the robot hand is forward state") );
		WriteLog_EXT( strMsg );
		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
		CMsgDlgThread::GetInstance()->Wait();
		return ;
	}

	if( nBlockNo < 0 ) {
		return ;
	}

	strMsg.Format( _T("do you want to move to block(%d) sensing position ?"), nBlockNo+1 );
	SHOW_CONFIRM_DIALOG( strMsg )

	CString strLog;
	strLog.Format( _T("move to block(%d) sensing position"), nBlockNo+1 );
	writeLog( strLog );

	PPNC_IPC_CLIENT->ALR_BlockSensingPosition( nBlockNo+1 );
	Sleep( 500 );

	MOTION_DONE_OR_ERR_CHECK()
	HIDE_CONFIRM_DIALOG()
}

// 선택된 slot의 barcode sensing 위치로 이동한다 
void CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonBarcodeSensingPosition()
{
	CString strMsg;
	int nBlockNo = get_selected_index();

	if( nBlockNo < 0 ) {
		return ;
	}

	strMsg.Format( _T("do you want to move to block(%d) barcode reading position ?"), nBlockNo+1 );
	SHOW_CONFIRM_DIALOG( strMsg )

	CString strLog;
	strLog.Format( _T("move to block(%d) barcode reading position"), nBlockNo+1 );
	writeLog( strLog );

	PPNC_IPC_CLIENT->ALR_BlockBarcodeReadPosition( nBlockNo+1 );
	Sleep( 500 );

	MOTION_DONE_OR_ERR_CHECK()
	HIDE_CONFIRM_DIALOG()
}

int CSetupAutoLoaderManualPage1Dlg::get_selected_index()
{
	int index = cboSelBlockNo_.GetCurSel();

	if (index == -1) 
	{
		// 알림 메시지 출력 
		CString strMsg;
		strMsg.Format(_T("Plases select the slot number to use."));
		CMsgDlgThread::GetInstance()->Show(CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_INFO, strMsg );
		CMsgDlgThread::GetInstance()->Wait();
	}

	return index; 
}

void CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlrDoorOpen()
{
	writeLog( _T("door open button click") );

	if( pa::PPAStatus->GetPAStatus()->bInput[pa::IN20029_AutoLoader_ROT_ToCassette] == 0 ) 
	{
		CString strMsg;
		strMsg.Format( _T("The robot's hand must face the cassette") );
		WriteLog_EXT( strMsg );
		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
		CMsgDlgThread::GetInstance()->Wait();
		return ;
	}

	PPNC_IPC_CLIENT->ALR_OpenDoor();
}

void CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlrDoorClose()
{
	writeLog( _T("door close button click") );

	if( pa::PPAStatus->GetPAStatus()->bInput[pa::IN20029_AutoLoader_ROT_ToCassette] == 0 ) 
	{
		CString strMsg;
		strMsg.Format( _T("The robot's hand must face the cassette") );
		WriteLog_EXT( strMsg );
		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
		CMsgDlgThread::GetInstance()->Wait();
		return ;
	}

	PPNC_IPC_CLIENT->ALR_CloseDoor();
}

void CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlrGripperGrip()
{
	writeLog( _T("gripper grip button click") );
	PPNC_IPC_CLIENT->ALR_Gripper_Grip();
}

void CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlrGripperUngrip()
{
	writeLog( _T("gripper ungrip button click") );
	PPNC_IPC_CLIENT->ALR_Gripper_Ungrip();
}

void CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlrHandForward()
{
	writeLog( _T("hand forward button click") );
	PPNC_IPC_CLIENT->ALR_Hand_Forward();
}

void CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlrHandBackward()
{
	writeLog( _T("hand backward button click") );
	PPNC_IPC_CLIENT->ALR_Hand_Backward();
}

void CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlrRotateCassette()
{
	CString strMsg;
	double	fTeachingPos = pa::PAutoLoader->GetTeachingPoint( pa::AUTOLOADER_TP_ROTATION_POS );
	double	fCurrentPos	 = pa::PPAStatus->GetPAStatus()->fAutoLoaderPosition;
	BOOL	bError = FALSE;

	writeLog( _T("rotate to cassette button click") );

// 	if( fabs( fTeachingPos - fCurrentPos ) > 2.0 ) 
// 	{
// 		// strMsg.Format( _T("Buffer 위치에서만 회전할 수 있습니다.") );
// 		strMsg.Format( _T("you can rotate only in the buffer location") );
// 		WriteLog_EXT( strMsg );
// 		bError = TRUE;
// 	}
// 	else if( pa::PPAStatus->GetPAStatus()->bInput[pa::IN20022_AutoLoader_PNC_Door_Open] == 0 ) 
// 	{
// 		// strMsg.Format( _T("Door가 닫혀 있습니다") );
// 		strMsg.Format( _T("door is close") );
// 		WriteLog_EXT( strMsg );
// 		bError = TRUE;
// 	}
// 	else if( pa::PPAStatus->GetPAStatus()->bInput[pa::IN20024_AutoLoader_RET_ARM]==0 ) //	IN20025_AutoLoader_RET_ARM] == 0 ) 
// 	{
// 		// strMsg.Format( _T("핸드가 Forward 상태 입니다") );
// 		strMsg.Format( _T("the robot hand is forward state") );
// 		WriteLog_EXT( strMsg );
// 		bError = TRUE;
// 	}

	if( !bError ) 
	{
		PPNC_IPC_CLIENT->ALR_Rotate_Cassette();
	}
	else
	{
		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
		CMsgDlgThread::GetInstance()->Wait();
	}
}

void CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlrRotateXystate()
{
	CString strMsg;

	// X-Y Stage 의 위치가 Loading 위치이고,
	double	xpos = pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_X];
	double	ypos = pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_Y];
	double	fx = fabs( xpos - pa::PSWConfig->GetConfigData()->fTeachingPoint[pa::TEACHING_POINT_BLOCK_LOADER][pa::AXIS_X] );
	double	fy = fabs( ypos - pa::PSWConfig->GetConfigData()->fTeachingPoint[pa::TEACHING_POINT_BLOCK_LOADER][pa::AXIS_Y] );
	double	fTeachingPos = pa::PAutoLoader->GetTeachingPoint( pa::AUTOLOADER_TP_ROTATION_POS );
	double	fCurrentPos  = pa::PPAStatus->GetPAStatus()->fAutoLoaderPosition;
	BOOL	bError = FALSE;

	writeLog( _T("rotate to xy stage button click") );

// 	if( fx>1.0 || fy>1.0 ) 
// 	{
// 		// strMsg.Format( _T("XY State Robot의 위치가 Loading 위치가 아닙니다") );
// 		strMsg.Format( _T("xy-stage robot's position is not loading position") );
// 		WriteLog_EXT( strMsg );
// 		bError = TRUE;
// 	}
// 	else if( fabs( fTeachingPos - fCurrentPos ) > 2.0 ) 
// 	{
// 		// strMsg.Format( _T("Buffer 위치에서만 회전할 수 있습니다.") );
// 		strMsg.Format( _T("you can rotate only in the buffer location") );
// 		WriteLog_EXT( strMsg );
// 		bError = TRUE;
// 	}
// 	else if( pa::PPAStatus->GetPAStatus()->bInput[pa::IN20022_AutoLoader_PNC_Door_Open] == 0 ) 
// 	{
// 		// strMsg.Format( _T("Door가 닫혀 있습니다") );
// 		strMsg.Format( _T("door is closed" ) );
// 		WriteLog_EXT( strMsg );
// 		bError = TRUE;
// 	}
// 	else if( pa::PPAStatus->GetPAStatus()->bInput[pa::IN20024_AutoLoader_RET_ARM] == 0 )	//	IN20025_AutoLoader_RET_ARM] == 0 ) 
// 	{
// 		// strMsg.Format( _T("핸드가 Forward 상태 입니다") );
// 		strMsg.Format( _T("robot hand is forward state") );
// 		WriteLog_EXT( strMsg );
// 		bError = TRUE;
// 	}

	if (pa::PPAStatus->GetPAStatus()->bInput[pa::IN20022_SideDoorOpen] == 0)
	{
		strMsg.Format( _T("door is closed" ) );
		bError = TRUE;
	}

	if( !bError ) 
	{
		PPNC_IPC_CLIENT->ALR_Rotate_XYStage();
	}
	else
	{
		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
		CMsgDlgThread::GetInstance()->Wait();
	}
}

void CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlBarcode()
{
	CString strMsg;

	strMsg.Format( _T("do you want to read barcode data ?") );
	SHOW_CONFIRM_DIALOG( strMsg )
	PPNC_IPC_CLIENT->ALR_ReadBarcode();
	HIDE_CONFIRM_DIALOG()
}

//////////////////////////////////////////////////////////////////////////

void CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonXysMoveExchangingPos()
{
	CString strMsg;

	writeLog( _T("exchanging position button click") );

// 	if( pa::PPAStatus->GetPAStatus()->bInput[pa::IN20020_AutoLoader_PNC_Gripper_Up] == 0 ) 
// 	{
// 		strMsg.Format( _T("xy-stage's hand is down. retry after hand up") );
// 		WriteLog_EXT( strMsg );
// 		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
// 		CMsgDlgThread::GetInstance()->Wait();
// 		return ;
// 	}

	if (pa::PPAStatus->GetPAStatus()->bInput[pa::IN20025_AutoLoader_Hand_Forword] == TRUE ||
		pa::PPAStatus->GetPAStatus()->bInput[pa::IN20021_AutoLoader_Arm_Forword] == TRUE)
	{
		strMsg.Format(_T("autoloader gripper's hand is forward. retry after hand backward"));
		WriteLog_EXT( strMsg );
		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
		CMsgDlgThread::GetInstance()->Wait();
		return ;
	}

	PPNC_IPC_CLIENT->XYS_MoveBlockLoadPos( 0 ); 
}

void CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonXysMoveMachiningPos()
{
	CString strMsg;

	writeLog( _T("machining position button click") );

// 	if( pa::PPAStatus->GetPAStatus()->bInput[pa::IN20020_AutoLoader_PNC_Gripper_Up] == 0 ) 
// 	{
// 		strMsg.Format( _T("xy-stage's hand is down. retry after hand up") );
// 		WriteLog_EXT( strMsg );
// 
// 		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
// 		CMsgDlgThread::GetInstance()->Wait();
// 		return ;
// 	}

	if (pa::PPAStatus->GetPAStatus()->bInput[pa::IN20025_AutoLoader_Hand_Forword] == TRUE ||
		pa::PPAStatus->GetPAStatus()->bInput[pa::IN20021_AutoLoader_Arm_Forword] == TRUE)
	{
		strMsg.Format(_T("autoloader gripper's hand is forward. retry after hand backward"));
		WriteLog_EXT( strMsg );
		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
		CMsgDlgThread::GetInstance()->Wait();
		return ;
	}

	PPNC_IPC_CLIENT->XYS_MoveBlockWorkPos();
}

void CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonXysGripperGrip()
{
// 	writeLog( _T("xy stage gripper grip button click") );
// 	PPNC_IPC_CLIENT->XYS_Gripper_Grip();
}

void CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonXysGripperUngrip()
{
// 	writeLog( _T("xy stage gripper ungrip button click") );
// 	PPNC_IPC_CLIENT->XYS_Geipper_Ungrip();
}

void CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonXysGripperUp()
{
// 	writeLog( _T("xy stage gripper up button click") );
// 	PPNC_IPC_CLIENT->XYS_Gripper_Up();
}

void CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonXysGripperDown()
{
// 	double	fTPosX = pa::PSWConfig->GetConfigData()->fTeachingPoint[pa::TEACHING_POINT_BLOCK_WORK][pa::AXIS_X];
// 	double	fTPosY = pa::PSWConfig->GetConfigData()->fTeachingPoint[pa::TEACHING_POINT_BLOCK_WORK][pa::AXIS_Y];
// 	double	fCPosX = pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_X];
// 	double	fCPosY = pa::PPAStatus->GetPAStatus()->fPosition[pa::AXIS_Y];
// 	CString strMsg;
// 	BOOL	bIsError = FALSE;
// 
// 	writeLog( _T("xy stage gripper down button click") );
// 
// 	if( fabs( fTPosX - fCPosX ) > 1.0 || fabs( fTPosY - fCPosY ) > 1.0 ) 
// 	{
// 		strMsg.Format( _T("xy stage position is not block loading position") );
// 		WriteLog_EXT( strMsg );
// 		bIsError = TRUE;
// 	}
// 
// 	if( !bIsError ) 
// 	{
// 		PPNC_IPC_CLIENT->XYS_Gripper_Donw();
// 	}
// 	else
// 	{
// 		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
// 		CMsgDlgThread::GetInstance()->Wait();
// 	}
}

void CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonXysGripperToCassette()
{
// 	writeLog( _T("xy stage gripper to cassette button click") );
// 	PPNC_IPC_CLIENT->XYS_Gripper_To_Cassette();
}

void CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonXysGripperToWorkspace()
{
// 	writeLog( _T("xy stage gripper to workspace button click") );
// 	PPNC_IPC_CLIENT->XYS_Gripper_To_Worksapce();
}

void CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonWorkSpaceBlockClamp()
{
	writeLog( _T("xy stage block clamp button click") );
	PPNC_IPC_CLIENT->BlockClamp( TRUE );
}

void CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonWorkSpaceBlockUnclamp()
{
	writeLog( _T("xy stage cblock unclamp button click") );
	PPNC_IPC_CLIENT->BlockClamp( FALSE );
}


// autoloader arm이 pnc를 향하고 있는 경우에만 arm을 동작 한다 
void CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlrArmForward()
{
	CString strMsg;

	writeLog( _T("Autoloader arm forward") );

	if (pa::PPAStatus->GetPAStatus()->bInput[pa::IN20030_AutoLoader_ROT_ToPNC] != TRUE)
	{
		strMsg.Format(_T("The autoloader's hand is pointing towards the cassette."));
		WriteLog_EXT( strMsg );
		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
		CMsgDlgThread::GetInstance()->Wait();
		return ;
	}

	strMsg.Format( _T("do you want to move to autoloader arm forward ?"));
	SHOW_CONFIRM_DIALOG( strMsg )

	int	bitno = pa::SPAStatus::OUTPUT_BIT_NO[pa::OUT20050_AutoLoader_Arm_Forword];
	char szTemp[32];
	memset((void*)szTemp, 0, sizeof(char)*32);
	sprintf_s(szTemp, 32, "IOT %d,%d", bitno, 1);
	PPNC_IPC_CLIENT->SendCommand(szTemp, 5000);
	HIDE_CONFIRM_DIALOG()
}

// autoloader arm이 pnc를 향하고 있는 경우에만 arm을 동작 한다 
void CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlrArmBackward2()
{
	CString strMsg;

	writeLog( _T("Autoloader arm backward") );

	if (pa::PPAStatus->GetPAStatus()->bInput[pa::IN20030_AutoLoader_ROT_ToPNC] != TRUE)
	{
		strMsg.Format(_T("The autoloader's hand is pointing towards the cassette."));
		WriteLog_EXT( strMsg );
		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
		CMsgDlgThread::GetInstance()->Wait();
		return ;
	}

	strMsg.Format( _T("do you want to move to autoloader arm backward ?"));
	SHOW_CONFIRM_DIALOG( strMsg )

	int	bitno = pa::SPAStatus::OUTPUT_BIT_NO[pa::OUT20050_AutoLoader_Arm_Forword];
	char szTemp[32];
	memset((void*)szTemp, 0, sizeof(char)*32);
	sprintf_s(szTemp, 32, "IOT %d,%d", bitno, 0);
	PPNC_IPC_CLIENT->SendCommand(szTemp, 5000);
	HIDE_CONFIRM_DIALOG()
}

void CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlrFirstSlotPosition()
{
	CString strMsg;
	CString strLog;

	strMsg.Format( _T("Do you want to move the Autoloader Hand to the first slot ?") );
	SHOW_CONFIRM_DIALOG( strMsg )

	strLog.Format( _T("move the Autoloader Hand to the first slot"));
	writeLog( strLog );

	PPNC_IPC_CLIENT->AutoloaderInitPos();
	Sleep( 500 );
	MOTION_DONE_OR_ERR_CHECK()	// 에러 발생시 리턴 함 

	PPNC_IPC_CLIENT->ALR_BlockGetPosition(1);
	Sleep(500);
	MOTION_DONE_OR_ERR_CHECK();

	HIDE_CONFIRM_DIALOG()
}

void CSetupAutoLoaderManualPage1Dlg::OnBnClickedButtonAlrAutokoaderInitPosition()
{
	CString strMsg;
	CString strLog;

	strMsg.Format( _T("Do you want to move the Autoloader Hand to the initial position ?") );
	SHOW_CONFIRM_DIALOG( strMsg )

	strLog.Format( _T("move the Autoloader Hand to the initialize position"));
	writeLog( strLog );

	PPNC_IPC_CLIENT->AutoloaderInitPos();
	Sleep( 500 );

	MOTION_DONE_OR_ERR_CHECK()
	HIDE_CONFIRM_DIALOG()
}
