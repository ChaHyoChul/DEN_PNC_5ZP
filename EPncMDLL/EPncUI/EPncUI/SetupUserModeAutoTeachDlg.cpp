// SetupUserModeAutoTeachDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "SetupUserModeAutoTeachDlg.h"
#include "MsgDlg.h"
#include "MsgDlgThread.h"


int CSetupUserModeAutoTeachDlg::NUM_PAGE = 5; 

// CSetupUserModeAutoTeachDlg 대화 상자입니다.

IMPLEMENT_DYNCREATE(CSetupUserModeAutoTeachDlg, CDialogListPage)

CSetupUserModeAutoTeachDlg::CSetupUserModeAutoTeachDlg(CWnd* pParent /*=NULL*/)
	: CDialogListPage(CSetupUserModeAutoTeachDlg::IDD, pParent)
{
	pWndParent_ = NULL;
	nPrevWorkStepNo_ = -1; 
	nWorkStepNo_ = 0;
	nIsPressStopButton_ = -1; 
}

CSetupUserModeAutoTeachDlg::~CSetupUserModeAutoTeachDlg()
{
}

void CSetupUserModeAutoTeachDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogListPage::DoDataExchange(pDX);
}

void CSetupUserModeAutoTeachDlg::StartPageWork()
{
	// Page 번호를 초기화 한다 
	nWorkStepNo_ = 0;
	selectStepPage();

	SetTimer(1, 500, NULL);
}

void CSetupUserModeAutoTeachDlg::StopPageWork()
{
	KillTimer(1);
}

void CSetupUserModeAutoTeachDlg::UpdatePage()
{

}

//////////////////////////////////////////////////////////////////////////

BEGIN_MESSAGE_MAP(CSetupUserModeAutoTeachDlg, CDialogListPage)
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BUTTON_CLOSE, &CSetupUserModeAutoTeachDlg::OnBnClickedButtonClose)
	ON_BN_CLICKED(IDC_BUTTON_PREVIOUS, &CSetupUserModeAutoTeachDlg::OnBnClickedButtonPrevious)
	ON_BN_CLICKED(IDC_BUTTON_NEXT, &CSetupUserModeAutoTeachDlg::OnBnClickedButtonNext)
	ON_BN_CLICKED(IDC_BUTTON_COLLET, &CSetupUserModeAutoTeachDlg::OnBnClickedButtonCollet)
	ON_BN_CLICKED(IDC_BUTTON_START, &CSetupUserModeAutoTeachDlg::OnBnClickedButtonStart)
	ON_WM_DRAWITEM()
END_MESSAGE_MAP()

//////////////////////////////////////////////////////////////////////////
// CSetupUserModeAutoTeachDlg 메시지 처리기입니다.
//////////////////////////////////////////////////////////////////////////

BOOL CSetupUserModeAutoTeachDlg::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE))
		return TRUE;

	return CDialogListPage::PreTranslateMessage(pMsg);
}

