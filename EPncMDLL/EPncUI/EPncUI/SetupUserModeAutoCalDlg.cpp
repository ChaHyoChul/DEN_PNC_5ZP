// SetupUserModeAutoCalDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "SetupUserModeAutoCalDlg.h"


// CSetupUserModeAutoCalDlg 대화 상자입니다.

IMPLEMENT_DYNCREATE(CSetupUserModeAutoCalDlg, CDialogListPage)

int CSetupUserModeAutoCalDlg::NUM_PAGE = 5; 

CSetupUserModeAutoCalDlg::CSetupUserModeAutoCalDlg(CWnd* pParent /*=NULL*/)
	: CDialogListPage(CSetupUserModeAutoCalDlg::IDD, pParent)
{
	pWndParent_ = NULL;
	nPrevWorkStepNo_ = -1; 
	nWorkStepNo_ = 0;
	nIsPressStopButton_ = -1;
}

CSetupUserModeAutoCalDlg::~CSetupUserModeAutoCalDlg()
{
}

void CSetupUserModeAutoCalDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogListPage::DoDataExchange(pDX);
}

void CSetupUserModeAutoCalDlg::StartPageWork()
{
	// Page 번호를 초기화 한다 
	nWorkStepNo_ = 0;
	selectStepPage();
	update_tool_number();

	SetTimer(1, 500, NULL);
}

void CSetupUserModeAutoCalDlg::StopPageWork()
{
	KillTimer(1);
}

void CSetupUserModeAutoCalDlg::UpdatePage()
{

}

//////////////////////////////////////////////////////////////////////////

BEGIN_MESSAGE_MAP(CSetupUserModeAutoCalDlg, CDialogListPage)
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BUTTON_PREVIOUS, &CSetupUserModeAutoCalDlg::OnBnClickedButtonPrevious)
	ON_BN_CLICKED(IDC_BUTTON_NEXT, &CSetupUserModeAutoCalDlg::OnBnClickedButtonNext)
	ON_BN_CLICKED(IDC_BUTTON_TOOL, &CSetupUserModeAutoCalDlg::OnBnClickedButtonTool)
	ON_BN_CLICKED(IDC_BUTTON_START, &CSetupUserModeAutoCalDlg::OnBnClickedButtonStart)
	ON_BN_CLICKED(IDC_BUTTON_CLOSE, &CSetupUserModeAutoCalDlg::OnBnClickedButtonClose)
END_MESSAGE_MAP()

//////////////////////////////////////////////////////////////////////////
// CSetupUserModeAutoCalDlg 메시지 처리기입니다.
//////////////////////////////////////////////////////////////////////////

BOOL CSetupUserModeAutoCalDlg::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE))
		return TRUE;

	return CDialogListPage::PreTranslateMessage(pMsg);
}

void CSetupUserModeAutoCalDlg::PreInitDialog()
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
	// 
	nNumAxis_ = pa::MODEL_INFO.GetNumAxis();
	init_work_state_rect();

	//////////////////////////////////////////////////////////////////////////
	strImageFilePath.Format( _T("%s\\Background_setup.bmp"), RESOURCE_2_PATH );
	strImageFilePathStep1.Format( _T("%s\\AutoCalStep1a.bmp"), RESOURCE_2_PATH);
	strImageFilePathStep2.Format( _T("%s\\AutoCalStep2a.bmp"), RESOURCE_2_PATH);
	strImageFilePathStep3.Format( _T("%s\\AutoCalStep3a.bmp"), RESOURCE_2_PATH);
	strImageFilePathStep4.Format(_T("%s\\%s"), 
		RESOURCE_PATH, 
		(nNumAxis_ <= 4) ? _T("AutoCalStep4a_4.bmp") : _T("AutoCalStep4a_5.bmp"));
	strImageFilePathStep5.Format( _T("%s\\AutoCalStep5a.bmp"), RESOURCE_2_PATH);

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

	//CPoint pt(20, 20);
	CPoint	ptLT(20, 2);
	CPoint	ptSize(986, 492);
	pCanvasCE_->GetCanvasCELayerMgr()->Get(2)->LoadImageFormFile(strImageFilePathStep1, ptLT, ptSize);
	pCanvasCE_->GetCanvasCELayerMgr()->Get(3)->LoadImageFormFile(strImageFilePathStep2, ptLT, ptSize);
	pCanvasCE_->GetCanvasCELayerMgr()->Get(4)->LoadImageFormFile(strImageFilePathStep3, ptLT, ptSize);
	pCanvasCE_->GetCanvasCELayerMgr()->Get(5)->LoadImageFormFile(strImageFilePathStep4, ptLT, ptSize);
	pCanvasCE_->GetCanvasCELayerMgr()->Get(6)->LoadImageFormFile(strImageFilePathStep5, ptLT, ptSize);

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

