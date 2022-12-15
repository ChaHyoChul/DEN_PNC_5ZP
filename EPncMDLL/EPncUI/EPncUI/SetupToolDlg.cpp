// SetupToolDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "SetupToolDlg.h"
#include "MsgDlg.h"
#include "MsgDlgThread.h"
#include "SetupToolResetDlg.h"

//////////////////////////////////////////////////////////////////////////
// CSetupToolDlg 대화 상자입니다.
//////////////////////////////////////////////////////////////////////////

IMPLEMENT_DYNCREATE(CSetupToolDlg, CDialogListPage)

CSetupToolDlg::CSetupToolDlg(CWnd* pParent /*=NULL*/)
	: CDialogListPage(CSetupToolDlg::IDD, pParent)
{
	pResourcePath_ = RESOURCE_2_PATH;

	nPrevToolNo_	= -1;
	nPrevSpindleRun_= -1;
	for (int i = 0; i < pa::TOOL_NUM; i++)
	{
		for (int j = 0; j < pa::TOOL_ROW_NUM; j++)
		{
			pa::PSWConfig->GetConfigData()->szToolInfo[i][j] = new TCHAR[50];
		}
		dwPrevErr_[i] = 0xFFFFFFFF;
		dwPrevMax_[i] = 0xFFFFFFFF;
		dwPrevCur_[i] = 0xFFFFFFFF;

		is_tool_error[i] = FALSE;
	}
}

CSetupToolDlg::~CSetupToolDlg()
{
}

void CSetupToolDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogListPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CHECK_TOOL_CLAMP_UNCLAMP, chkBtnToolClamp_);
	DDX_Control(pDX, IDC_CHECK_SPINDLE_RUN, chkBtnSpindleRun_);
	DDX_Control(pDX, IDC_CHECK_MAX_USAGE_TIME, chkMaxToolUsageTime_);
	DDX_Control(pDX, IDC_CHECK_USING_BACKUP_TOOL, chkUsingBackupTool_);
}

void CSetupToolDlg::StartPageWork()
{
	updateToolErrMsg();
	updateUsingTime();
	updateSpindleRPM();
	SetCurSel(0);
	SetTimer(1, 500, NULL);
	setSpindleRPMOverride(100);
	RedrawToolDrawing();
	RedrawBackupTool();

	chkMaxToolUsageTime_.SetCheck( pa::PTool->GetEnableToolUsageTime() );
	chkUsingBackupTool_.SetCheck( pa::PTool->GetEnableRelatedTool() );

	//////////////////////////////////////////////////////////////////////////
	// MAXXLinK Client로 변경된 데이터를 전송한다 
//	SEND_MAXXLINK_DATA( maxxlink::SC_GET_RELATE_TOOL_INFO );
	//////////////////////////////////////////////////////////////////////////
}

void CSetupToolDlg::StopPageWork()
{
	KillTimer(1);
	setSpindleRPMOverride( 100 );
}

//////////////////////////////////////////////////////////////////////////

BEGIN_MESSAGE_MAP(CSetupToolDlg, CDialogListPage)
	ON_WM_DESTROY()
	ON_WM_CTLCOLOR()
	ON_WM_TIMER()
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_CHECK_MAX_USAGE_TIME, &CSetupToolDlg::OnBnClickedCheckMaxUsageTime)
	ON_BN_CLICKED(IDC_CHECK_USING_BACKUP_TOOL, &CSetupToolDlg::OnBnClickedCheckUsingBackupTool)
END_MESSAGE_MAP()

//////////////////////////////////////////////////////////////////////////
// CSetupToolDlg 메시지 처리기입니다.
//////////////////////////////////////////////////////////////////////////

BOOL CSetupToolDlg::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE))
		return TRUE;

	if ( pMsg->message == WM_LBUTTONUP )
	{
		if (pMsg->hwnd == GetDlgItem(IDC_BUTTON_UP)->GetSafeHwnd())
		{
			OnBnClickedButtonUp();
		}

		else if (pMsg->hwnd == GetDlgItem(IDC_BUTTON_DOWN)->GetSafeHwnd())
		{
			OnBnClickedButtonDown();
		}

		else if (pMsg->hwnd == GetDlgItem(IDC_BUTTON_CLOSE)->GetSafeHwnd())
		{
			OnBnClickedButtonClose();
		}

		else if (pMsg->hwnd == GetDlgItem(IDC_BUTTON_GET_TOOL)->GetSafeHwnd())
		{
			OnBnClickedButtonGetTool();
		}

		else if (pMsg->hwnd == GetDlgItem(IDC_BUTTON_TOOL_RETURN)->GetSafeHwnd())
		{
			OnBnClickedButtonToolReturn();
		}

		else if (pMsg->hwnd == GetDlgItem(IDC_BUTTON_RESET_TOOL_NO)->GetSafeHwnd())
		{
			OnBnClickedButtonResetToolNo();
		}

		else if (pMsg->hwnd == GetDlgItem(IDC_CHECK_TOOL_CLAMP_UNCLAMP)->GetSafeHwnd())
		{
			OnBnClickedCheckToolClampUnclamp();
		}

		else if (pMsg->hwnd == GetDlgItem(IDC_CHECK_SPINDLE_RUN)->GetSafeHwnd())
		{
			OnBnClickedCheckSpindleRun();
		}

		else if (pMsg->hwnd == GetDlgItem(IDC_CHECK_ATC_DOOR)->GetSafeHwnd())
		{
			OnBnClickedCheckAtcDoor();
		}

		else if (pMsg->hwnd == GetDlgItem(IDC_BUTTON_CLEAR_ERROR)->GetSafeHwnd())
		{
			OnBnClickedButtonClearError();
		}

		else if (pMsg->hwnd == GetDlgItem(IDC_BUTTON_RESET_USAGE_TIME)->GetSafeHwnd())
		{
			OnBnClickedButtonResetUsageTime();
		}

		else if (pMsg->hwnd == GetDlgItem(IDC_BUTTON_EDIT_TOOL)->GetSafeHwnd())
		{
			OnBnClickedButtonEditTool();
		}
	}

	return CDialogListPage::PreTranslateMessage(pMsg);
}

