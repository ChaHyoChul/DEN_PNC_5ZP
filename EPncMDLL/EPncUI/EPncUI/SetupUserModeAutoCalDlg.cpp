// SetupUserModeAutoCalDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "SetupUserModeAutoCalDlg.h"
#include "MsgDlg.h"
#include "MsgDlgThread.h"

// CSetupUserModeAutoCalDlg 대화 상자입니다.

int CSetupUserModeAutoCalDlg::NUM_PAGE = 5; 

IMPLEMENT_DYNCREATE(CSetupUserModeAutoCalDlg, CDialogListPage)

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
	nPrevWorkStepNo_ = -1;
	nWorkStepNo_ = 0;
	selectStepPage();
	update_tool_number();
	initialize_blockclamp_button();

	SetTimer(1, 500, NULL);
}

void CSetupUserModeAutoCalDlg::StopPageWork()
{
	KillTimer(1);
}

void CSetupUserModeAutoCalDlg::UpdatePage()
{

}

void CSetupUserModeAutoCalDlg::initialize_blockclamp_button()
{
	CButton* pBtn = ((CButton*)GetDlgItem(IDC_BUTTON_BLOCK_CLAMP)); 

	if (pa::MODEL_INFO.GetAutoLoaderType() == pa::SModelInfo2::AL_TYPE_NONE) {
		pBtn->SetWindowText(_T(""));
		pBtn->EnableWindow(FALSE);
	}
	else {
		pBtn->SetWindowText(_T("Block\r\nClamp"));
		pBtn->EnableWindow(TRUE);
	} 
}

void CSetupUserModeAutoCalDlg::update_blockclamp_button()
{
	CButton* pBtn = ((CButton*)GetDlgItem(IDC_BUTTON_BLOCK_CLAMP)); 

	if (pa::MODEL_INFO.GetAutoLoaderType() == pa::SModelInfo2::AL_TYPE_NONE) {
		;
	}
	else {
		static int PREV_ENABLE = -1;
		BOOL isMotorStop	= pa::PPAStatus->GetPAStatus()->nRunStatus == 0 ? TRUE : FALSE; 
		BOOL isEnable		= (BOOL)( pa::PPAStatus->GetRunMode() == pa::RUNMODE_STOP && isMotorStop );

		if (isEnable == TRUE && (nWorkStepNo_ != 1 && nWorkStepNo_ != 4)) { isEnable = FALSE; }

		static int PREV_BLOCK_CLAMP = -1;
		int block_clamp = pa::PPAStatus->GetPAStatus()->bOutput[pa::OUT20053_AB_Gripper_Ungrip];

		if (PREV_ENABLE != isEnable) 
		{
			pBtn->EnableWindow(isEnable);
			PREV_ENABLE = isEnable;
		}
		if (PREV_BLOCK_CLAMP != block_clamp)
		{
			PREV_BLOCK_CLAMP = block_clamp;
			if (block_clamp == 0) {
				// unclamp 
				pBtn->SetWindowText(_T("Block Unclamp"));
			} else {
				// clamp 
				pBtn->SetWindowText(_T("Block Clamp"));
			}
		}
	} 
}

//////////////////////////////////////////////////////////////////////////