void CSetupUserModeAutoTeachDlg::PreInitDialog()
{
	CString strImageFilePath;
	CString strImageFilePathStep1;
	CString strImageFilePathStep2;
	CString strImageFilePathStep3;
	CString strImageFilePathStep4;
	CString strImageFilePathStep5;
	CDC*	pDC = GetDC();
	CRect	rcWnd;

	//////////////////////////////////////////////////////////////////////////
	strImageFilePath.Format( _T("%s\\Background_setup.bmp"), RESOURCE_2_PATH );
	strImageFilePathStep1.Format( _T("%s\\AutoTeachStep1a.bmp"), RESOURCE_2_PATH);
	strImageFilePathStep2.Format( _T("%s\\AutoTeachStep2a.bmp"), RESOURCE_2_PATH);
	strImageFilePathStep3.Format( _T("%s\\AutoTeachStep3a.bmp"), RESOURCE_2_PATH);
	strImageFilePathStep4.Format( _T("%s\\AutoTeachStep4a.bmp"), RESOURCE_2_PATH);
	strImageFilePathStep5.Format( _T("%s\\AutoTeachStep5a.bmp"), RESOURCE_2_PATH);

	MoveWindow(0, 0, 1279, 646);
	GetClientRect( &rcWnd );

	pCanvasCE_ = new hcutil::CCanvasCE();
	ASSERT(pCanvasCE_ );
	pCanvasCE_->Create( this, pDC->GetSafeHdc(), rcWnd.Width(), rcWnd.Height(), RGB(1, 1, 0) );
	pCanvasCE_->GetCanvasCELayerMgr()->Add(FALSE, RGB(0, 0, 0));	// 0
	pCanvasCE_->GetCanvasCELayerMgr()->Add(TRUE, RGB(255, 0, 255));	// 1

	pCanvasCE_->GetCanvasCELayerMgr()->Add(TRUE, RGB(255, 0, 255));	// 2
	pCanvasCE_->GetCanvasCELayerMgr()->Add(TRUE, RGB(255, 0, 255));	// 3
	pCanvasCE_->GetCanvasCELayerMgr()->Add(TRUE, RGB(255, 0, 255));	// 4
	pCanvasCE_->GetCanvasCELayerMgr()->Add(TRUE, RGB(255, 0, 255));	// 5
	pCanvasCE_->GetCanvasCELayerMgr()->Add(TRUE, RGB(255, 0, 255));	// 6

	pCanvasCE_->GetCanvasCELayerMgr()->Get(0)->FillSolidRect(rcWnd, RGB(255, 255, 255)); //pa::CLR_SETUP_MAIN );
	pCanvasCE_->GetCanvasCELayerMgr()->Get(1)->LoadImageFormFile(strImageFilePath, CPoint(0, 0), CPoint(rcWnd.Width(), rcWnd.Height()));

	pCanvasCE_->GetCanvasCELayerMgr()->Get(2)->LoadImageFormFile(strImageFilePathStep1, CPoint(22, 30), CPoint(986, 492));	// (20, 2) -> (22, 30) => +2, +28 
	pCanvasCE_->GetCanvasCELayerMgr()->Get(3)->LoadImageFormFile(strImageFilePathStep2, CPoint(22, 30), CPoint(986, 492));
	pCanvasCE_->GetCanvasCELayerMgr()->Get(4)->LoadImageFormFile(strImageFilePathStep3, CPoint(22, 30), CPoint(986, 492));
	pCanvasCE_->GetCanvasCELayerMgr()->Get(5)->LoadImageFormFile(strImageFilePathStep4, CPoint(22, 30), CPoint(986, 492));
	pCanvasCE_->GetCanvasCELayerMgr()->Get(6)->LoadImageFormFile(strImageFilePathStep5, CPoint(22, 30), CPoint(986, 492));

	pCanvasCE_->GetCanvasCELayerMgr()->Get(2)->SetIsDrawing(FALSE);
	pCanvasCE_->GetCanvasCELayerMgr()->Get(3)->SetIsDrawing(FALSE);
	pCanvasCE_->GetCanvasCELayerMgr()->Get(4)->SetIsDrawing(FALSE);
	pCanvasCE_->GetCanvasCELayerMgr()->Get(5)->SetIsDrawing(FALSE);
	pCanvasCE_->GetCanvasCELayerMgr()->Get(6)->SetIsDrawing(FALSE);

	//////////////////////////////////////////////////////////////////////////

	ReleaseDC( pDC );
	pDC = NULL;

	CDialogListPage::PreInitDialog();
}