BOOL CSetupToolDlg::OnInitDialog()
{
	CDialogListPage::OnInitDialog();

	const int LIST_BOX_ROW_NUM = 8;

	CRect	rcTitleBar;
	hcutil::GetControlPos2( IDC_STATIC_TOOL_TITLE_AREA, this, &rcTitleBar, &PCUIrectST, TRUE );

	pTitleBarWnd_ = new CTitleBarWnd();
	pTitleBarWnd_->InitResource( CString(_T("Tool Management")), pa::CLR_SETUP_TOOL, RGB(32, 32, 32), RGB(32, 32, 32), CSize(8, 16) );
	pTitleBarWnd_->Create( this, rcTitleBar, IDC_STATIC_TOOL_TITLE_AREA );
	pTitleBarWnd_->SetWindowPos( &wndTop, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE );

	brhBkgnd_.CreateSolidBrush( pa::CLR_SETUP_TOOL );
	brhBackButton_.CreateSolidBrush( pa::CLR_BUTTON_BACK );

	//////////////////////////////////////////////////////////////////////////
	// 버튼 폰트 초기화 
	fntButton_.CreateFont( 
		20, 0,  
		0, 0, FW_BOLD, //FW_NORMAL, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") ); //_T("Courier New") );

	fntMenuButton_.CreateFont( 
		22, 0, 
		0, 0, FW_BOLD, //FW_NORMAL, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") ); //_T("Courier New") );

	fntSpindleRPM_.CreateFont( 
		22, 0, 
		0, 0, FW_BOLD, //FW_NORMAL, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") ); //_T("Courier New") );

	// Menu button

	((CButton*)GetDlgItem(IDC_BUTTON_UP))->SetFont( &fntMenuButton_, TRUE );

	((CButton*)GetDlgItem(IDC_BUTTON_DOWN))->SetFont( &fntMenuButton_, TRUE );

	((CButton*)GetDlgItem(IDC_BUTTON_GET_TOOL))->SetFont( &fntMenuButton_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_TOOL_RETURN))->SetFont( &fntMenuButton_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_RESET_TOOL_NO))->SetFont( &fntMenuButton_, TRUE );
	((CButton*)GetDlgItem(IDC_CHECK_TOOL_CLAMP_UNCLAMP))->SetFont( &fntMenuButton_, TRUE );
	((CButton*)GetDlgItem(IDC_CHECK_SPINDLE_RUN))->SetFont( &fntMenuButton_, TRUE );
	((CButton*)GetDlgItem(IDC_CHECK_ATC_DOOR))->SetFont( &fntMenuButton_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_CLOSE))->SetFont( &fntMenuButton_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_RESET_USAGE_TIME))->SetFont( &fntMenuButton_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_CLEAR_ERROR))->SetFont( &fntMenuButton_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_EDIT_TOOL))->SetFont( &fntMenuButton_, TRUE );

	CRect recbutton;

	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_UP), this, &recbutton, &PCUIrectST);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_DOWN), this, &recbutton, &PCUIrectST);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_GET_TOOL), this, &recbutton, &PCUIrectST);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_TOOL_RETURN), this, &recbutton, &PCUIrectST);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_RESET_TOOL_NO), this, &recbutton, &PCUIrectST);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_CHECK_TOOL_CLAMP_UNCLAMP), this, &recbutton, &PCUIrectST);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_CHECK_SPINDLE_RUN), this, &recbutton, &PCUIrectST);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_CHECK_ATC_DOOR), this, &recbutton, &PCUIrectST);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_CLOSE), this, &recbutton, &PCUIrectST);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_RESET_USAGE_TIME), this, &recbutton, &PCUIrectST);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_CLEAR_ERROR), this, &recbutton, &PCUIrectST);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_EDIT_TOOL), this, &recbutton, &PCUIrectST);

	// Check box
	chkMaxToolUsageTime_.SetFont( &fntButton_, TRUE );
	chkUsingBackupTool_.SetFont( &fntButton_, TRUE );

	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_CHECK_MAX_USAGE_TIME), this, &recbutton, &PCUIrectST);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_CHECK_USING_BACKUP_TOOL), this, &recbutton, &PCUIrectST);

	// Spindle RPM
	((CStatic*)GetDlgItem(IDC_STATIC_SPINDLE_RPM_TITLE))->SetFont( &fntSpindleRPM_, TRUE );
	((CStatic*)GetDlgItem(IDC_STATIC_SPINDLE_RPM))->SetFont( &fntSpindleRPM_, TRUE );

	hcutil::reposstatic( (CStatic*)GetDlgItem(IDC_STATIC_SPINDLE_RPM_TITLE), this, &recbutton, &PCUIrectST);
	hcutil::reposstatic( (CStatic*)GetDlgItem(IDC_STATIC_SPINDLE_RPM), this, &recbutton, &PCUIrectST);

	//////////////////////////////////////////////////////////////////////////
	// Tool index
	CRect	rcTemp;

	hcutil::GetControlPos2( IDC_STATIC_INDEX_AREA, this, &rcTemp, &PCUIrectST, TRUE );
	pToolIndexDispWnd_ = new CToolIndexDispWnd();
	ASSERT( pToolIndexDispWnd_ );
	pToolIndexDispWnd_->Create(this, rcTemp, 8000 );
	pToolIndexDispWnd_->Invalidate( TRUE );
	pToolIndexDispWnd_->SetWindowPos( &wndTop, 0, 0, 0, 0, SWP_NOMOVE|SWP_NOSIZE );
	pToolIndexDispWnd_->drawText();

	//////////////////////////////////////////////////////////////////////////
	// Tool list box

	int		nNumRow = pa::TOOL_ROW_NUM;
	int		nRowWidth[] = {85, 85, 85};

	hcutil::GetControlPos2( IDC_STATIC_TOOL_LIST_AREA, this, &rcTemp, &PCUIrectST, TRUE );
	pToolListBox_ = new CToolListBoxEx();
	pToolListBox_->SetBackgroundColor( RGB(180, 180, 180) );
	pToolListBox_->SetFontSize( 10, 20 );
	pToolListBox_->SetItemHeight( rcTemp.Height() / LIST_BOX_ROW_NUM );
	pToolListBox_->SetItemWidth( nNumRow, nRowWidth );
	pToolListBox_->SetID( IDC_STATIC_TOOL_LIST_AREA );
	pToolListBox_->Create( WS_CHILD|WS_VISIBLE, rcTemp, this, IDC_STATIC_TOOL_LIST_AREA );

	// ListBox의 Tool Number 열에 데이터를 넣어준다
	for (int i = 0; i < pa::TOOL_NUM; i++)
	{
		CString strNum;
		strNum.Format(_T("%d"), i+1);
		memset(pa::PSWConfig->GetConfigData()->szToolInfo[i][0], 0x00, 50*sizeof(TCHAR));
		_tcscpy(pa::PSWConfig->GetConfigData()->szToolInfo[i][0], strNum);
	}

	for( int i = 0; i < pa::TOOL_NUM; i++ ) {
		int index = pToolListBox_->AddString( pa::STR_TOOL[i] );
		void* p = &(pa::PSWConfig->GetConfigData()->szToolInfo[i]);	
		pToolListBox_->SetItemDataPtr( index, p );
	}

	for (int i = 0; i < pa::TOOL_NUM; i++ )
	{
		dwPrevUsingTimeErr[i] = -1;
		dwPrevUsingTimeMax[i] = -1;
		dwPrevUsingTimeCur[i] = -1;
	}

	//////////////////////////////////////////////////////////////////////////
	// Tool Drawing
	hcutil::GetControlPos2( IDC_STATIC_DRAWING_AREA, this, &rcTemp, &PCUIrectST, TRUE );
	pToolDrawWnd_ = new CToolDrawWnd();
	ASSERT( pToolDrawWnd_ );
	pToolDrawWnd_->Create(this, rcTemp );
	pToolDrawWnd_->Invalidate( TRUE );
	pToolDrawWnd_->SetWindowPos( &wndTop, 0, 0, 0, 0, SWP_NOMOVE|SWP_NOSIZE );
	pToolDrawWnd_->draw_object();

	hcutil::GetControlPos2( IDC_STATIC_DRAWING_INDEX_AREA, this, &rcTemp, &PCUIrectST, TRUE );
	pToolDrawIndexWnd_ = new CToolDrawIndexWnd();
	ASSERT( pToolDrawIndexWnd_ );
	pToolDrawIndexWnd_->Create(this, rcTemp );
	pToolDrawIndexWnd_->Invalidate( TRUE );
	pToolDrawIndexWnd_->SetWindowPos( &wndTop, 0, 0, 0, 0, SWP_NOMOVE|SWP_NOSIZE );
	
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CSetupToolDlg::OnDestroy()
{
	for (int i = 0; i<pa::TOOL_NUM; i++)
	{
		for (int j = 0; j<pa::TOOL_ROW_NUM; j++) 
		{
			if (pa::PSWConfig->GetConfigData()->szToolInfo[i][j])
			{
				delete [] pa::PSWConfig->GetConfigData()->szToolInfo[i][j];
				pa::PSWConfig->GetConfigData()->szToolInfo[i][j] = NULL;
			}
		}
	}

	if ( pCanvasCE_ )
	{
		delete pCanvasCE_;
		pCanvasCE_= NULL;
	}
	
	if( pToolIndexDispWnd_ ) 
	{
		pToolIndexDispWnd_->DestroyWindow();
		delete pToolIndexDispWnd_;
		pToolIndexDispWnd_ = NULL;
	}

	brhBkgnd_.DeleteObject();
	brhBackButton_.DeleteObject();

	fntButton_.DeleteObject();
	fntSpindleRPM_.DeleteObject();
	fntMenuButton_.DeleteObject();

	if( pTitleBarWnd_ ) 
	{
		pTitleBarWnd_->DestroyWindow();
		delete pTitleBarWnd_;
		pTitleBarWnd_ = NULL;
	}

	if( pToolDrawWnd_ )
	{
		pToolDrawWnd_->DestroyWindow();
		delete pToolDrawWnd_;
		pToolDrawWnd_ = NULL;
	}

	if( pToolDrawIndexWnd_ )
	{
		pToolDrawIndexWnd_->DestroyWindow();
		delete pToolDrawIndexWnd_;
		pToolDrawIndexWnd_ = NULL;
	}

	if( pToolListBox_ )
	{
		pToolListBox_->DestroyWindow();
		delete pToolListBox_;
		pToolListBox_ = NULL;
	}

	CDialogListPage::OnDestroy();
}