BOOL CSetupUserModeAutoCalDlg::OnInitDialog()
{
	CDialogListPage::OnInitDialog();

	//////////////////////////////////////////////////////////////////////////
	// Brush 초기화 
	brhBackgound_.CreateSolidBrush(RGB(180, 180, 230));
	brhMoveButton_.CreateSolidBrush(RGB(180, 180, 230));
	brhCloseButton_.CreateSolidBrush(RGB(180, 180, 230));
	brhColletButton_.CreateSolidBrush(RGB(180, 180, 230));
	brhStartButton_.CreateSolidBrush(RGB(180, 180, 230));

	//////////////////////////////////////////////////////////////////////////
	// Font 초기화 
	fntMoveButton_.CreateFont(
		22, 0, 
		0, 0, FW_BOLD, //FW_NORMAL, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial"));

	fntOperButton_.CreateFont(
		17, 0, 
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

	fntToolNo_.CreateFont(
		18, 0, 
		0, 0, FW_BOLD, //FW_NORMAL, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial"));

	//////////////////////////////////////////////////////////////////////////
	// 
	((CButton*)GetDlgItem(IDC_BUTTON_PREVIOUS))->SetFont(&fntMoveButton_);
	((CButton*)GetDlgItem(IDC_BUTTON_NEXT))->SetFont(&fntMoveButton_);
	((CButton*)GetDlgItem(IDC_BUTTON_CLOSE))->SetFont(&fntMoveButton_);
	((CButton*)GetDlgItem(IDC_BUTTON_TOOL))->SetFont(&fntOperButton_);
	((CButton*)GetDlgItem(IDC_BUTTON_START))->SetFont(&fntMoveButton_);

	((CButton*)GetDlgItem(IDC_BUTTON_TOOL))->ShowWindow(SW_HIDE);
	((CButton*)GetDlgItem(IDC_BUTTON_START))->ShowWindow(SW_HIDE);

	//////////////////////////////////////////////////////////////////////////
	// Step No. 영역 초기화 
// 	hcutil::GetControlPos(IDC_STATIC_STEP_NUM, this, &rcWorkStep_, TRUE);
	// Step2의 ToolNo 영역 초기화 
	rcToolNo_.SetRect(220+20, 326+2, 283+20, 354+2);

	return TRUE;
}

void CSetupUserModeAutoCalDlg::OnDestroy()
{
	brhBackgound_.DeleteObject();
	brhMoveButton_.DeleteObject();
	brhCloseButton_.DeleteObject();
	brhColletButton_.DeleteObject();
	brhStartButton_.DeleteObject();

	fntMoveButton_.DeleteObject();
	fntOperButton_.DeleteObject();
	fntStepNum_.DeleteObject();
	fntToolNo_.DeleteObject();

	CDialogListPage::OnDestroy();
}

void CSetupUserModeAutoCalDlg::OnPaint()
{
	CPaintDC dc(this);

	if (pCanvasCE_)
	{
		pCanvasCE_->Draw(dc.m_hDC, dc.m_ps.rcPaint);
	}
}

HBRUSH CSetupUserModeAutoCalDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogListPage::OnCtlColor(pDC, pWnd, nCtlColor);

	pDC->SetBkMode(TRANSPARENT);

	if (nCtlColor == 4)
	{
		hbr = (HBRUSH)brhBackgound_;
	}
	else if (nCtlColor == CTLCOLOR_BTN)
	{
		int nButtonID = pWnd->GetDlgCtrlID();
		switch (nButtonID)
		{
		case IDC_BUTTON_PREVIOUS:
		case IDC_BUTTON_NEXT:
			hbr = (HBRUSH)brhMoveButton_;
			break;
		case IDC_BUTTON_CLOSE:
			hbr = (HBRUSH)brhCloseButton_;
			break; 
		case IDC_BUTTON_TOOL:
			hbr = (HBRUSH)brhColletButton_;
			break;
		case IDC_BUTTON_START:
			hbr = (HBRUSH)brhStartButton_;
			break;
		}
	}
	else 
	{
		hbr = (HBRUSH)brhBackgound_;
	}

	return hbr;
}

void CSetupUserModeAutoCalDlg::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent == 1)
	{
		KillTimer(1);

		update_button_state();
		update_tool_touch_state();
		update_tool_number();

		if (nNumAxis_ <= 4)
		{
			update_work_state_for_4axis();
		}
		else 
		{
			update_work_state_for_5axis();
		}

		if (IsWindowVisible())
		{
			SetTimer(1, 100, NULL);
		}
	}

	CDialogListPage::OnTimer(nIDEvent);
}