BOOL CSetupUserModeAutoTeachDlg::OnInitDialog()
{
	CDialogListPage::OnInitDialog();

	//////////////////////////////////////////////////////////////////////////
	// Brush 초기화 
	brhBackground_.CreateSolidBrush(RGB(180, 180, 230));
	brhMoveButton_.CreateSolidBrush(RGB(180, 180, 230));
	brhClosButton_.CreateSolidBrush(RGB(180, 180, 230));
	brhColletButton_.CreateSolidBrush(RGB(180, 180, 230));
	brhStartButton_.CreateSolidBrush(RGB(180, 180, 230));

	//////////////////////////////////////////////////////////////////////////
	// Font 초기화 
	fntButton_.CreateFont(
		22, 0, 
		0, 0, FW_BOLD, //FW_NORMAL, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial"));

	fntButtonOper_.CreateFont(
		20, 0, 
		0, 0, FW_BOLD, //FW_NORMAL, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial"));

	fntStepNum_.CreateFont(
		22, 0, 
		0, 0, FW_BOLD, //FW_NORMAL, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial"));

	//////////////////////////////////////////////////////////////////////////
	// 
	((CButton*)GetDlgItem(IDC_BUTTON_COLLET))->SetFont(&fntButtonOper_, FALSE);
	((CButton*)GetDlgItem(IDC_BUTTON_START))->SetFont(&fntButtonOper_, FALSE);
	((CButton*)GetDlgItem(IDC_BUTTON_PREVIOUS))->SetFont(&fntButton_, FALSE);
	((CButton*)GetDlgItem(IDC_BUTTON_NEXT))->SetFont(&fntButton_, FALSE);
	((CButton*)GetDlgItem(IDC_BUTTON_CLOSE))->SetFont(&fntButton_, FALSE);
	((CProgressCtrl*)GetDlgItem(IDC_PROGRESS))->SetRange(0, 100);

	repos_wnd((CButton*)GetDlgItem(IDC_BUTTON_PREVIOUS));
	repos_wnd((CButton*)GetDlgItem(IDC_BUTTON_NEXT));
	repos_wnd((CButton*)GetDlgItem(IDC_BUTTON_CLOSE));
	repos_wnd((CButton*)GetDlgItem(IDC_BUTTON_COLLET));
	repos_wnd((CButton*)GetDlgItem(IDC_BUTTON_START));
	repos_wnd((CProgressCtrl*)GetDlgItem(IDC_PROGRESS));

	return TRUE;
}

//메뉴 버튼 위치 변경
void CSetupUserModeAutoTeachDlg::repos_wnd(CWnd* pWnd)
{
	CRect rect;
	CRect new_rect;
	
	pWnd->GetWindowRect(&rect);
	ScreenToClient(&rect);

	double new_height	= 646.0 / 671.0;
	double new_widht	= 1279.0 / 878.0;

	new_rect.top = (int)(rect.top * new_height + 0.5);
	new_rect.bottom = (int)(rect.bottom * new_height + 0.5);
	new_rect.left = (int)(rect.left * new_widht + 0.5);
	new_rect.right = (int)(rect.right * new_widht + 0.5);

	pWnd->MoveWindow(&new_rect, FALSE);
	pWnd->GetWindowRect(&rect);
	ScreenToClient(&rect);
}

void CSetupUserModeAutoTeachDlg::OnDestroy()
{
	CDialogListPage::OnDestroy();

	fntButtonOper_.DeleteObject();
	fntButton_.DeleteObject();
	fntStepNum_.DeleteObject();
	brhMoveButton_.DeleteObject();
	brhClosButton_.DeleteObject();
	brhColletButton_.DeleteObject();
	brhStartButton_.DeleteObject();

	if (pCanvasCE_)
	{
		delete pCanvasCE_;
		pCanvasCE_ = NULL;
	}
}

void CSetupUserModeAutoTeachDlg::OnPaint()
{
	CPaintDC dc(this); 

	if (pCanvasCE_)
	{
		pCanvasCE_->Draw(dc.m_hDC, dc.m_ps.rcPaint);
	}
}

HBRUSH CSetupUserModeAutoTeachDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogListPage::OnCtlColor(pDC, pWnd, nCtlColor);

	pDC->SetBkMode(TRANSPARENT);

	if (nCtlColor == 4)
	{
		hbr = (HBRUSH)brhBackground_;
	}
	else if (nCtlColor == CTLCOLOR_BTN) 
	{
// 		int nButtonID = pWnd->GetDlgCtrlID();
// 		switch (nButtonID)
// 		{
// 		case IDC_BUTTON_PREVIOUS:
// 		case IDC_BUTTON_NEXT:
// 			hbr = (HBRUSH)brhMoveButton_;
// 			break;
// 		case IDC_BUTTON_CLOSE:
// 			hbr = (HBRUSH)brhClosButton_;
// 			break; 
// 
// 		case IDC_BUTTON_COLLET:
// 			hbr = (HBRUSH)brhColletButton_;
// 			break;
// 		case IDC_BUTTON_START:
// 			hbr = (HBRUSH)brhStartButton_;
// 			break; 
// 		}
	}
	else
	{
		hbr = (HBRUSH)brhBackground_;
	}

	return hbr;
}

void CSetupUserModeAutoTeachDlg::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent == 1)
	{
		KillTimer(1);

		update_collet_button_state();
		update_button_state();
		update_tool_touch_state();
		update_progress();

		if (IsWindowVisible())
		{
			SetTimer(1, 100, NULL);
		}
	}

	CDialogListPage::OnTimer(nIDEvent);
}