HBRUSH CSetupToolDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogListPage::OnCtlColor(pDC, pWnd, nCtlColor);

	if( nCtlColor == 4 ) {
		hbr = (HBRUSH)brhBkgnd_;
	}
	else {
		UINT nID = pWnd->GetDlgCtrlID();
		if( nID == IDC_BUTTON_CLOSE ) {
			hbr = (HBRUSH)brhBackButton_;
		}

		else if( nID == IDC_CHECK_MAX_USAGE_TIME ) {
			hbr = (HBRUSH)brhBkgnd_;
			pDC->SetBkMode( TRANSPARENT );
		}
		else if( nID == IDC_CHECK_USING_BACKUP_TOOL ) {
			hbr = (HBRUSH)brhBkgnd_;
			pDC->SetBkMode( TRANSPARENT );
		}

		else if( nID == IDC_STATIC_SPINDLE_RPM_TITLE ) {
			hbr = (HBRUSH)brhBkgnd_;
			pDC->SetBkMode( TRANSPARENT );
		}

		else if( nID == IDC_STATIC_SPINDLE_RPM ) {
			hbr = (HBRUSH)brhBkgnd_;
			pDC->SetBkMode( TRANSPARENT );
		}
	}

	return hbr;
}

void CSetupToolDlg::OnTimer(UINT_PTR nIDEvent)
{
	if( nIDEvent == 1 ) 
	{
		KillTimer( 1 );
		updateUsingTime();
		updateState_MenuButton();
		updateToolErrMsg();
		updateSpindleRPM();
		pToolDrawWnd_->draw_object();

		if (IsWindowVisible())
		{
			SetTimer(1, 500, NULL);
		}
	}

	CDialogListPage::OnTimer(nIDEvent);
}

void CSetupToolDlg::initToolDrawWnd()
{
	CStatic* pStatic = (CStatic*)GetDlgItem(IDC_STATIC_DRAWING_AREA);
	CRect rcWnd;

	pStatic->GetWindowRect( &rcWnd );
	ScreenToClient( &rcWnd );
	pStatic->DestroyWindow();

	pToolDrawWnd_ = new CToolDrawWnd();
	pToolDrawWnd_->Create( this, rcWnd );
}

void CSetupToolDlg::initToolDrawIndexWnd()
{
	CStatic* pStatic = (CStatic*)GetDlgItem(IDC_STATIC_DRAWING_INDEX_AREA);
	CRect rcWnd;

	pStatic->GetWindowRect( &rcWnd );
	ScreenToClient( &rcWnd );
	pStatic->DestroyWindow();

	pToolDrawIndexWnd_ = new CToolDrawIndexWnd();
	pToolDrawIndexWnd_->Create( this, rcWnd );
}