void CSetupUserModeAutoCalDlg::OnBnClickedButtonPrevious()
{
	if (nWorkStepNo_ > 0)
	{
		nWorkStepNo_--;
		selectStepPage();
	}
}

void CSetupUserModeAutoCalDlg::OnBnClickedButtonNext()
{
	if (nWorkStepNo_ < CSetupUserModeAutoCalDlg::NUM_PAGE)
	{
		nWorkStepNo_++;
		selectStepPage();
	}
}

void CSetupUserModeAutoCalDlg::OnBnClickedButtonTool()
{
	int cal_tool_number = (int)(pa::PPAStatus->GetAutoCalCoordinateOffsetParam()->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_TOOL_NO]);
	char szCmd[16];
	CString strBtn;

	((CButton*)GetDlgItem(IDC_BUTTON_TOOL))->GetWindowText(strBtn);

	if (strBtn == CString(_T("Get Tool")))
	{
		CString strMsg;
		strMsg.Format(_T("do you want to get %d tool ?"), cal_tool_number);
		CMsgDlgThread::GetInstance()->Show(CMsgDlg::TYPE_OKCANCEL, CMsgDlg::ICON_QUEST, strMsg);
		CMsgDlg::EN_RET ret = CMsgDlgThread::GetInstance()->Wait();

		if (ret == CMsgDlg::RET_OK)
		{
			// 			memset((void*)szCmd, 0, 16);
			// 			sprintf_s(szCmd, 15, "T%d", cal_tool_number);
			// 			PPNC_IPC_CLIENT->SendMDACommand(szCmd);
			PPNC_IPC_CLIENT->Move_ReadyPos_For_AutoCal();
		}
	}
	else 
	{
		// 		else if (strBtn == CString(_T("Collet Open")))
		// 		{
		// 			CString strMsg;
		// 			strMsg.Format(_T("do you want to return tool [%d] ?"), cal_tool_number);
		// 			CMsgDlgThread::GetInstance()->Show(CMsgDlg::TYPE_OKCANCEL, CMsgDlg::ICON_QUEST, strMsg);
		// 			CMsgDlg::EN_RET ret = CMsgDlgThread::GetInstance()->Wait();
		// 
		// 			if (ret == CMsgDlg::RET_OK)
		// 			{
		// 				memset((void*)szCmd, 0, 16);
		// 	//			sprintf_s(szCmd, 15, "M148");
		// 	//			PPNC_IPC_CLIENT->SendMDACommand(szCmd);
		// 				PPNC_IPC_CLIENT->ToolClamp(TRUE);
		// 			}
		// 		}

		CString strMsg;
		if (pa::PPAStatus->GetPAStatus()->nSpindleClamp == 0)
		{
			strMsg.Format(_T("do you want to open collet ?"));
			CMsgDlgThread::GetInstance()->Show(CMsgDlg::TYPE_OKCANCEL, CMsgDlg::ICON_QUEST, strMsg);
			CMsgDlg::EN_RET ret = CMsgDlgThread::GetInstance()->Wait();
			if (ret == CMsgDlg::RET_OK)
			{
				((CButton*)GetDlgItem(IDC_BUTTON_TOOL))->SetWindowText(_T("Collet Close"));

				PPNC_IPC_CLIENT->ToolClamp(TRUE);
			}
		}
		else 
		{
			strMsg.Format(_T("do you want to close collet ?"));
			CMsgDlgThread::GetInstance()->Show(CMsgDlg::TYPE_OKCANCEL, CMsgDlg::ICON_QUEST, strMsg);
			CMsgDlg::EN_RET ret = CMsgDlgThread::GetInstance()->Wait();
			if (ret == CMsgDlg::RET_OK)
			{
				((CButton*)GetDlgItem(IDC_BUTTON_TOOL))->SetWindowText(_T("Collet Open"));

				PPNC_IPC_CLIENT->ToolClamp(FALSE);
				PPNC_IPC_CLIENT->SendMDACommand("M139");
			}
		}
	}
}