void CSetupUserModeAutoTeachDlg::OnBnClickedButtonClose()
{
	ASSERT(pWndParent_);
	pWndParent_->PostMessage(WM_SETUP, (WPARAM)SETUP_BACK, (LPARAM)0);
}

void CSetupUserModeAutoTeachDlg::OnBnClickedButtonPrevious()
{
	if (nWorkStepNo_ > 0)
	{
		nWorkStepNo_--;
		selectStepPage();
	}
}

void CSetupUserModeAutoTeachDlg::OnBnClickedButtonNext()
{
	if (nWorkStepNo_ < CSetupUserModeAutoTeachDlg::NUM_PAGE)
	{
		nWorkStepNo_++;
		selectStepPage();
	}
}

void CSetupUserModeAutoTeachDlg::OnBnClickedButtonCollet()
{
// 	if (pa::PPAStatus->GetPAStatus()->nSpindleClamp == 0)
// 	{
// 		PPNC_IPC_CLIENT->ToolClamp(TRUE);
// 	}
// 	else 
// 	{
// 		PPNC_IPC_CLIENT->ToolClamp(FALSE);
// 		PPNC_IPC_CLIENT->SendMDACommand("M139");
// 	}

	if( pa::PPAStatus->GetPAStatus()->bOutput[pa::OUT20040_ToolClamp] != FALSE ) 
	{
		PPNC_IPC_CLIENT->ToolClamp( FALSE );	// clamp
	}
	else 
	{
		PPNC_IPC_CLIENT->ToolClamp( TRUE );		// unclamp
		PPNC_IPC_CLIENT->SendMDACommand( "M139" );
	}
}

void CSetupUserModeAutoTeachDlg::OnBnClickedButtonStart()
{
	CString strBtn;
	CString strMsg;

	((CButton*)GetDlgItem(IDC_BUTTON_START))->GetWindowText( strBtn );

	if( strBtn == CString( _T("Start") ) )
	{
		strMsg.Format( _T("do you want to start auto teaching for tool pocket ?") );
		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_OKCANCEL, CMsgDlg::ICON_QUEST, strMsg );
		CMsgDlg::EN_RET ret = CMsgDlgThread::GetInstance()->Wait();

		if( ret == CMsgDlg::RET_OK ) 
		{
			nIsPressStopButton_ = 0;

			PPNC_IPC_CLIENT->Start_AutoTeach_ToolPocket();
		}
	}
	else if( strBtn == CString( _T("Stop") ) )
	{
		strMsg.Format( _T("do you want to stop auto teaching ?") );
		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_OKCANCEL, CMsgDlg::ICON_QUEST, strMsg );
		CMsgDlg::EN_RET ret = CMsgDlgThread::GetInstance()->Wait();

		if( ret == CMsgDlg::RET_OK ) 
		{
			nIsPressStopButton_ = -1;

			PPNC_IPC_CLIENT->Stop_AutoTeach_ToolPocket();
		}
	}
}

void CSetupUserModeAutoTeachDlg::selectStepPage()
{
	const int PAGE_INDEX = 2;
	CString strHide;
	CString strShow;

	if (nPrevWorkStepNo_ != nWorkStepNo_)
	{
		if (nPrevWorkStepNo_ != -1) 
		{
			pCanvasCE_->GetCanvasCELayerMgr()->Get(nPrevWorkStepNo_+2)->SetIsDrawing(FALSE);
		}
		pCanvasCE_->GetCanvasCELayerMgr()->Get(nWorkStepNo_+2)->SetIsDrawing(TRUE);

		updateWorkStepNo();

		Invalidate(FALSE);

		updateStepPage();

		nPrevWorkStepNo_ = nWorkStepNo_;
	}
}