void CSetupToolDlg::updateToolErrMsg()
{
	static TCHAR *P_ERR_MSG[] = {
		_T("Empty   "),
		_T("Broken  "),
		_T("Long    "),
		_T("Short   "),
		_T("Unknown ")
	};
#ifdef _TOOL_POCKET_8_
	static DWORD PREV_TOOL_ERR[pa::TOOL_NUM] = { -1, -1, -1, -1, -1, -1, -1, -1};
#endif

#ifdef _TOOL_POCKET_12_
	static DWORD PREV_TOOL_ERR[pa::TOOL_NUM] = { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
#endif

	for( int i = 0; i < pa::TOOL_NUM; i++ )
	{
		DWORD dwErrCode = pa::PTool->GetToolData(i+1)->dwErrCode;
		DWORD dwMaximumTime = pa::PTool->GetToolData(i+1)->dwMaximumTime;
		DWORD dwUsingTime = pa::PTool->GetToolData(i+1)->dwUsingTime;

		if( PREV_TOOL_ERR[i] != dwErrCode ) {
			PREV_TOOL_ERR[i] = dwErrCode;
			if( PREV_TOOL_ERR[i] != 0 ) {
				//				strErrMsg.Format( _T("ERR CODE : %d"), dwTemp );
				int err_msg_index = 0;
				switch( dwErrCode )
				{
					// 				case 7: err_msg_index = 0; break;
					// 				case 24: err_msg_index = 1; break;
					// 				case 25: err_msg_index = 2; break;
					// 				case 26: err_msg_index = 3; break;
					// 				default: err_msg_index = 4; break;
				case 10: 
					err_msg_index = 0; 
					break;
				case 14: 
					err_msg_index = 1;
					break;
				case 18: 
					err_msg_index = 2; 
					break;
				case 19: 
					err_msg_index = 3; 
					break;
				default: 
					err_msg_index = 4; 
					break;
				}
				strErrMsg[i].Format( _T("%s"), P_ERR_MSG[err_msg_index] );
				is_tool_error[i] = TRUE;
			} else {
				strErrMsg[i].Format( _T("") );
				is_tool_error[i] = FALSE;
			}
		} 

		// 툴 사용 시간 초과하면 Tool Error처리
		if ( dwMaximumTime!=0 && dwMaximumTime < dwUsingTime )
		{
			strErrMsg[i].Format( _T("Time") );
			is_tool_error[i] = TRUE;
		}
	}
}

void CSetupToolDlg::updateState_MenuButton()
{
	static int PREV_GET_TOOL	= -1;
	static int PREV_TOOLRETURN	= -1;
	static int PREV_RESET_TOOLNO= -1;
	static int PREV_TOOL_UNCLAMP= -1;
	static int PREV_SPINDLE_RUN = -1;
	static int PREV_ATCDOOR_OPEN= -1;
	static int PREV_CLEAR_ERROR = -1;
	static int PREV_RESET_TIME	= -1;
	static int PREV_EDIT_TOOL	= -1;
	static int PREV_BACK_BTN	= -1;
	int curr_get_tool;
	int curr_tool_return;
	int curr_reset_toolno;
	int curr_tool_unclamp;
	int curr_spindle_run;
	int curr_atcdoor_open;
	int curr_clear_error;
	int curr_reset_time;
	int curr_edit_tool;
	int curr_back_btn;

	BOOL isMotorStop	= pa::PPAStatus->GetPAStatus()->nRunStatus == 0 ? TRUE : FALSE; //theApp.MotionDone( TRUE ); //theApp.IsMotorStop();
	BOOL isStopMode		= (BOOL)( pa::PPAStatus->GetRunMode() == pa::RUNMODE_STOP && isMotorStop );
	BOOL isIpcComplete	= TRUE; // (BOOL)( pa::PPAStatus->GetThreadState()->bIpcCmdComplete_ == TRUE ); => 조건의 의미 없음 
	BOOL isSpindleRun	= (BOOL)( pa::PPAStatus->GetPAStatus()->nSpindleRun != 0 );
	BOOL isColletOpen	= (BOOL)( pa::PPAStatus->GetPAStatus()->bOutput[pa::OUT20040_ToolClamp] );
	BOOL isNoTool = pa::PPAStatus->GetPAStatus()->nCurrentToolNo == 0;
	
	BOOL isSameTool	= (BOOL)(pa::PPAStatus->GetPAStatus()->nCurrentToolNo == pToolListBox_->GetCurSel() + 1 ? 1 : 0); //n번 툴을 잡고있을 때, n번 툴을 선택하면 TRUE

	curr_get_tool = (BOOL)( isStopMode && isIpcComplete && !isSpindleRun && !isSameTool? 1 : 0 );
	curr_tool_return = (BOOL)( isStopMode && isIpcComplete && !isSpindleRun && !isNoTool ? 1 : 0 );
	curr_reset_toolno= (BOOL)( isStopMode && isIpcComplete && !isSpindleRun ? 1 : 0 );
	curr_tool_unclamp= (BOOL)( isStopMode && isIpcComplete && !isSpindleRun ? 1 : 0 );
	curr_spindle_run = (BOOL)( isStopMode && isIpcComplete && !isColletOpen && !isNoTool ? 1 : 0);		// spindle_run 버튼에 collet open 조건 추가 
	curr_atcdoor_open= (BOOL)( isStopMode && isIpcComplete && !isSpindleRun ? 1 : 0 );
	curr_clear_error= (BOOL)( isStopMode && isIpcComplete && !isSpindleRun ? 1 : 0 );
	curr_reset_time= (BOOL)( isStopMode && isIpcComplete && !isSpindleRun ? 1 : 0 );
	curr_edit_tool = (BOOL)( isStopMode && isIpcComplete && !isSpindleRun ? 1 : 0 );
	curr_back_btn = (BOOL)( isStopMode && isIpcComplete && !isSpindleRun ? 1 : 0);

	// 4w(?_ 가 아니면 disable 시킨다 
	curr_atcdoor_open = ( pa::MODEL_INFO.IsUsingATCDoor() == 0 ) ? 0 : curr_atcdoor_open; 

	// 버튼 상태 변경 
	if( PREV_GET_TOOL != curr_get_tool )
	{
		PREV_GET_TOOL = curr_get_tool;
		((CButton*)GetDlgItem(IDC_BUTTON_GET_TOOL))->EnableWindow( PREV_GET_TOOL );
	}

	if( PREV_TOOLRETURN != curr_tool_return )
	{
		PREV_TOOLRETURN = curr_tool_return;
		((CButton*)GetDlgItem(IDC_BUTTON_TOOL_RETURN))->EnableWindow( PREV_TOOLRETURN );
	}
	if( PREV_RESET_TOOLNO != curr_reset_toolno )
	{
		PREV_RESET_TOOLNO = curr_reset_toolno;
		((CButton*)GetDlgItem(IDC_BUTTON_RESET_TOOL_NO))->EnableWindow( PREV_RESET_TOOLNO );
	}
	if( PREV_TOOL_UNCLAMP != curr_tool_unclamp )
	{
		PREV_TOOL_UNCLAMP = curr_tool_unclamp;
		((CButton*)GetDlgItem(IDC_CHECK_TOOL_CLAMP_UNCLAMP))->EnableWindow( PREV_TOOL_UNCLAMP );
	}
	if( PREV_SPINDLE_RUN != curr_spindle_run )
	{
		PREV_SPINDLE_RUN = curr_spindle_run;
		((CButton*)GetDlgItem(IDC_CHECK_SPINDLE_RUN))->EnableWindow( PREV_SPINDLE_RUN );
	}
	if( PREV_ATCDOOR_OPEN != curr_atcdoor_open )
	{
		PREV_ATCDOOR_OPEN = curr_atcdoor_open;
		((CButton*)GetDlgItem(IDC_CHECK_ATC_DOOR))->EnableWindow( PREV_ATCDOOR_OPEN );
	}
	if( PREV_CLEAR_ERROR != curr_clear_error )
	{
		PREV_CLEAR_ERROR = curr_clear_error;
		((CButton*)GetDlgItem(IDC_BUTTON_CLEAR_ERROR))->EnableWindow( PREV_CLEAR_ERROR );
	}
	if( PREV_RESET_TIME != curr_reset_time )
	{
		PREV_RESET_TIME = curr_reset_time;
		((CButton*)GetDlgItem(IDC_BUTTON_RESET_USAGE_TIME))->EnableWindow( PREV_RESET_TIME );
	}
	if( PREV_EDIT_TOOL != curr_edit_tool )
	{
		PREV_EDIT_TOOL = curr_edit_tool;
		((CButton*)GetDlgItem(IDC_BUTTON_EDIT_TOOL))->EnableWindow( PREV_EDIT_TOOL );
	}
	if (PREV_BACK_BTN != curr_back_btn)
	{
		PREV_BACK_BTN = curr_back_btn;
		((CButton*)GetDlgItem(IDC_BUTTON_CLOSE))->EnableWindow(PREV_BACK_BTN);
	}

	//////////////////////////////////////////////////////////////////////////
	//
	//////////////////////////////////////////////////////////////////////////

	// tool clamp
	static int PREV_NAME_TOOL_CLAMP = -1;
#ifdef _PA_G2400_
	int curr_name_tool_clamp = pa::PPAStatus->GetPAStatus()->bOutput[pa::OUT119_TOOL_CLAMP];
#endif 
#ifdef _PA_G1600_
	int curr_name_tool_clamp = pa::PPAStatus->GetPAStatus()->bOutput[pa::OUT20040_ToolClamp];
#endif 
	if( PREV_NAME_TOOL_CLAMP != curr_name_tool_clamp ) {
		PREV_NAME_TOOL_CLAMP = curr_name_tool_clamp;
		if( curr_name_tool_clamp != 0 ) {
			// clamp
//			((CButton*)GetDlgItem(IDC_CHECK_TOOL_CLAMP_UNCLAMP))->SetCheck(1);
			isToolClamp_ = TRUE;
			((CButton*)GetDlgItem(IDC_CHECK_TOOL_CLAMP_UNCLAMP))->SetWindowText( _T("Tool\r\nClamp") );
		}
		else {
			// unclamp
//			((CButton*)GetDlgItem(IDC_CHECK_TOOL_CLAMP_UNCLAMP))->SetCheck(0);
			isToolClamp_ = FALSE;
			((CButton*)GetDlgItem(IDC_CHECK_TOOL_CLAMP_UNCLAMP))->SetWindowText( _T("Tool\r\nUnclamp") );
		}
	}

	// atc door 
#ifdef _PA_G2400_
	static int PREV_NAME_ATC_DOOR = -1;
	int curr_atc_door = pa::PPAStatus->GetPAStatus()->bInput[pa::IN102_ATC_DOOR_CLOSE];
	if( PREV_NAME_ATC_DOOR != curr_atc_door ) {
		PREV_NAME_ATC_DOOR = curr_atc_door;
		if( curr_atc_door != 0 ) {
			// open
			((CButton*)GetDlgItem(IDC_CHECK_ATC_DOOR))->SetCheck(0);
			((CButton*)GetDlgItem(IDC_CHECK_ATC_DOOR))->SetWindowText( _T("ATC Door\r\nOpen") );
		} 
		else {
			// close
			((CButton*)GetDlgItem(IDC_CHECK_ATC_DOOR))->SetCheck(1);
			((CButton*)GetDlgItem(IDC_CHECK_ATC_DOOR))->SetWindowText( _T("ATC Door\r\nClose") );
		}
	}
#endif
#ifdef _PA_G1600_
	static int PREV_NAME_ATC_DOOR = -1;
	if( PREV_ATCDOOR_OPEN != 0 )
	{
		int curr_name_atc_door = pa::PPAStatus->GetPAStatus()->bInput[pa::IN20014_AtcDoorCloseCheck_];
		if( PREV_NAME_ATC_DOOR != curr_name_atc_door )
		{
			PREV_NAME_ATC_DOOR = curr_name_atc_door;
			if( curr_name_atc_door != 0 )
			{
				// open 
//				((CButton*)GetDlgItem(IDC_CHECK_ATC_DOOR))->SetCheck(0);
				isATCOpened_ = FALSE;
				((CButton*)GetDlgItem(IDC_CHECK_ATC_DOOR))->SetWindowText( _T("ATC Door\r\nOpen") );
			}
			else 
			{
				// close 
//				((CButton*)GetDlgItem(IDC_CHECK_ATC_DOOR))->SetCheck(1);
				isATCOpened_ = TRUE;
				((CButton*)GetDlgItem(IDC_CHECK_ATC_DOOR))->SetWindowText( _T("ATC Door\r\nClose") );
			}
		}
	}
	else 
	{
//		((CButton*)GetDlgItem(IDC_CHECK_ATC_DOOR))->SetCheck(0);
		isATCOpened_ = FALSE;
		if( pa::MODEL_INFO.IsUsingATCDoor() == 0 ) {
			((CButton*)GetDlgItem(IDC_CHECK_ATC_DOOR))->SetWindowText( _T("") );
		}
	}
#endif 

}

void CSetupToolDlg::updateSpindleRPM()
{
	TCHAR szTemp[64];
	int curr_spindle_rpm = pa::PPAStatus->GetPAStatus()->nSpindleSpeedWithOverride;
// 	CString strSpindleRPM;
// 	strSpindleRPM.Format(_T("%d"), curr_spindle_rpm);
//	((CStatic*)GetDlgItem(IDC_STATIC_SPINDLE_RPM))->SetWindowText(strSpindleRPM);
	wprintf_s(szTemp, 64, _T("%d"), curr_spindle_rpm);
	((CStatic*)GetDlgItem(IDC_STATIC_SPINDLE_RPM))->SetWindowText(szTemp);
}

void CSetupToolDlg::updateUsingTime()
{
	DWORD	dwErr[pa::TOOL_NUM];
	DWORD	dwMax[pa::TOOL_NUM];
	DWORD	dwCur[pa::TOOL_NUM];
	double	fRate[pa::TOOL_NUM];
	BOOL	isChanged = FALSE;

	for (int i = 0; i < pa::TOOL_NUM; i++)
	{
		dwErr[i] = pa::PTool->GetToolData(i+1)->dwErrCode;
		dwMax[i] = pa::PTool->GetToolData(i+1)->dwMaximumTime;
		dwCur[i] = pa::PTool->GetToolData(i+1)->dwUsingTime;
		fRate[i] = pa::PTool->GetToolData(i+1)->fUsingRate;

		if (dwPrevUsingTimeErr[i] != dwErr[i] || dwPrevUsingTimeMax[i] != dwMax[i] || dwPrevUsingTimeCur[i] != dwCur[i])
		{
			dwPrevUsingTimeErr[i] = dwErr[i];
			dwPrevUsingTimeMax[i] = dwMax[i];
			dwPrevUsingTimeCur[i] = dwCur[i];

			CTimeSpan tmsMax(dwMax[i]);
			CTimeSpan tmsCur(dwCur[i]);
			CString strMax[pa::TOOL_NUM]; // = tmsMax.Format( _T("%H:%M:%S") );
			CString strCur[pa::TOOL_NUM]; // = tmsCur.Format( _T("%H:%M:%S") );
			CString strMsg[pa::TOOL_NUM];
			CString strRate[pa::TOOL_NUM];
			int		h[pa::TOOL_NUM], m[pa::TOOL_NUM], s[pa::TOOL_NUM];
			strRate[i].Format( _T(" (%.1f%%)"), fRate[i] );

			h[i] = tmsMax.GetTotalHours();
			m[i] = tmsMax.GetMinutes();
			s[i] = tmsMax.GetSeconds();
			strMax[i].Format( _T(" / %d:%02d:%02d"), h[i], m[i], s[i] );
			h[i] = tmsCur.GetTotalHours();
			m[i] = tmsCur.GetMinutes();
			s[i] = tmsCur.GetSeconds();
			strCur[i].Format( _T("%d:%02d:%02d"), h[i], m[i], s[i] );

			if (dwMax[i] == 0)
			{
				strMsg[i] = strCur[i];
			}

			else
			{
				strMsg[i] = strCur[i] + strMax[i] + strRate[i];
			}

			memset(pa::PSWConfig->GetConfigData()->szToolInfo[i][1], 0x00, 50*sizeof(TCHAR));
			_tcscpy(pa::PSWConfig->GetConfigData()->szToolInfo[i][1], strMsg[i]);

			isChanged = TRUE;
		}
	}

	for( int i = 0; i < pa::TOOL_NUM; i++ ) {
		int index = pToolListBox_->AddString( pa::STR_TOOL[i] );
		void* p = &(pa::PSWConfig->GetConfigData()->szToolInfo[i][1]);
		pToolListBox_->SetItemDataPtr( index, p );
	}

	if (isChanged)
	{
		pToolListBox_->Invalidate(FALSE);
	}
}

//////////////////////////////////////////////////////////////////////////

void CSetupToolDlg::OnBnClickedButtonClose()
{
	ASSERT( pParentWnd_ );
	if( bDirectAccess_ == FALSE ) 
	{
		pParentWnd_->PostMessage( WM_SETUP, (WPARAM)SETUP_BACK, (LPARAM)0 );
	}
	else 
	{
		pParentWnd_->PostMessage( WM_SETUP, (WPARAM)SETUP_EXIT, (LPARAM)0 );
		SetDirectAccess( FALSE );
	}
}

void CSetupToolDlg::OnBnClickedButtonUp()
{
	int nCurSel = pToolListBox_->GetCurSel();
	if (nCurSel != 0)
	{
		pToolListBox_->SetCurSel( nCurSel - 1);
		RedrawToolDrawing();
	}
}

void CSetupToolDlg::OnBnClickedButtonDown()
{
	int nCurSel = pToolListBox_->GetCurSel();
	if (nCurSel != pa::TOOL_NUM - 1)
	{
		pToolListBox_->SetCurSel( nCurSel + 1 );
		RedrawToolDrawing();
	}
}

void CSetupToolDlg::OnBnClickedButtonGetTool()
{
	int nCurSel = pToolListBox_->GetCurSel();

	if (nCurSel != -1)
	{
		//////////////////////////////////////////////////////////////////////////
		// log
		CString strLog;
		strLog.Format(_T("get tool #%d"), nCurSel + 1);
		writeLog(strLog);
		//////////////////////////////////////////////////////////////////////////	

		char p[10];
		sprintf(p, "T%d", nCurSel + 1);
		PPNC_IPC_CLIENT->SendMDACommand(p);
	}
}

void CSetupToolDlg::OnBnClickedButtonToolReturn()
{
	//////////////////////////////////////////////////////////////////////////
	// log
	writeLog( _T("tool return button click") );
	//////////////////////////////////////////////////////////////////////////
	PPNC_IPC_CLIENT->SendMDACommand( "M148" );
}

void CSetupToolDlg::OnBnClickedButtonResetToolNo()
{
	//////////////////////////////////////////////////////////////////////////
	// log
	writeLog( _T("reset tool no. button click") );
	//////////////////////////////////////////////////////////////////////////
	PPNC_IPC_CLIENT->SendMDACommand( "M139" );
}

void CSetupToolDlg::OnBnClickedCheckToolClampUnclamp()
{
//	int nBtnChk = chkBtnToolClamp_.GetCheck();
	if (isToolClamp_ == FALSE)
	{
		isToolClamp_ = TRUE;
	}

	else
	{
		isToolClamp_ = FALSE;
	}

	if( isToolClamp_ == FALSE ) {
		//////////////////////////////////////////////////////////////////////////
		// log
		writeLog( _T("tool clamp button click") );
		//////////////////////////////////////////////////////////////////////////
		// Clamp
		PPNC_IPC_CLIENT->ToolClamp( FALSE );
	} else {
		//////////////////////////////////////////////////////////////////////////
		// log
		writeLog( _T("tool unclamp button click") );
		//////////////////////////////////////////////////////////////////////////
		// Unclamp
		PPNC_IPC_CLIENT->ToolClamp( TRUE );
		//////////////////////////////////////////////////////////////////////////
		// 언-클램프일 경우, 툴번호를 리셋 한다 
		// log
		writeLog( _T("reset tool no.") );
		//////////////////////////////////////////////////////////////////////////
		PPNC_IPC_CLIENT->SendMDACommand( "M139" );
	}
}

void CSetupToolDlg::OnBnClickedCheckSpindleRun()
{
//	int nBtnChk = chkBtnSpindleRun_.GetCheck();
	if (isSpindleRun_ == FALSE)
	{
		isSpindleRun_ = TRUE;
	}

	else
	{
		isSpindleRun_ = FALSE;
	}

	if( isSpindleRun_ == TRUE ) {
		//////////////////////////////////////////////////////////////////////////
		// log
		writeLog( _T("m03 button click") );
		//////////////////////////////////////////////////////////////////////////
		// Spindle Run
		PPNC_IPC_CLIENT->SendMDACommand( "M03" );
		((CButton*)GetDlgItem(IDC_CHECK_SPINDLE_RUN))->SetWindowText( _T("Spindle\r\nStop") );
	} else {
		//////////////////////////////////////////////////////////////////////////
		// log
		writeLog( _T("m05 button click") );
		//////////////////////////////////////////////////////////////////////////
		// Spindle Stop
		PPNC_IPC_CLIENT->SendMDACommand( "M05" );
		((CButton*)GetDlgItem(IDC_CHECK_SPINDLE_RUN))->SetWindowText( _T("Spindle\r\nRun") );
	}
}

//////////////////////////////////////////////////////////////////////////

void CSetupToolDlg::OnBnClickedCheckAtcDoor()
{
#ifdef _PA_G2400_
	if( pa::PPAStatus->GetPAStatus()->bInput[pa::IN102_ATC_DOOR_CLOSE] != FALSE ) {
		//////////////////////////////////////////////////////////////////////////
		// log
		writeLog( _T("atc door open button click") );
		//////////////////////////////////////////////////////////////////////////
		// atc door가 닫혀 있음. Door Open  
		PPNC_IPC_CLIENT->ATCDoor( TRUE ); //FALSE ); //TRUE );
	}
	else {
		//////////////////////////////////////////////////////////////////////////
		// log
		writeLog( _T("atc door close button click") );
		//////////////////////////////////////////////////////////////////////////
		// atc door가 열려 있음. Door Close
		PPNC_IPC_CLIENT->ATCDoor( FALSE ); //TRUE ); //FALSE );
	}
#endif
#ifdef _PA_G1600_
	// DS200-5Z : ATC Door 없음 
	// DS200-4W : ATC Door 있음 
	if( pa::MODEL_INFO.IsUsingATCDoor() )
	{
		if (isATCOpened_ == FALSE)
		{
			isATCOpened_ = TRUE;
		}

		else
		{
			isATCOpened_ = FALSE;
		}

 		if( pa::PPAStatus->GetPAStatus()->bInput[pa::IN20014_AtcDoorCloseCheck_] == FALSE ) {
 			// open 되어 있으므로, close 한다 
 			PPNC_IPC_CLIENT->ATCDoor( FALSE );
 		} 
 		else {
 			// close 되어 있으므로 open 한다 
 			PPNC_IPC_CLIENT->ATCDoor( TRUE );
 		}
	}
#endif
}

void CSetupToolDlg::OnBnClickedButtonClearError()
{
	int nToolNo = pToolListBox_->GetCurSel() + 1;
	CString strMsg;
	CMsgDlg::EN_RET ret;
	strMsg.Format( _T("Is it OK to clear error of tool #%d?"), nToolNo);
	CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_OKCANCEL, CMsgDlg::ICON_QUEST, strMsg );
	ret = CMsgDlgThread::GetInstance()->Wait();

	if( ret == CMsgDlg::RET_OK )
	{
		CString strLog;
		strLog.Format(_T("#%d clear error button click"), nToolNo);
		writeLog( strLog );
		PPNC_IPC_CLIENT->ClearToolError( nToolNo );
	}
}