void CSetupUserModeAutoCalDlg::OnBnClickedButtonStart()
{
	CString strBtn;
	CString strMsg;

	((CButton*)GetDlgItem(IDC_BUTTON_START))->GetWindowText( strBtn );

	if (strBtn == CString(_T("Start")))
	{
		strMsg.Format(_T("do you want to start auto calibration ?"));
		CMsgDlgThread::GetInstance()->Show(CMsgDlg::TYPE_OKCANCEL, CMsgDlg::ICON_QUEST, strMsg);
		CMsgDlg::EN_RET ret = CMsgDlgThread::GetInstance()->Wait();

		if (ret == CMsgDlg::RET_OK) 
		{
			nIsPressStopButton_ = 0;
			PPNC_IPC_CLIENT->Start_AutoCal_CoordinateOffset();
		}
	}
	else if (strBtn == CString( _T("Stop")))
	{
		strMsg.Format(_T("do you want to stop auto calibration ?"));
		CMsgDlgThread::GetInstance()->Show(CMsgDlg::TYPE_OKCANCEL, CMsgDlg::ICON_QUEST, strMsg);
		CMsgDlg::EN_RET ret = CMsgDlgThread::GetInstance()->Wait();

		if (ret == CMsgDlg::RET_OK) 
		{
			nIsPressStopButton_ = -1;

			// 초기화 하지 않고, 이어서 실행되는지 확인 
			// 			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[0] = 0; 
			// 			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[1] = 0;
			// 			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[2] = 0;
			// 			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[3] = 0;
			// 			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[4] = 0;
			// 			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[5] = 0;
			// 			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[6] = 0;
			// 			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[7] = 0;

			PPNC_IPC_CLIENT->Stop_AutoCal_CoordinateOffset();
		}
	}
}

void CSetupUserModeAutoCalDlg::OnBnClickedButtonClose()
{
	ASSERT(pWndParent_);
	pWndParent_->PostMessage(WM_SETUP, (WPARAM)SETUP_BACK, (LPARAM)0);
}

void CSetupUserModeAutoCalDlg::selectStepPage()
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

		if (nWorkStepNo_ == 3)
		{
			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[0] = 1; // Dummy		//((CButton*)GetDlgItem(IDC_CHECK_DUMMY))->GetCheck();
			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[1] = 1; // A			//((CButton*)GetDlgItem(IDC_CHECK_AAXIS_HORIZ))->GetCheck();
			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[2] = 1; // X			//((CButton*)GetDlgItem(IDC_CHECK_XAXIS_CENTER))->GetCheck();
			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[3] = 1; // B			//((CButton*)GetDlgItem(IDC_CHECK_BAXIS_HORIZ))->GetCheck();
			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[4] = 1; // Y			//((CButton*)GetDlgItem(IDC_CHECK_YAXIS_CENTER))->GetCheck();
			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[5] = 1; // Z			// ((CButton*)GetDlgItem(IDC_CHECK_ZAXIS_ORG_OFFSET))->GetCheck();
			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[6] = 0;			// ((CButton*)GetDlgItem(IDC_CHECK_AB_DISTANCE))->GetCheck();
			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[7] = 0;			// ((CButton*)GetDlgItem(IDC_CHECK_XY_ROTATION))->GetCheck();

			if (nNumAxis_ == 4) 
			{
				pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[3] = 0;
				pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[4] = 0;
				pa::PPAStatus->GetThreadState()->hAutoCal_RotateAxis = pa::AXIS_A;
			} 
			else 
			{
				pa::PPAStatus->GetThreadState()->hAutoCal_RotateAxis = pa::AXIS_B;
			}
		}
	}
}