void CSetupUserModeAutoTeachDlg::updateStepPage()
{
	switch (nWorkStepNo_)
	{
	case 0: 
		((CButton*)GetDlgItem(IDC_BUTTON_COLLET))->EnableWindow(FALSE);
		((CButton*)GetDlgItem(IDC_BUTTON_START))->EnableWindow(FALSE);
		((CProgressCtrl*)GetDlgItem(IDC_PROGRESS))->EnableWindow(FALSE);
		((CProgressCtrl*)GetDlgItem(IDC_PROGRESS))->ShowWindow(SW_HIDE);
		break; 
	case 1: 
		((CButton*)GetDlgItem(IDC_BUTTON_COLLET))->EnableWindow(TRUE);
		((CButton*)GetDlgItem(IDC_BUTTON_START))->EnableWindow(FALSE);
		((CProgressCtrl*)GetDlgItem(IDC_PROGRESS))->EnableWindow(FALSE);
		((CProgressCtrl*)GetDlgItem(IDC_PROGRESS))->ShowWindow(SW_HIDE);
		break;
	case 2: 
		((CButton*)GetDlgItem(IDC_BUTTON_COLLET))->EnableWindow(FALSE);
		((CButton*)GetDlgItem(IDC_BUTTON_START))->EnableWindow(FALSE);
		((CProgressCtrl*)GetDlgItem(IDC_PROGRESS))->EnableWindow(FALSE);
		((CProgressCtrl*)GetDlgItem(IDC_PROGRESS))->ShowWindow(SW_HIDE);
		break;
	case 3: 
		((CButton*)GetDlgItem(IDC_BUTTON_COLLET))->EnableWindow(FALSE);
		((CButton*)GetDlgItem(IDC_BUTTON_START))->EnableWindow(TRUE);
		((CProgressCtrl*)GetDlgItem(IDC_PROGRESS))->EnableWindow(TRUE);
		((CProgressCtrl*)GetDlgItem(IDC_PROGRESS))->ShowWindow(SW_SHOW);
		break; 
	case 4: 
		((CButton*)GetDlgItem(IDC_BUTTON_COLLET))->EnableWindow(TRUE);
		((CButton*)GetDlgItem(IDC_BUTTON_START))->EnableWindow(FALSE);
		((CProgressCtrl*)GetDlgItem(IDC_PROGRESS))->EnableWindow(FALSE);
		((CProgressCtrl*)GetDlgItem(IDC_PROGRESS))->ShowWindow(SW_HIDE);
		break; 
	default:
		((CButton*)GetDlgItem(IDC_BUTTON_COLLET))->EnableWindow(FALSE);
		((CButton*)GetDlgItem(IDC_BUTTON_START))->EnableWindow(FALSE);
		((CProgressCtrl*)GetDlgItem(IDC_PROGRESS))->EnableWindow(FALSE);
		((CProgressCtrl*)GetDlgItem(IDC_PROGRESS))->ShowWindow(SW_HIDE);
		break; 
	}
}

void CSetupUserModeAutoTeachDlg::updateWorkStepNo()
{

}

// 
void CSetupUserModeAutoTeachDlg::update_collet_button_state()
{
	static int PREV_STATE = -1;
	int curr_state =  pa::PPAStatus->GetPAStatus()->bOutput[pa::OUT20040_ToolClamp];

	if (PREV_STATE != curr_state)
	{
		PREV_STATE = curr_state; 
		if (curr_state == 0)
		{
			((CButton*)GetDlgItem(IDC_BUTTON_COLLET))->SetWindowText(_T("Collet Open"));
		}
		else 
		{
			((CButton*)GetDlgItem(IDC_BUTTON_COLLET))->SetWindowText(_T("Collet Close"));
		}
	}
}