void CSetupToolDlg::OnBnClickedButtonResetUsageTime()
{
	int nToolNo = pToolListBox_->GetCurSel() + 1;
	CString strMsg;
	CMsgDlg::EN_RET ret;
	strMsg.Format( _T("Is it OK to reset usage time of tool #%d?"), nToolNo);
	CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_OKCANCEL, CMsgDlg::ICON_QUEST, strMsg );
	ret = CMsgDlgThread::GetInstance()->Wait();

	if( ret == CMsgDlg::RET_OK )
	{
		CString strLog;
		strLog.Format(_T("#%d reset usage time button click"), nToolNo);
		writeLog( strLog );

		DWORD dwMax = pa::PTool->GetToolData(nToolNo)->dwMaximumTime;
		is_tool_error[nToolNo - 1] = FALSE;
		strErrMsg[nToolNo - 1].Format( _T("") );

		PPNC_IPC_CLIENT->ResetToolUsingTime( nToolNo, dwMax );
	}
}

void CSetupToolDlg::OnBnClickedButtonEditTool()
{
	int nToolNo = GetCurSel() + 1;
	CSetupToolResetDlg dlg;

	dlg.SetToolNo(nToolNo);
	if( dlg.DoModal() == IDOK ) 
	{
		is_tool_error[nToolNo - 1] = FALSE;
		strErrMsg[nToolNo - 1].Format( _T("") );
		DWORD dwMaximumTime = dlg.GetMaximunTime();

		CString strLog;
		strLog.Format( _T("#%d reset tool [Max Time : %d] button click"), nToolNo, dwMaximumTime);
		writeLog( strLog );

		// Reset Tool Max Time
		PPNC_IPC_CLIENT->ResetToolUsingTime( nToolNo, dwMaximumTime );

		// Reset Backup Tool	
		char szTemp[128];
		CString strTemp, strTempPlus, strTempParsing;

		int nRelatedToolData = pa::PTool->GetNumRelatedToolData();

		if (nRelatedToolData != 0)
		{
			for (int i = nRelatedToolData; i > 0; i--)
			{
				pa::PTool->RemoveRelatedToolData(0); // Related Tool Data를 초기화 한다.
			}
		}

		for (int i = 0; i < pa::TOOL_NUM; i++)
		{
			strTemp.Format(_T("T%02d+"), 1 + i);
			for (int j = 0; j < pa::TOOL_NUM; j++)
			{
				if (i == j)
				{
					pa::PPAStatus->GetThreadState()->dwBackupToolMatrix_[i][j] = 0;
				}

				if (pa::PPAStatus->GetThreadState()->dwBackupToolMatrix_[i][j] == 1)
				{
					strTempPlus.Format(_T("T%02d+"), 1 + j);
					strTemp += strTempPlus;
				}
			}
			writeLog( strTemp );

			AfxExtractSubString(strTempParsing, strTemp, 1, '+');
			if (strTempParsing != "")
			{
				memset( (void*)szTemp, 0, 128 );
				hcutil::UNICODE_TO_ASCII( (TCHAR*)(LPCTSTR)strTemp, szTemp, 128 );
				pa::PTool->AddRelatedToolData( szTemp );
			}
		}

		RedrawBackupTool();
		pToolListBox_->Invalidate(FALSE);
	}
}