void CSetupUserModeAutoCalDlg::updateStepPage()
{
	switch (nWorkStepNo_)
	{
	case 0: 
	case 2: 
	default:
		((CButton*)GetDlgItem(IDC_BUTTON_TOOL))->SetWindowText(_T("Get Tool"));
		((CButton*)GetDlgItem(IDC_BUTTON_TOOL))->ShowWindow(SW_HIDE);
		((CButton*)GetDlgItem(IDC_BUTTON_START))->ShowWindow(SW_HIDE);
		break;
	case 1: 
		((CButton*)GetDlgItem(IDC_BUTTON_TOOL))->ShowWindow(SW_SHOW);
		((CButton*)GetDlgItem(IDC_BUTTON_START))->ShowWindow(SW_HIDE);
		break;
	case 3: 
		((CButton*)GetDlgItem(IDC_BUTTON_TOOL))->ShowWindow(SW_HIDE);
		((CButton*)GetDlgItem(IDC_BUTTON_START))->ShowWindow(SW_SHOW);
		break;
	case 4: 
		//((CButton*)GetDlgItem(IDC_BUTTON_TOOL))->SetWindowText(_T("Collet Open"));
		if (pa::PPAStatus->GetPAStatus()->nSpindleClamp == 0)
		{
			((CButton*)GetDlgItem(IDC_BUTTON_TOOL))->SetWindowText(_T("Collet Open"));
		}
		else 
		{
			((CButton*)GetDlgItem(IDC_BUTTON_TOOL))->SetWindowText(_T("Collet Close"));
		}
		((CButton*)GetDlgItem(IDC_BUTTON_TOOL))->ShowWindow(SW_SHOW);
		((CButton*)GetDlgItem(IDC_BUTTON_START))->ShowWindow(SW_HIDE);
		break;
	}
}

void CSetupUserModeAutoCalDlg::updateWorkStepNo()
{
	// 	if (nPrevWorkStepNo_ != nWorkStepNo_)
	// 	{
	// 		// 현재 Step 번호를 업데이트 한다 
	// 		hcutil::CCanvasCELayer* pLayer = (hcutil::CCanvasCELayer*)pCanvasCE_->GetCanvasCELayerMgr()->Get(1);
	// 
	// 		if (pLayer)
	// 		{
	// 			CString strStep;
	// 			strStep.Format(_T("%d / %d"), nWorkStepNo_+1, CSetupUserModeAutoCalDlg::NUM_PAGE);
	// 
	// 			CFont* pOldFont = pLayer->SelectObject(&fntStepNum_);
	// 			int oldBkMode = pLayer->SetBkMode(TRANSPARENT);
	// 			COLORREF clrOld = pLayer->SetTextColor(RGB(0, 0, 0));
	// 
	// 			pLayer->FillSolidRect(&rcWorkStep_, RGB(230, 230, 230));
	// 			pLayer->DrawText(strStep, &rcWorkStep_, DT_CENTER|DT_VCENTER|DT_SINGLELINE);
	// 
	// 			pLayer->SelectObject(pOldFont);
	// 			pLayer->SetBkMode(oldBkMode);
	// 			pLayer->SetTextColor(clrOld);
	// 
	// 			InvalidateRect(&rcWorkStep_, FALSE);
	// 		}
	// 	}
}