BEGIN_MESSAGE_MAP(CSetupUserModeAutoCalDlg, CDialogListPage)
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BUTTON_CLOSE, &CSetupUserModeAutoCalDlg::OnBnClickedButtonClose)
	ON_BN_CLICKED(IDC_BUTTON_PREVIOUS, &CSetupUserModeAutoCalDlg::OnBnClickedButtonPrevious)
	ON_BN_CLICKED(IDC_BUTTON_NEXT, &CSetupUserModeAutoCalDlg::OnBnClickedButtonNext)
	ON_BN_CLICKED(IDC_BUTTON_GET_TOOL, &CSetupUserModeAutoCalDlg::OnBnClickedButtonGetTool)
	ON_BN_CLICKED(IDC_BUTTON_START, &CSetupUserModeAutoCalDlg::OnBnClickedButtonStart)
	ON_WM_DRAWITEM()
	ON_BN_CLICKED(IDC_BUTTON_BLOCK_CLAMP, &CSetupUserModeAutoCalDlg::OnBnClickedButtonBlockClamp)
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
		RESOURCE_2_PATH, 
		(nNumAxis_ <= 4) ? _T("AutoCalStep4a_4.bmp") : _T("AutoCalStep4a_5.bmp"));
	strImageFilePathStep5.Format( _T("%s\\AutoCalStep5a.bmp"), RESOURCE_2_PATH);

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

	CPoint	ptLT(22, 30);//ptLT(20, 2);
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
	((CButton*)GetDlgItem(IDC_BUTTON_GET_TOOL))->SetFont(&fntOperButton_);
	((CButton*)GetDlgItem(IDC_BUTTON_START))->SetFont(&fntMoveButton_);
	((CButton*)GetDlgItem(IDC_BUTTON_BLOCK_CLAMP))->SetFont(&fntOperButton_);

	((CButton*)GetDlgItem(IDC_BUTTON_GET_TOOL))->EnableWindow(FALSE); //ShowWindow(SW_HIDE);
	((CButton*)GetDlgItem(IDC_BUTTON_START))->EnableWindow(FALSE); //ShowWindow(SW_HIDE);
	((CButton*)GetDlgItem(IDC_BUTTON_BLOCK_CLAMP))->EnableWindow(FALSE); //ShowWindow(SW_HIDE);

	//////////////////////////////////////////////////////////////////////////
	// Step2의 ToolNo 영역 초기화 
	rcToolNo_.SetRect(220+20, 326+2, 283+20, 354+2);

	reposbutton((CButton*)GetDlgItem(IDC_BUTTON_PREVIOUS));
	reposbutton((CButton*)GetDlgItem(IDC_BUTTON_NEXT));
	reposbutton((CButton*)GetDlgItem(IDC_BUTTON_CLOSE));
	reposbutton((CButton*)GetDlgItem(IDC_BUTTON_GET_TOOL));
	reposbutton((CButton*)GetDlgItem(IDC_BUTTON_START));
	reposbutton((CButton*)GetDlgItem(IDC_BUTTON_BLOCK_CLAMP));

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

//메뉴 버튼 위치 변경
void CSetupUserModeAutoCalDlg::reposbutton(CButton* Cbuttn)
{
	CRect Cbuttonpos;
	Cbuttn->GetWindowRect( &Cbuttonpos );
	ScreenToClient( &Cbuttonpos );

	int top=Cbuttonpos.top;
	int bottom=Cbuttonpos.bottom;
	int left=Cbuttonpos.left;
	int right=Cbuttonpos.right;
	double newheight=646.0/671;
	double newwidth=1279.0/878;

	int newtop=(int)(top*newheight+0.5);
	int newbottom=(int)(bottom*newheight+0.5);

	int newleft=(int)(left*newwidth+0.5);
	int newright=(int)(right*newwidth+0.5);

	Cbuttn->MoveWindow(newleft,newtop, newright-newleft,newbottom-newtop);
	Cbuttn->GetWindowRect( &Cbuttonpos );
	ScreenToClient( &Cbuttonpos );
}