void CSetupToolDlg::RedrawBackupTool()
{
	CString strBackupTool[pa::TOOL_NUM];
	CString strBackupToolPlus;

	// 기존 백업툴 데이터 불러오기
	char	szTemp[128];
	CString strTemp[20] = {_T(""), };
	int nTemp[20] = {0, };
	int nNum = pa::PTool->GetNumRelatedToolData();
	for(int i = 0; i < nNum; i++)
	{
		// 파싱
		memset( (void*)szTemp, 0, 128 );
		pa::PTool->GetRelatedToolData(i, szTemp, 128);
		char* szTempParsing = strtok(szTemp, "+");
		int j = 0;
		while(szTempParsing!=NULL){
			strTemp[j] = szTempParsing;
			// 숫자 추출
			CString strNumber;
			for (int k = 0; k < strTemp[j].GetLength(); k++)
			{
				char ch = strTemp[j].GetAt(k);
				if (ch >= '0' && ch <= '9')
				{
					strNumber += ch;
				}
			}
			nTemp[j] = _ttoi(strNumber);

			szTempParsing = strtok(NULL,"+");
			j++;
		}

		for (int k = 0; k < pa::TOOL_NUM; k++)
		{
			int m = 1;

			if ( k == (nTemp[0] - 1) )
			{
				while (nTemp[m] != 0)
				{
					pa::PPAStatus->GetThreadState()->dwBackupToolMatrix_[k][nTemp[m] - 1] = 1;
					m++;
				}
			}
		}
	}
	////////////////////////////////////

	for (int i = 0; i < pa::TOOL_NUM; i++)
	{
		strBackupTool[i].Format(_T(""));
		for (int j = 0; j < pa::TOOL_NUM; j++)
		{
			if (pa::PPAStatus->GetThreadState()->dwBackupToolMatrix_[i][j] == 1)
			{
				strBackupToolPlus.Format(_T("%d,"), j+1);
				strBackupTool[i] += strBackupToolPlus;
			}
		}

		if (!strBackupTool[i].IsEmpty())
		{
			int Length = strBackupTool[i].GetLength();
			strBackupTool[i].Delete(Length - 1);
		}

		memset(pa::PSWConfig->GetConfigData()->szToolInfo[i][2], 0x00, 50*sizeof(TCHAR));
		_tcscpy(pa::PSWConfig->GetConfigData()->szToolInfo[i][2], strBackupTool[i]);
	}

	for( int i = 0; i < pa::TOOL_NUM; i++ ) {
		int index = pToolListBox_->AddString( pa::STR_TOOL[i] );
		void* p = &(pa::PSWConfig->GetConfigData()->szToolInfo[i][2]);
		pToolListBox_->SetItemDataPtr( index, p );
	}
}