void CSetupUserModeAutoCalDlg::update_button_state()
{
	static int prev_btn_start = -1;
	static int prev_btn_previous = -1;
	static int prev_btn_next = -1;
	static int prev_btn_close = -1;
	static int prev_btn_get_tool = -1;

	pa::EN_RUNMODE currRunMode = pa::PPAStatus->GetRunMode();
	int btn_start = 1;
	int btn_previous = 1;
	int btn_next = 1;
	int btn_close = 1;
	int btn_get_tool = 1;

	int cal_tool_number = (int)(pa::PPAStatus->GetAutoCalCoordinateOffsetParam()->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_TOOL_NO]);
	int current_tool_number =  pa::PPAStatus->GetPAStatus()->nCurrentToolNo;

	switch (currRunMode)
	{
	case pa::EN_RUNMODE::RUNMODE_STOP:
		// ((CButton*)GetDlgItem(IDC_BUTTON_START))->SetWindowText(_T("Start"));
		btn_start = 1;
		btn_previous = 1;
		btn_next = 1;
		btn_close = 1;
		btn_get_tool = 1;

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
		btn_start = 0;
		btn_previous = 0;
		btn_next = 0;
		btn_close = 0;
		btn_get_tool = 0;
		break; 

	case pa::EN_RUNMODE::RUNMODE_INIT:
	case pa::EN_RUNMODE::RUNMODE_ERROR:
	default:
		//((CButton*)GetDlgItem(IDC_BUTTON_START))->SetWindowText(_T(""));
		btn_start = 1;
		btn_previous = 1;
		btn_next = 1;
		btn_close = 1;
		btn_get_tool = 0;
		break;
	}

	if (nWorkStepNo_ == 0) btn_previous = 0; 
	else if (nWorkStepNo_ == NUM_PAGE-1) btn_next = 0; 
	if (nWorkStepNo_ == 1) 
	{
		// 툴 번호에 따라 Next 버튼 - 디버깅할 때 주석 처리 
		// btn_next = (cal_tool_number == current_tool_number) ? 1 : 0;
	}

	if (prev_btn_start != btn_start)
	{
		prev_btn_start = btn_start;
		if (btn_start == 1)
		{
			((CButton*)GetDlgItem(IDC_BUTTON_START))->SetWindowText(_T("Start"));
		}
		else 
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
	if (prev_btn_get_tool != btn_get_tool)
	{
		prev_btn_get_tool = btn_get_tool;
		((CButton*)GetDlgItem(IDC_BUTTON_TOOL))->EnableWindow(btn_get_tool);
	}
}