//
void CSetupUserModeAutoTeachDlg::update_button_state()
{
	static int prev_btn_start_stop = -1;
	static int prev_btn_previous = -1;
	static int prev_btn_next = -1; 
	static int prev_btn_close= -1;

	pa::EN_RUNMODE currRunMode = pa::PPAStatus->GetRunMode();
	int btn_start_stop = 1;
	int btn_previous = 1; 
	int btn_next = 1;
	int btn_close = 1; 

	switch (currRunMode)
	{
	case pa::EN_RUNMODE::RUNMODE_STOP:
		//((CButton*)GetDlgItem(IDC_BUTTON_START))->SetWindowText(_T("Start"));
		btn_start_stop = 1;
		btn_previous = 1; 
		btn_next = 1; 
		btn_close = 1;

		if (nIsPressStopButton_ == 1)
		{
			nIsPressStopButton_ = -1;
			// Auto teaching 작업이 종료된 것으로, 다음 step으로 이동 
			OnBnClickedButtonNext();
		}
		break;

	case pa::EN_RUNMODE::RUNMODE_TOSTOP:
	case pa::EN_RUNMODE::RUNMODE_TORUN:
	case pa::EN_RUNMODE::RUNMODE_RUN:
	case pa::EN_RUNMODE::RUNMODE_PAUSE:
		if (nIsPressStopButton_ == 0)
			nIsPressStopButton_ = 1; 

		//((CButton*)GetDlgItem(IDC_BUTTON_START))->SetWindowText(_T("Stop"));
		btn_start_stop = 0;
		btn_previous = 0;
		btn_next = 0;
		btn_close = 0;
		break; 

	case pa::EN_RUNMODE::RUNMODE_INIT:
	case pa::EN_RUNMODE::RUNMODE_ERROR:
	default:
		//((CButton*)GetDlgItem(IDC_BUTTON_START))->SetWindowText(_T(""));
		btn_start_stop = 1;
		btn_previous = 1; 
		btn_next = 1;
		btn_close = 1; 
		break;
	}

	if (nWorkStepNo_ == 0) btn_previous = 0;
	else if (nWorkStepNo_ == NUM_PAGE-1) btn_next = 0; 

	if (prev_btn_start_stop != btn_start_stop)
	{
		prev_btn_start_stop = btn_start_stop;
		if (btn_start_stop == 1)
		{
			((CButton*)GetDlgItem(IDC_BUTTON_START))->SetWindowText(_T("Start"));
		}
		else //if (btn_start_stop == 0)
		{
			((CButton*)GetDlgItem(IDC_BUTTON_START))->SetWindowText(_T("Stop"));
		}
	}
	if (prev_btn_previous != btn_previous) 
	{
		prev_btn_previous = btn_previous; 
		((CButton*)GetDlgItem(IDC_BUTTON_PREVIOUS))->EnableWindow(btn_previous);
	}
	if (prev_btn_next != btn_next)
	{
		prev_btn_next = btn_next;
		((CButton*)GetDlgItem(IDC_BUTTON_NEXT))->EnableWindow(btn_next);
	}
	if (prev_btn_close != btn_close)
	{
		prev_btn_close = btn_close;
		((CButton*)GetDlgItem(IDC_BUTTON_CLOSE))->EnableWindow(btn_close);
	}
}

// Step No 2/3 일 때, touch 상태를 표시 한다 
void CSetupUserModeAutoTeachDlg::update_tool_touch_state()
{
	static int prev_step1_state = -1;
	static int prev_step2_state = -1; 

	CRect	rcCheck;
	int		curr_touch_signal = pa::PPAStatus->GetPAStatus()->bInput[pa::IN10002_AutoCalibration];
	BOOL	is_redraw = FALSE; 

	if (nWorkStepNo_ == 2)
	{
		rcCheck = CRect(894+20+2, 406+28, 912+20+2, 423+28);
		if (prev_step2_state != curr_touch_signal)
		{
			prev_step2_state = curr_touch_signal; 
			is_redraw = TRUE; 
		}
	}
	else if (nWorkStepNo_ == 3)
	{
		rcCheck = CRect(539+20+2, 406+28, 551+20+2, 418+28);
		if (prev_step1_state != curr_touch_signal)
		{
			prev_step1_state = curr_touch_signal; 
			is_redraw = TRUE; 
		}
	}

	if (is_redraw)
	{
		hcutil::CCanvasCELayer* player =  pCanvasCE_->GetCanvasCELayerMgr()->Get(nWorkStepNo_+2);

		COLORREF clr = (curr_touch_signal) ? RGB(0, 0, 255) : RGB(230, 230, 230);
		player->FillSolidRect(&rcCheck, clr);

		rcCheck.InflateRect(2, 2, 2, 2);
		InvalidateRect(&rcCheck, FALSE);
	}

}