void CSetupToolDlg::OnBnClickedCheckMaxUsageTime()
{
	//////////////////////////////////////////////////////////////////////////
	// log
	CString strLog;
	strLog.Format( _T("set enable tool usage time %d"), chkMaxToolUsageTime_.GetCheck() );
	writeLog( strLog );
	//////////////////////////////////////////////////////////////////////////
	pa::PTool->SetEnableToolUsageTime( chkMaxToolUsageTime_.GetCheck() );
}

void CSetupToolDlg::OnBnClickedCheckUsingBackupTool()
{
	//////////////////////////////////////////////////////////////////////////
	// log
	CString strLog;
	strLog.Format( _T("set enable related tool %d"), chkUsingBackupTool_.GetCheck() );
	writeLog( strLog );
	//////////////////////////////////////////////////////////////////////////
	pa::PTool->SetEnableRelatedTool( chkUsingBackupTool_.GetCheck() );
}

void CSetupToolDlg::writeLog( LPCTSTR log_msg )
{
	//////////////////////////////////////////////////////////////////////////
	// log 
	WriteLog( CLog::TYPE_OPER, 4, log_msg );
	//////////////////////////////////////////////////////////////////////////
}

void CSetupToolDlg::setSpindleRPMOverride( int new_ovr )
{
	if( new_ovr < 0 ) {
		new_ovr = 1;
	}
	if( new_ovr > 200 ) {
		new_ovr = 200;
	}

	if( new_ovr != 1 && new_ovr % 5 != 0 ) {
		new_ovr = new_ovr - ( new_ovr % 5 );
	}

	// WCSO 명령 사용
	char sztemp[64];
	sprintf_s( sztemp, 64, "WCSO %d", new_ovr );
	PPNC_IPC_CLIENT->SendCommand( sztemp, 5000 );
	nSpindleOverride_ = new_ovr;
}