void CSetupUserModeAutoCalDlg::update_tool_touch_state()
{
	static int prev_step1_state = -1;
	static int prev_step2_state = -1; 

	CRect	rcCheck;
	int		curr_touch_signal = pa::PPAStatus->GetPAStatus()->bInput[pa::IN10002_AutoCalibration];
	BOOL	is_redraw = FALSE;  

	if (nWorkStepNo_ == 2)
	{
		// 720, 433, 732, 445, 
		// rcCheck = CRect(810+20, 411+2, 824+20, 425+2);
		rcCheck = CRect(720+20, 433+2, 732+20, 445+2);
		if (prev_step1_state != curr_touch_signal) 
		{
			prev_step1_state = curr_touch_signal; 
			is_redraw = TRUE;
		}
	}
	else if (nWorkStepNo_ == 3)
	{
		// 521, 445, 533, 457 
		// rcCheck = CRect(478+20, 430+2, 490+20, 442+2);
		rcCheck = CRect(521+20, 445+2, 533+20, 457+2);
		if (prev_step2_state != curr_touch_signal)
		{
			prev_step2_state = curr_touch_signal; 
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

// 현재 툴번호를 출력한다 
void CSetupUserModeAutoCalDlg::update_tool_number()
{
	// 	static int PREV_TOOL_NO = -1;
	// 	hcutil::CCanvasCELayer* player = pCanvasCE_->GetCanvasCELayerMgr()->Get(3);
	// 	CRect rcTemp = rcToolNo_;
	// 	int tool_number = 2;
	// 	CString str;
	// 	CFont* oldFont = (CFont*)player->SelectObject(&fntToolNo_);
	// 
	// 	// tool_number = (int)(pa::PPAStatus->GetAutoCalCoordinateOffsetParam()->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_TOOL_NO]);
	// 	tool_number =  pa::PPAStatus->GetPAStatus()->nCurrentToolNo;
	// 
	// 	if (PREV_TOOL_NO != tool_number)
	// 	{
	// 		PREV_TOOL_NO = tool_number;
	// 		str.Format(_T("%d"), tool_number);
	// 		rcTemp.DeflateRect(2, 2, 2, 2);
	// 		player->FillSolidRect(&rcTemp, RGB(180, 220, 180));
	// 		player->DrawText(str, &rcTemp, DT_CENTER|DT_VCENTER);
	// 		InvalidateRect(&rcTemp);
	// 		player->SelectObject(oldFont);
	// 	}
}

//////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////

void CSetupUserModeAutoCalDlg::init_work_state_rect()
{
	if (nNumAxis_ <= 4)
	{
		// 		rcWorkState_[0].SetRect(476, 259, 491, 274);
		// 		rcWorkState_[1].SetRect(476, 285, 491, 301);
		// 		rcWorkState_[2].SetRect(476, 311, 491, 326);
		// 		rcWorkState_[3].SetRect(476, 337, 491, 352);
		rcWorkState_[0].SetRect(519, 273, 534, 288);
		rcWorkState_[1].SetRect(519, 299, 534, 315);
		rcWorkState_[2].SetRect(519, 326, 534, 342);
		rcWorkState_[3].SetRect(519, 354, 534, 369);

		for (int i = 0; i<4; i++)
		{
			rcWorkState_[i].left += 20;
			rcWorkState_[i].top += 2;
			rcWorkState_[i].right += 20;
			rcWorkState_[i].bottom += 2;
			rcWorkState_[i].DeflateRect(2, 2, 1, 1);
		}
	}
	else
	{
		// 5축의 측정 순서에 맞게 Box 순서를 바꾼다 
		// 		rcWorkState_[0].SetRect(476+43, 258+15, 491+43, 274+15); 0 
		// 		rcWorkState_[1].SetRect(476+43, 284+15, 491+43, 300+15); 1  
		// 		rcWorkState_[2].SetRect(476+43, 338+15, 491+43, 352+15); 3 
		// 		rcWorkState_[3].SetRect(476+43, 312+15, 491+43, 328+15); 2 
		// 		rcWorkState_[4].SetRect(476+43, 365+15, 491+43, 380+15); 4 
		// 		rcWorkState_[5].SetRect(476+43, 390+15, 491+43, 406+15); 5 
		rcWorkState_[0].SetRect(519, 273, 534, 288);
		rcWorkState_[1].SetRect(519, 299, 534, 315);
		rcWorkState_[3].SetRect(519, 326, 534, 342);
		rcWorkState_[2].SetRect(519, 354, 534, 369);
		rcWorkState_[4].SetRect(519, 381, 534, 396);
		rcWorkState_[5].SetRect(519, 408, 534, 423);

		for (int i = 0; i<6; i++)
		{
			rcWorkState_[i].left += 20;
			rcWorkState_[i].top += 2;
			rcWorkState_[i].right += 20;
			rcWorkState_[i].bottom += 2;
			rcWorkState_[i].DeflateRect(2, 2, 1, 1);
		}
	}
}

void CSetupUserModeAutoCalDlg::update_work_state_for_4axis()
{
	int selected_items[] = {1, 1, 1, 0, 0, 1};

	update_work_state_for(selected_items);
}

void CSetupUserModeAutoCalDlg::update_work_state_for_5axis()
{	
	int selected_items[] = {1, 1, 1, 1, 1, 1};

	update_work_state_for(selected_items);
}

void CSetupUserModeAutoCalDlg::update_work_state_for(int selected_items[])
{
	static int PREV_SELECT[6] = {-1, -1, -1, -1, -1, -1};
	hcutil::CCanvasCELayer* player = (hcutil::CCanvasCELayer*)pCanvasCE_->GetCanvasCELayerMgr()->Get(5);
	int	index_workstate = 0;

	for (int i = 0; i<6; i++)
	{
		if (selected_items[i] == 1)
		{
			int curr_state = pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[i];
			if (PREV_SELECT[i] != curr_state)
			{
				PREV_SELECT[i] = curr_state; 

				COLORREF clr = (curr_state == 0) ? 
					RGB(230, 230, 230) : 
				RGB(0, 0, 255);

				player->FillSolidRect(rcWorkState_[index_workstate], clr);

				InvalidateRect(rcWorkState_[index_workstate], FALSE);
			}

			index_workstate++;
		}
	}
}