void CSetupUserModeAutoTeachDlg::update_progress(void)
{
	static int PREV_PROG = -1;
	pa::EN_RUNMODE currRunMode = pa::PPAStatus->GetRunMode();
	int prog;

	switch (currRunMode)
	{	
	case pa::EN_RUNMODE::RUNMODE_RUN:
	case pa::EN_RUNMODE::RUNMODE_TOSTOP:
	case pa::EN_RUNMODE::RUNMODE_TORUN:
		{
			prog = (pa::PPAStatus->GetThreadState()->nToolPocketAutoTeachingStepCount / 30.0 * 100.0);
			if (prog < 0) { prog = 0; }
			if (prog > 100) { prog = 100; }
		}
		break;

	default: 
		prog = 0;
		break;
	}

	if (PREV_PROG != prog)
	{
		PREV_PROG = prog;
		((CProgressCtrl*)GetDlgItem(IDC_PROGRESS))->SetPos((int)prog);
	}
}


void CSetupUserModeAutoTeachDlg::OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
//	CDialogListPage::OnDrawItem(nIDCtl, lpDrawItemStruct);
	UINT state;
	CDC dc;
	RECT rctBtn;
	TCHAR buffer[MAX_PATH];           //To store the Caption of the button.
	ZeroMemory(buffer,MAX_PATH );     //Intializing the buffer to zero

	dc.Attach(lpDrawItemStruct->hDC);  // Get the Button DC to CDC
	rctBtn = lpDrawItemStruct->rcItem;     //Store the Button rect to our local rect.
	dc.Draw3dRect(&rctBtn,RGB(191, 191, 191),RGB(191, 191, 191));
	rctBtn.left++;
	rctBtn.top++;
	rctBtn.right--;
	rctBtn.bottom--;

	switch (nIDCtl)
	{
	case IDC_BUTTON_PREVIOUS:
	case IDC_BUTTON_NEXT:
		dc.FillSolidRect(&rctBtn, RGB(180, 180, 230));		//Setting the Text Background color
		dc.SetBkColor(RGB(180, 180, 230));					//Setting the Text Background color
		break;

	case IDC_BUTTON_CLOSE:
		dc.FillSolidRect(&rctBtn, RGB(180, 180, 230));		//Setting the Text Background color
		dc.SetBkColor(RGB(180, 180, 230));					//Setting the Text Background color
		break;

	case IDC_BUTTON_COLLET:
		dc.FillSolidRect(&rctBtn, RGB(180, 180, 230));		//Setting the Text Background color
		dc.SetBkColor(RGB(180, 180, 230));					//Setting the Text Background color
		break;

	case IDC_BUTTON_START:
		dc.FillSolidRect(&rctBtn, RGB(180, 180, 230));		//Setting the Text Background color
		dc.SetBkColor(RGB(180, 180, 230));					//Setting the Text Background color
		break;
	}

	dc.SetTextColor(RGB(0, 0, 0));							//Setting the Text Color

	state = lpDrawItemStruct->itemState;

	if (state & ODS_DISABLED)
	{
		dc.FillSolidRect(&rctBtn, pa::CLR_SETUP_MAIN);		//Setting the Text Background color
		dc.SetBkColor(pa::CLR_SETUP_MAIN);					//Setting the Text Background color
		dc.SetTextColor(RGB(131, 131, 131));				//Setting the Text Color
	}

	::GetWindowText(lpDrawItemStruct->hwndItem,buffer,MAX_PATH); //Get the Caption of Button Window 
	dc.DrawText(buffer,&rctBtn,DT_CENTER|DT_VCENTER|DT_SINGLELINE);//Redraw the  Caption of Button Window 

	dc.Detach();  // Detach the Button DC
}