void CSetupUserModeAutoCalDlg::OnDestroy()
{
	CDialogListPage::OnDestroy();

	brhBackgound_.DeleteObject();
	brhMoveButton_.DeleteObject();
	brhCloseButton_.DeleteObject();
	brhColletButton_.DeleteObject();
	brhStartButton_.DeleteObject();

	fntMoveButton_.DeleteObject();
	fntOperButton_.DeleteObject();
	fntStepNum_.DeleteObject();
	fntToolNo_.DeleteObject();

	if (pCanvasCE_)
	{
		delete pCanvasCE_;
		pCanvasCE_ = NULL;
	}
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
// 		int nButtonID = pWnd->GetDlgCtrlID();
// 		switch (nButtonID)
// 		{
// 		case IDC_BUTTON_PREVIOUS:
// 		case IDC_BUTTON_NEXT:
// 			hbr = (HBRUSH)brhMoveButton_;
// 			break;
// 		case IDC_BUTTON_CLOSE:
// 			hbr = (HBRUSH)brhCloseButton_;
// 			break; 
// 		case IDC_BUTTON_GET_TOOL:
// 			hbr = (HBRUSH)brhColletButton_;
// 			break;
// 		case IDC_BUTTON_START:
// 			hbr = (HBRUSH)brhStartButton_;
// 			break;
// 		}
	}
	else 
	{
		pDC->SetBkMode(TRANSPARENT);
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
		update_blockclamp_button();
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

void CSetupUserModeAutoCalDlg::OnBnClickedButtonClose()
{
	ASSERT(pWndParent_);
	pWndParent_->PostMessage(WM_SETUP, (WPARAM)SETUP_BACK, (LPARAM)0);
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

void CSetupUserModeAutoCalDlg::OnBnClickedButtonGetTool()
{
	int cal_tool_number = (int)(pa::PPAStatus->GetAutoCalCoordinateOffsetParam()->fParam[pa::SAutoCalCoordinateOffsetParam::PARAM_TOOL_NO]);
	char szCmd[16];
	CString strBtn;

	((CButton*)GetDlgItem(IDC_BUTTON_GET_TOOL))->GetWindowText(strBtn);

	if (strBtn == CString(_T("Get Tool")))
	{
		CString strMsg;
		strMsg.Format(_T("do you want to get %d tool ?"), cal_tool_number);
		CMsgDlgThread::GetInstance()->Show(CMsgDlg::TYPE_OKCANCEL, CMsgDlg::ICON_QUEST, strMsg);
		CMsgDlg::EN_RET ret = CMsgDlgThread::GetInstance()->Wait();

		if (ret == CMsgDlg::RET_OK)
		{
			PPNC_IPC_CLIENT->Move_ReadyPos_For_AutoCal();
		}
	}
	else 
	{
		CString strMsg;
		if (pa::PPAStatus->GetPAStatus()->nSpindleClamp == 0)
		{
			strMsg.Format(_T("do you want to open collet ?"));
			CMsgDlgThread::GetInstance()->Show(CMsgDlg::TYPE_OKCANCEL, CMsgDlg::ICON_QUEST, strMsg);
			CMsgDlg::EN_RET ret = CMsgDlgThread::GetInstance()->Wait();
			if (ret == CMsgDlg::RET_OK)
			{
				((CButton*)GetDlgItem(IDC_BUTTON_GET_TOOL))->SetWindowText(_T("Collet Close"));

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
				((CButton*)GetDlgItem(IDC_BUTTON_GET_TOOL))->SetWindowText(_T("Collet Open"));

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
		else 
		{
			for (int i = 0; i<5; i++) {
				pCanvasCE_->GetCanvasCELayerMgr()->Get(i+2)->SetIsDrawing(FALSE);
			}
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

#ifdef _STANDARD_COORD_
			if (nNumAxis_ == 4) 
			{
				pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[3] = 0;
				pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[4] = 0;
				pa::PPAStatus->GetThreadState()->hAutoCal_RotateAxis = pa::AXIS_B;
			} 
			else 
			{
				pa::PPAStatus->GetThreadState()->hAutoCal_RotateAxis = pa::AXIS_A;
			}
#else 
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
#endif 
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
		((CButton*)GetDlgItem(IDC_BUTTON_GET_TOOL))->SetWindowText(_T("Get Tool"));
		((CButton*)GetDlgItem(IDC_BUTTON_GET_TOOL))->EnableWindow(FALSE); //ShowWindow(SW_HIDE);
		((CButton*)GetDlgItem(IDC_BUTTON_START))->EnableWindow(FALSE); //ShowWindow(SW_HIDE);
		((CButton*)GetDlgItem(IDC_BUTTON_BLOCK_CLAMP))->EnableWindow(FALSE); //ShowWindow(SW_HIDE);
		break;
	case 1: 
		((CButton*)GetDlgItem(IDC_BUTTON_GET_TOOL))->EnableWindow(TRUE); //ShowWindow(SW_SHOW);
		((CButton*)GetDlgItem(IDC_BUTTON_START))->EnableWindow(FALSE); //ShowWindow(SW_HIDE);
		((CButton*)GetDlgItem(IDC_BUTTON_BLOCK_CLAMP))->EnableWindow(TRUE); //ShowWindow(SW_SHOW);
		break;
	case 3: 
		((CButton*)GetDlgItem(IDC_BUTTON_GET_TOOL))->EnableWindow(FALSE); //ShowWindow(SW_HIDE);
		((CButton*)GetDlgItem(IDC_BUTTON_START))->EnableWindow(TRUE); //ShowWindow(SW_SHOW);
		((CButton*)GetDlgItem(IDC_BUTTON_BLOCK_CLAMP))->EnableWindow(FALSE); //ShowWindow(SW_HIDE);
		break;
	case 4: 
		if (pa::PPAStatus->GetPAStatus()->nSpindleClamp == 0)
		{
			((CButton*)GetDlgItem(IDC_BUTTON_GET_TOOL))->SetWindowText(_T("Collet Open"));
		}
		else 
		{
			((CButton*)GetDlgItem(IDC_BUTTON_GET_TOOL))->SetWindowText(_T("Collet Close"));
		}
		((CButton*)GetDlgItem(IDC_BUTTON_GET_TOOL))->EnableWindow(TRUE); //ShowWindow(SW_SHOW);
		((CButton*)GetDlgItem(IDC_BUTTON_START))->EnableWindow(FALSE); //ShowWindow(SW_HIDE);
		((CButton*)GetDlgItem(IDC_BUTTON_BLOCK_CLAMP))->EnableWindow(TRUE); //ShowWindow(SW_SHOW);
		break;
	}
}

void CSetupUserModeAutoCalDlg::updateWorkStepNo()
{

}


void CSetupUserModeAutoCalDlg::update_button_state()
{
	static int prev_btn_start = -1;
	static int prev_btn_previous = -1;
	static int prev_btn_next = -1;
	static int prev_btn_close = -1;

	pa::EN_RUNMODE currRunMode = pa::PPAStatus->GetRunMode();
	int btn_start = 1;
	int btn_previous = 1;
	int btn_next = 1;
	int btn_close = 1;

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
		break; 

	case pa::EN_RUNMODE::RUNMODE_INIT:
	case pa::EN_RUNMODE::RUNMODE_ERROR:
	default:
		//((CButton*)GetDlgItem(IDC_BUTTON_START))->SetWindowText(_T(""));
		btn_start = 1;
		btn_previous = 1;
		btn_next = 1;
		btn_close = 1;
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
		rcCheck = CRect(720+20+2, 433+2+28, 732+20+2, 445+2+28);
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
		rcCheck = CRect(521+20+2, 445+2+28, 533+20+2, 457+2+28);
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
		rcWorkState_[0].SetRect(519, 273, 534, 288);
		rcWorkState_[1].SetRect(519, 299, 534, 315);
		rcWorkState_[2].SetRect(519, 326, 534, 342);
		rcWorkState_[3].SetRect(519, 354, 534, 369);

		for (int i = 0; i<4; i++)
		{
			rcWorkState_[i].left += 20+2;
			rcWorkState_[i].top += 2+28;
			rcWorkState_[i].right += 20+2;
			rcWorkState_[i].bottom += 2+28;
			rcWorkState_[i].DeflateRect(2, 2, 1, 1);
		}
	}
	else
	{
		// 5축의 측정 순서에 맞게 Box 순서를 바꾼다 
		rcWorkState_[0].SetRect(519, 273, 534, 288);
		rcWorkState_[1].SetRect(519, 299, 534, 315);
		rcWorkState_[3].SetRect(519, 326, 534, 342);
		rcWorkState_[2].SetRect(519, 354, 534, 369);
		rcWorkState_[4].SetRect(519, 381, 534, 396);
		rcWorkState_[5].SetRect(519, 408, 534, 423);

		for (int i = 0; i<6; i++)
		{
			rcWorkState_[i].left += 20+2;
			rcWorkState_[i].top += 2+28;
			rcWorkState_[i].right += 20+2;
			rcWorkState_[i].bottom += 2+28;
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

void CSetupUserModeAutoCalDlg::OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct)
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

	case IDC_BUTTON_GET_TOOL:
		dc.FillSolidRect(&rctBtn, RGB(180, 180, 230));		//Setting the Text Background color
		dc.SetBkColor(RGB(180, 180, 230));					//Setting the Text Background color
		break;

	case IDC_BUTTON_START:
		dc.FillSolidRect(&rctBtn, RGB(180, 180, 230));		//Setting the Text Background color
		dc.SetBkColor(RGB(180, 180, 230));					//Setting the Text Background color
		break;

	case IDC_BUTTON_BLOCK_CLAMP:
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

void CSetupUserModeAutoCalDlg::OnBnClickedButtonBlockClamp()
{
	BOOL b = (BOOL)(pa::PPAStatus->GetPAStatus()->bOutput[pa::OUT20053_AB_Gripper_Ungrip] == 0); 

	CString strMsg;
	if (b) {
		strMsg.Format(_T("do you want to ungrip holder ?"));
	} else {
		strMsg.Format(_T("do you want to grip holder ?"));
	}
	CMsgDlgThread::GetInstance()->Show(CMsgDlg::TYPE_OKCANCEL, CMsgDlg::ICON_QUEST, strMsg);
	CMsgDlg::EN_RET ret = CMsgDlgThread::GetInstance()->Wait();

	if (ret != CMsgDlg::RET_OK)
	{
		return ;
	}

	if (b)
	{
#ifdef _STANDARD_COORD_ 
		// A축 이동 
		PPNC_IPC_CLIENT->SendMDACommand("G00 G90 G54 A0");
#else 
		// B축 이동 
		PPNC_IPC_CLIENT->SendMDACommand("G00 G90 G54 B0");
#endif 
		Sleep(500);
		while (TRUE)
		{
			if (theApp.MotionDone(TRUE)) { break; }
			if (pa::PPAStatus->GetRunMode() == pa::RUNMODE_ERROR) { return; }
			Sleep(100);
		}
		Sleep(100);
		// 0이면 Ungrip 한다 
		PPNC_IPC_CLIENT->BlockClamp(FALSE);
	}
	else 
	{
		// 1이면 Grip 한다 
		PPNC_IPC_CLIENT->BlockClamp(TRUE);
	}
}