int CSetupToolDlg::GetCurSel()
{
	return pToolListBox_->GetCurSel();
}

void CSetupToolDlg::SetCurSel(int nCursel)
{
	pToolListBox_->SetCurSel(nCursel);
}


void CSetupToolDlg::RedrawToolDrawing()
{
	pToolDrawWnd_->draw_object();
}

void CSetupToolDlg::RedrawListBox(int nCurSel)
{
	pToolListBox_->SetListCurSel(nCurSel);
}

BOOL CSetupToolDlg::GetToolErrStatus(int ToolNum)
{
	return is_tool_error[ToolNum];
}

CString CSetupToolDlg::GetToolErrMsg(int ToolNum)
{
	return strErrMsg[ToolNum];
}

void CSetupToolDlg::PreInitDialog()
{
	CString strImageFilePath;
	CDC*	pDC = GetDC();
	CRect	rcWnd;

	//////////////////////////////////////////////////////////////////////////
	strImageFilePath.Format( _T("%s\\Background_setup.bmp"), pResourcePath_ );

	GetClientRect( &PCUIrectST );

	MoveWindow(0,0,1281,648);

	GetClientRect( &rcWnd );

	pCanvasCE_ = new hcutil::CCanvasCE();
	ASSERT(pCanvasCE_ );
	pCanvasCE_->Create( this, pDC->GetSafeHdc(), rcWnd.Width(), rcWnd.Height(), RGB(1, 1, 0) );
	pCanvasCE_->GetCanvasCELayerMgr()->Add( FALSE, RGB(0, 0, 0) );
	pCanvasCE_->GetCanvasCELayerMgr()->Add( TRUE, RGB(255, 0, 255) );

	pCanvasCE_->GetCanvasCELayerMgr()->Get( 0 )->FillSolidRect( rcWnd, pa::CLR_SETUP_TOOL );
	pCanvasCE_->GetCanvasCELayerMgr()->Get( 1 )->LoadImageFormFile( strImageFilePath, CPoint(0, 0), CPoint(rcWnd.Width(), rcWnd.Height()) );
	//////////////////////////////////////////////////////////////////////////

	ReleaseDC( pDC );
	pDC = NULL;

	CDialogListPage::PreInitDialog();
}

void CSetupToolDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting

	if( pCanvasCE_ ) {
		pCanvasCE_->Draw( dc.m_hDC, dc.m_ps.rcPaint );
	}
}

// tool info를 전송한다 
void CSetupToolDlg::send_maxxlink_data()
{
// 	for( int i = 0; i<9; i++ )
// 	{
// 		pa::STool* p = pa::PTool->GetToolData(i);
// 
// 		pa::PPAStatus->GetThreadState()->hMaxxLink_ToolInfo.dwToolInfo[i][0] = p->dwMaximumTime;		// max
// 		pa::PPAStatus->GetThreadState()->hMaxxLink_ToolInfo.dwToolInfo[i][1] = p->dwUsingTime;		// use
// 		pa::PPAStatus->GetThreadState()->hMaxxLink_ToolInfo.dwToolInfo[i][2] = p->dwErrCode;			// err
// 	}
// 
// 	pa::PPAStatus->GetThreadState()->hMaxxLink_ToolInfo.bUsingToolLife	= chkMaxToolUsageTime_.GetCheck();
// 	pa::PPAStatus->GetThreadState()->hMaxxLink_ToolInfo.bUsingRelatedTool= chkUsingBackupTool_.GetCheck();

//	SEND_MAXXLINK_DATA( maxxlink::SC_GET_TOOL_INFO )
}

