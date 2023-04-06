// EPncUIDlg2.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "EPncUIDlg2.h"
#include "ErrorDlg.h"
#include "SetupDlg.h"
#include "MsgDlg.h"
#include "MsgDlgThread.h"
#include "FileCopyDlg.h"
#include "RestartDialog.h"
#include "NCFileMgrDlg2.h"
#include "Dbt.h"


//////////////////////////////////////////////////////////////////////////

double CEPncUIDlg2::F_CURRENT_RUN_RATE = 0.0;

//////////////////////////////////////////////////////////////////////////
// CEPncUIDlg2 대화 상자입니다.

IMPLEMENT_DYNAMIC(CEPncUIDlg2, CDialog)

CEPncUIDlg2::CEPncUIDlg2(CWnd* pParent /*=NULL*/)
	: CDialog(CEPncUIDlg2::IDD, pParent)
{
	pResourcePath_ = RESOURCE_2_PATH;
	bConnectedUsbMemory_ = FALSE;
	m_brModelInfo.CreateSolidBrush(RGB(255, 255, 255));
	m_brNCFileInfo.CreateSolidBrush(RGB(235, 234, 239));
	m_brProgressPercent.CreateSolidBrush(RGB(120, 120, 132));
	bToolButtonPressed_ = FALSE;
	isUSBConnected_ = FALSE;

	for (int i = 0; i<OPER_BTN_NUM; i++)
	{
		pOperButtonsEx_[i] = NULL;
	}
	pNCFileListBoxEx_ = NULL;
	pAutoLoaderStateWnd_ = NULL;

	for (int i = 0; i<STATUS_ICON_NUM; i++)
	{
		pIconWnd_[i] = NULL;
	}

	NewPos = NULL;

	bReadyPosButtonPressed_ = FALSE;
}

CEPncUIDlg2::~CEPncUIDlg2()
{

}

void CEPncUIDlg2::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CEPncUIDlg2, CDialog)
	ON_WM_PAINT()
	ON_WM_DESTROY()
	ON_WM_TIMER()
	ON_MESSAGE(WM_IMGBUTTONEX2_CLICKED, &CEPncUIDlg2::OnImgButtonExClicked)
	ON_MESSAGE(WM_AUTOLOADER_REFILL, &CEPncUIDlg2::OnAutoLoaderRefill)
	ON_MESSAGE(WM_USB_MEMORY, &CEPncUIDlg2::OnUsbMemory)
	ON_WM_NCHITTEST()
	ON_WM_MOVE()
	ON_WM_CTLCOLOR()
	ON_WM_DEVICECHANGE()
	ON_WM_WINDOWPOSCHANGING()
	ON_MESSAGE(WM_EPNCUI_QUIT, &CEPncUIDlg2::OnEPncUIDlgQuit)
	ON_MESSAGE(WM_SPLASH_STEP, &CEPncUIDlg2::OnSplashStep)
	ON_MESSAGE(WM_SETUP, &CEPncUIDlg2::OnSetup)
	ON_WM_CLOSE()
END_MESSAGE_MAP()

//////////////////////////////////////////////////////////////////////////
// CEPncUIDlg2 메시지 처리기입니다.
//////////////////////////////////////////////////////////////////////////

void CEPncUIDlg2::PreInitDialog()
{
	CString strImageFilePath;
	CDC*	pDC = GetDC();
	CRect	rcWnd;
	GetClientRect( &CUICRect_m );

	//프로그램 창 크기를 1280 X 800 변경 (embedded pc와 pc 에서 사이즈/비율이 다르게 나와서 변경함) 
	MoveWindow(100,100, 1280, 800);
	GetClientRect( &rcWnd );
	GetWindowRect( &rcWnd );

	hFntStatusTitle_.CreateFont(
		18, 0, 
		0, 0, FW_BOLD, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") );

	hFntStatus_.CreateFont(
		23, 0, 
		0, 0, FW_BOLD, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") );

	hFntRate_.CreateFont( 
		18, 0, 
		0, 0, FW_BOLD, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") );

	hFntNcFile_.CreateFont( 
		20, 0, 
		0, 0, FW_BOLD, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") );

	hFntModel_.CreateFont( 
		56, 0, 
		0, 0, FW_SEMIBOLD, //FW_BOLD, //FW_NORMAL, 
		FALSE, FALSE, FALSE, 
		DEFAULT_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") ); //_T("MS Sans Serif") );

	hFntMaxxLink_.CreateFont(
		30, 0, 
		0, 0, FW_SEMIBOLD, //FW_BOLD, //FW_NORMAL, 
		FALSE, FALSE, FALSE, 
		DEFAULT_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") ); //_T("MS Sans Serif") );

	init_status_layout();

	//////////////////////////////////////////////////////////////////////////
// 	strImageFilePath.Format( _T("%s\\Background.bmp"), pResourcePath_ );
// 	strImageFilePath.Format( _T("%s\\Background2.bmp"), pResourcePath_ );
	strImageFilePath.Format(_T("%s\\%s"), pResourcePath_, pa::MODEL_INFO.GetBkgndImageFileName());
	if (hcutil::IsExistFile(strImageFilePath))
	{
		TRACE("Exist\n");
	}
	else 
	{
		TRACE("Have not \n");
	}

	pCanvasCE_ = new hcutil::CCanvasCE();
	ASSERT(pCanvasCE_ );
	pCanvasCE_->Create( this, pDC->GetSafeHdc(), rcWnd.Width(), rcWnd.Height(), RGB(1, 1, 0) );
	nBackgroundLayerIndex_	= pCanvasCE_->GetCanvasCELayerMgr()->Add( FALSE, RGB(1, 1, 0) );
	nStatusLayerIndex_		= pCanvasCE_->GetCanvasCELayerMgr()->Add( TRUE, RGB(1, 1, 0) );
	ASSERT( nBackgroundLayerIndex_ != -1 );

	pCanvasCE_->GetCanvasCELayerMgr()->Get( nBackgroundLayerIndex_ )->LoadImageFormFile( strImageFilePath, CPoint(0, 0), CPoint(rcWnd.Width(), rcWnd.Height()) );
	//////////////////////////////////////////////////////////////////////////

	ReleaseDC( pDC );
	pDC = NULL;

	//
	hcutil::CCanvasCELayer* pLayer = pCanvasCE_->GetCanvasCELayerMgr()->Get(0);
	COLORREF clrPrev = pLayer->SetTextColor( RGB(160, 160, 160) );
	int nPrevMode = pLayer->SetBkMode( TRANSPARENT );
	CFont* pOldFont = (CFont*)pLayer->SelectObject( &hFntStatusTitle_ );

	pLayer->DrawText( _T("Tool"), &rcStatusArea_[STATUS_TOOL_TITLE], DT_LEFT );
	InvalidateRect( &rcStatusArea_[STATUS_TOOL_TITLE] );

	pLayer->DrawText( _T("Spindle"), &rcStatusArea_[STATUS_SPINDLE_TITLE], DT_LEFT );
	pLayer->DrawText( _T("FeedRate"), &rcStatusArea_[STATUS_FEEDRATE_TITLE], DT_LEFT );

	pLayer->SelectObject( &hFntStatusTitle_ );
	pLayer->DrawText( _T("Milling Time"), &rcStatusArea_[STATUS_MILLING_TIME_TITLE], DT_LEFT );

	pLayer->SelectObject( pOldFont );
	pLayer->SetBkMode( nPrevMode );
	pLayer->SetTextColor( clrPrev );

	CDialog::PreInitDialog();
}

void CEPncUIDlg2::init_status_layout()
{
	CRect	rcTemp;

	//////////////////////////////////////////////////////////////////////////
	// Tool 
	hcutil::GetControlPos2( IDC_STATIC_TOOL_TITLE, this, &rcTemp, &CUICRect_m, TRUE );
	rcStatusArea_[STATUS_TOOL_TITLE] = rcTemp;

	hcutil::GetControlPos2( IDC_STATIC_TOOL_STATUS_1, this, &rcTemp, &CUICRect_m, TRUE );
	rcStatusArea_[STATUS_TOOL_INFO1] = rcTemp;

	hcutil::GetControlPos2( IDC_STATIC_TOOL_STATUS_2_1, this, &rcTemp, &CUICRect_m, TRUE );
	rcStatusArea_[STATUS_TOOL_INFO2_1] = rcTemp;

	hcutil::GetControlPos2( IDC_STATIC_TOOL_STATUS_2_2, this, &rcTemp, &CUICRect_m, TRUE );
	rcStatusArea_[STATUS_TOOL_INFO2_2] = rcTemp;

	hcutil::GetControlPos2( IDC_STATIC_TOOL_STATUS_2_3, this, &rcTemp, &CUICRect_m, TRUE );
	rcStatusArea_[STATUS_TOOL_INFO2_3] = rcTemp;

	hcutil::GetControlPos2( IDC_STATIC_TOOL_STATUS_3, this, &rcTemp, &CUICRect_m, TRUE );
	rcStatusArea_[STATUS_TOOL_INFO3] = rcTemp;

	//////////////////////////////////////////////////////////////////////////
	// Spindle 
	hcutil::GetControlPos2( IDC_STATIC_SPINDLE_TITLE, this, &rcTemp, &CUICRect_m, TRUE );
	rcStatusArea_[STATUS_SPINDLE_TITLE] = rcTemp;
	hcutil::GetControlPos2( IDC_STATIC_SPINDLE_STATUS, this, &rcTemp, &CUICRect_m, TRUE );
	rcStatusArea_[STATUS_SPINDLE] = rcTemp;

	//////////////////////////////////////////////////////////////////////////
	// FeedRate
	hcutil::GetControlPos2( IDC_STATIC_FEEDRATE_TITLE, this, &rcTemp, &CUICRect_m, TRUE );
	rcStatusArea_[STATUS_FEEDRATE_TITLE] = rcTemp;
	hcutil::GetControlPos2( IDC_STATIC_FEEDRATE_STATUS, this, &rcTemp, &CUICRect_m, TRUE );
	rcStatusArea_[STATUS_FEEDRATE] = rcTemp;

	//////////////////////////////////////////////////////////////////////////
	// Milling Time 
	hcutil::GetControlPos2( IDC_STATIC_MILLING_TIME_TITLE, this, &rcTemp, &CUICRect_m, TRUE );
	rcStatusArea_[STATUS_MILLING_TIME_TITLE] = rcTemp;
	hcutil::GetControlPos2( IDC_STATIC_MILLING_TIME_STATUS_1, this, &rcTemp, &CUICRect_m, TRUE );
	rcStatusArea_[STATUS_MILLING_TIME_STATUS1] = rcTemp;
	hcutil::GetControlPos2( IDC_STATIC_MILLING_TIME_STATUS_1_1, this, &rcTemp, &CUICRect_m, TRUE );
	rcStatusArea_[STATUS_MILLING_TIME_STATUS1_1] = rcTemp;
	hcutil::GetControlPos2( IDC_STATIC_MILLING_TIME_STATUS_1_2, this, &rcTemp, &CUICRect_m, TRUE );
	rcStatusArea_[STATUS_MILLING_TIME_STATUS1_2] = rcTemp;
	hcutil::GetControlPos2( IDC_STATIC_MILLING_TIME_STATUS_1_3, this, &rcTemp, &CUICRect_m, TRUE );
	rcStatusArea_[STATUS_MILLING_TIME_STATUS1_3] = rcTemp;

	//////////////////////////////////////////////////////////////////////////
	// Progressbar
	rcStatusArea_[STATUS_PROG_RATE1].SetRect( 255, 578, 979, 588 ); //206, 585, 780, 592 );			// progress bar
//	rcStatusArea_[STATUS_PROG_RATE2].SetRect( 1000, 568, 1050, 598 ); //788, 578, 826, 598 );
	(CStatic*)GetDlgItem( IDC_STATIC_PROGRESS_PERCENT )->SetWindowPos( &wndTop, 993, 568, 50, 30, SWP_SHOWWINDOW | SWP_NOSIZE );

	((CStatic*)GetDlgItem( IDC_STATIC_PROGRESS_PERCENT ))->SetFont(&hFntRate_, TRUE);
	// rate text 

	//////////////////////////////////////////////////////////////////////////
	// Icon 
	hcutil::GetControlPos2( IDC_STATIC_ICON_USB, this, &rcTemp, &CUICRect_m, TRUE );
	rcStatusIconArea_[STATUS_ICON_USB] = rcTemp;
	hcutil::GetControlPos2( IDC_STATIC_ICON_REMOTR, this, &rcTemp, &CUICRect_m, TRUE );
	rcStatusIconArea_[STATUS_ICON_REMOTE] = rcTemp;
	hcutil::GetControlPos2( IDC_STATIC_ICON_BLOCK, this, &rcTemp, &CUICRect_m, TRUE );
	rcStatusIconArea_[STATUS_ICON_BLOCK] = rcTemp;


	// number of selected ncfiles
	hcutil::GetControlPos2( IDC_STATIC_NUM_SELECTED_FILE_COLLAPSE, this, &rcTemp, &CUICRect_m, FALSE );
	hcutil::GetControlPos2( IDC_STATIC_NUM_SELECTED_FILE_EXPAND, this, &rcTemp, &CUICRect_m, FALSE );

	//////////////////////////////////////////////////////////////////////////
	// 
	CStatic* numSelectedFileCollapseWnd = (CStatic*)GetDlgItem( IDC_STATIC_NUM_SELECTED_FILE_COLLAPSE );
	CStatic* numSelectedFileExpandWnd = (CStatic*)GetDlgItem( IDC_STATIC_NUM_SELECTED_FILE_EXPAND );
	numSelectedFileCollapseWnd->SetFont( &hFntNcFile_, TRUE );
	numSelectedFileExpandWnd->SetFont( &hFntNcFile_, TRUE );
	
	numSelectedFileCollapseWnd->ModifyStyle( 0, SS_CENTER );
	numSelectedFileExpandWnd->ModifyStyle( 0, SS_CENTER );
	
	((CStatic*)GetDlgItem(IDC_STATIC_NUM_SELECTED_FILE_COLLAPSE))->ShowWindow( SW_HIDE );
}

void CEPncUIDlg2::draw_model_info()
{
	CFont	fontModel;
	CString strModel;
	strModel.Format( _T("%s"), pa::MODEL_INFO.GetDisplayModelName() );

	if (strModel.IsEmpty())
	{
		((CStatic*)GetDlgItem(IDC_STATIC_MODEL_INFO))->ShowWindow(FALSE);
	}
	else 
	{
		((CStatic*)GetDlgItem(IDC_STATIC_MODEL_INFO))->SetFont(&hFntModel_, TRUE);
		SetDlgItemText(IDC_STATIC_MODEL_INFO, strModel);
	}
}

void CEPncUIDlg2::draw_MaxxLink_info()
{
	CFont	fontMaxxLink;
	CString strMaxxLink;
	
	((CStatic*)GetDlgItem(IDC_STATIC_MAXXLINK))->SetFont(&hFntMaxxLink_, TRUE);
}

// ManualButton.ini 파일에서 button의 이름을 읽어 리턴한다 
void CEPncUIDlg2::getManualButtonInfo(int* pNumManualButton, CString* strButtonName)
{
	CCEIniFile iniFile;
	CString strKeyName;
	CString strDisplayName;

	*pNumManualButton = 0;

	if (iniFile.Open(MANUAL_BUTTON_INFO_FILEPATH))
	{
		// 버튼 개수를 읽는다 
		iniFile.GetValue(_T("Common"), _T("Num"), (int*)pNumManualButton);

		if (*pNumManualButton > 6) 
		{
			*pNumManualButton = 6;
		}

		// 버튼의 이름을 읽는다 
		for (int i = 0; i<*pNumManualButton; i++)
		{
			strKeyName.Format(_T("Button-%02d"), i+1);
			iniFile.GetValue(strKeyName, _T("DisplayName"), (CString*)&strDisplayName);
			strButtonName[i]= strDisplayName;
		}

		iniFile.Close();
	}
}

BOOL CEPncUIDlg2::OnInitDialog()
{
	CDialog::OnInitDialog();

	CSplashDlgThread::GetInstance()->GetDlg()->SetPncUIDlg((CWnd*)this);
	CSplashDlgThread::GetInstance()->Show();

	//////////////////////////////////////////////////////////////////////////
	// 따로 동기화 하지 않아도, 아래 함수가 끝나야 리턴된다 
#ifdef __USE_EPNCM_DLL__
	TRACE(_T("<1>\n"));
	int nRet = INITIALIZE_EPNCM_DLL();
	if (nRet == 0)
	{
		CDialog::OnCancel();
		return FALSE;
	}
	TRACE(_T("<2>\n"));
#endif
	//////////////////////////////////////////////////////////////////////////

	NewPos = new tagPOINT;

	//////////////////////////////////////////////////////////////////////////
	// 
	CString strErrMsg;

	CenterWindow();

//////////////////////////////////////////////////////////////////////////
// Splash 사용항 경우 삭제  
//////////////////////////////////////////////////////////////////////////
// 	preinitialize_pmac_object( strErrMsg );	//?
// 
// 	initialize_ErrorDlg();					//?
// 
// 	CMsgDlgThread::GetInstance();			//?
// 
// 	initialize_OperButtons();				//?
// 
// 	initialize_pmac_object( strErrMsg );	//?
// 
// 	initialize_SetupDlg();					//?
// 
// 	initialize_NcFileAddDlg();				//?
// 
// 	initialize_NCFileListBox( strErrMsg );	//?
// 
// 	DeleteLeftOverNCFiles();				//?
// 
// 	initialize_AutoLoaderStateWnd( strErrMsg );	//?
// 
// 	initialize_StatusIconWnd();				//?
// 
// 	BOOL b1 = pa::PTool->GetEnableToolUsageTime();	//?
// 	BOOL b2 = pa::PTool->GetEnableRelatedTool();	//?
// 
// 	draw_model_info();						//?
// 
// 	draw_MaxxLink_info();					//?
// 
// 	//////////////////////////////////////////////////////////////////////////
// 	// Version 기록
// 	memset((void*)pa::PPAStatus->GetThreadState()->szUIProgVersion, 0, sizeof(TCHAR)*128);
// 	_stprintf_s( pa::PPAStatus->GetThreadState()->szUIProgVersion, 
// 		128,
// 		_T("%s"),
// 		theApp.P_VERSION );
// 
// #ifdef _SAVE_RUNTIME_UI_
// 	//	_tcscat( pa::PPAStatus->GetThreadState()->szMotionProgVersion, _T("-SRT") );
// 	_tcscat( pa::PPAStatus->GetThreadState()->szUIProgVersion, _T("-SRT") );
// #endif
// 
// 	//////////////////////////////////////////////////////////////////////////
// 	// Start Timer 
// 	SetTimer( 1, 1000, NULL );		// Button Blicking Timer	//?
// 	SetTimer( 2, 1000, NULL );		// Screen State Timer		//?
// 	SetTimer( 3, 1000, NULL );		// NcFile Update for Remote Control	//?
// 	SetTimer( 4, 2000, NULL );		// USB 메모리 연결 여부 확인	//?
// 	//////////////////////////////////////////////////////////////////////////		
// 	// Splash 사용할 경우 삭제 

// 	CSplashDlgThread::GetInstance()->Hide();
// 	CSplashDlgThread::GetInstance()->SuspendThread();
// 	CSplashDlgThread::DeleteInstance();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

LRESULT CEPncUIDlg2::OnSplashStep(WPARAM wparam, LPARAM lparam)
{
	int step_no = (int)wparam; 

	BOOL bRet = Splash_Call_Init(step_no);

	return (LRESULT)bRet;
}

BOOL CEPncUIDlg2::Splash_Call_Init(int stepNo)
{
	CString strTitle;
	CString strErrMsg;
	CString version;
	CString strMachID;

	switch (stepNo)
	{
	case 0:
	case 1:
	case 2:
		break;

	case 3:
		{
// #ifdef __USE_EPNCM_DLL__
// 			TRACE(_T("<1>\n"));
// 			int nRet = INITIALIZE_EPNCM_DLL();
// 			if (nRet == 0)
// 			{
// 				CDialog::OnCancel();
// 				return FALSE;
// 			}
// 			TRACE(_T("<2>\n"));
// #endif
		}
		break;

	case 4:
		preinitialize_pmac_object( strErrMsg );
		initialize_ErrorDlg();
		break;

	case 5:
		CMsgDlgThread::GetInstance();
		break;

	case 6:
		initialize_OperButtons();
		initialize_pmac_object( strErrMsg );
		break;

	case 7:
		initialize_SetupDlg();
		break;

	case 8:
		initialize_NcFileAddDlg();
		break;

	case 9:
		initialize_NCFileListBox( strErrMsg );	
		break;

	case 10:
		DeleteLeftOverNCFiles();
		break;

	case 11:
		initialize_AutoLoaderStateWnd( strErrMsg );
		initialize_StatusIconWnd();
		break;

	case 12:
		{
			BOOL b1 = pa::PTool->GetEnableToolUsageTime();
			BOOL b2 = pa::PTool->GetEnableRelatedTool();
		}
		break;

	case 13:
		//draw_font();
		draw_model_info();
		draw_MaxxLink_info();
		break;

	case 14:
		//////////////////////////////////////////////////////////////////////////
		// Version 기록
		memset((void*)pa::PPAStatus->GetThreadState()->szUIProgVersion, 0, sizeof(TCHAR)*128);
		_stprintf_s( pa::PPAStatus->GetThreadState()->szUIProgVersion, 
			128,
			_T("%s"),
			theApp.P_VERSION );

#ifdef _SAVE_RUNTIME_UI_
		_tcscat( pa::PPAStatus->GetThreadState()->szUIProgVersion, _T("-SRT") );
#endif
		break;

	case 15:
		//////////////////////////////////////////////////////////////////////////
		// Start Timer 
		SetTimer( 1, 1000, NULL );		// Button Blicking Timer 
		SetTimer( 2, 1000, NULL );		// Screen State Timer 
		SetTimer( 3, 1000, NULL );		// NcFile Update for Remote Control
		SetTimer( 4, 2000, NULL );		// USB 메모리 연결 여부 확인  
		SetTimer( 5, 1000, NULL	);		// 

		//pOperButtonsEx_[OPER_BTN_STOP]->ShowWindow(SW_HIDE);
		//pOperButtonsEx_[OPER_BTN_START]->ShowWindow(SW_SHOW);
		//updateButtonState();
		break;

	case 16:
		break;

	case 17:
		break;

	case 20:
		CenterWindow();
		return FALSE;
	}

	return TRUE;
}

void CEPncUIDlg2::OnDestroy()
{
// 	CloseHandle( hEvent_ );
// #ifdef __USE_EPNCM_DLL__
// 	TRACE(_T("<3>\n"));
// 	DESTORY_EPNCM_DLL();
// 	TRACE(_T("<4>\n"));
// #endif

	__try {
	KillTimer( 1 );
	Sleep(600);

	destroy_AutoLoaderStateWnd();

	destroy_NCFileListBox();

	destroy_pmac_object();

	destroy_OperButtons();

	destroy_ErrorDlg();

	destroy_SetupDlg();

	destroy_NcFileAddDlg();

	destroy_StatusIconWnd();

	hFntStatus_.DeleteObject();

	hFntStatusTitle_.DeleteObject();

	hFntRate_.DeleteObject();

	hFntNcFile_.DeleteObject();

	hFntModel_.DeleteObject();

	hFntMaxxLink_.DeleteObject();

	m_brModelInfo.DeleteObject();
	
	m_brNCFileInfo.DeleteObject();

	if( pCanvasCE_ ) {
		delete pCanvasCE_;
		pCanvasCE_ = NULL;
	}

	if (NewPos)
	{
		delete NewPos;
	}

	CMsgDlgThread::DeleteInstance();

	CDialog::OnDestroy();

	//////////////////////////////////////////////////////////////////////////
	// 따로 동기화 하지 않아도, 아래 함수가 끝나야 리턴된다 
#ifdef __USE_EPNCM_DLL__
	TRACE(_T("<3>\n"));
	DESTORY_EPNCM_DLL();
	TRACE(_T("<4>\n"));
#endif
	//////////////////////////////////////////////////////////////////////////
	}
	__except(EXCEPTION_EXECUTE_HANDLER)
	{
		TRACE("-----------------------------\n");
	}
}

void CEPncUIDlg2::OnPaint()
{
	CPaintDC dc(this); // device context for painting

	if( pCanvasCE_ ) {
		pCanvasCE_->Draw( dc, dc.m_ps.rcPaint );
	}
}

#define WM_POINTERENTER		0x0249
#define WM_POINTERUP		0x0247

BOOL CEPncUIDlg2::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE))
		return TRUE;

	if(pMsg->message == WM_POINTERENTER)
	{
		if (pMsg->hwnd == pOperButtonsEx_[OPER_BTN_EMO]->GetSafeHwnd())
		{
			pOperButtonsEx_[OPER_BTN_EMO]->bIsPress_ = TRUE;
			pOperButtonsEx_[OPER_BTN_EMO]->update();
		}

		else if (pMsg->hwnd == pOperButtonsEx_[OPER_BTN_SETUP]->GetSafeHwnd())
		{
			pOperButtonsEx_[OPER_BTN_SETUP]->bIsPress_ = TRUE;
			pOperButtonsEx_[OPER_BTN_SETUP]->update();
		}

		else if (pMsg->hwnd == pOperButtonsEx_[OPER_BTN_START]->GetSafeHwnd())
		{
			pOperButtonsEx_[OPER_BTN_START]->bIsPress_ = TRUE;
			pOperButtonsEx_[OPER_BTN_START]->update();
		}

		else if (pMsg->hwnd == pOperButtonsEx_[OPER_BTN_PAUSE]->GetSafeHwnd())
		{
			pOperButtonsEx_[OPER_BTN_PAUSE]->bIsPress_ = TRUE;
			pOperButtonsEx_[OPER_BTN_PAUSE]->update();
		}

		else if (pMsg->hwnd == pOperButtonsEx_[OPER_BTN_STOP]->GetSafeHwnd())
		{
			pOperButtonsEx_[OPER_BTN_STOP]->bIsPress_ = TRUE;
			pOperButtonsEx_[OPER_BTN_STOP]->update();
		}

		else if (pMsg->hwnd == pOperButtonsEx_[OPER_BTN_OPEN]->GetSafeHwnd())
		{
			pOperButtonsEx_[OPER_BTN_OPEN]->bIsPress_ = TRUE;
			pOperButtonsEx_[OPER_BTN_OPEN]->update();
		}

		else if (pMsg->hwnd == pOperButtonsEx_[OPER_BTN_READY_POS]->GetSafeHwnd())
		{
			pOperButtonsEx_[OPER_BTN_READY_POS]->bIsPress_ = TRUE;
			pOperButtonsEx_[OPER_BTN_READY_POS]->update();
		}

		else if (pMsg->hwnd == pOperButtonsEx_[OPER_BTN_TOOL]->GetSafeHwnd())
		{
			pOperButtonsEx_[OPER_BTN_TOOL]->bIsPress_ = TRUE;
			pOperButtonsEx_[OPER_BTN_TOOL]->update();
		}

		else if (pMsg->hwnd == pOperButtonsEx_[OPER_BTN_TOOL_ERROR]->GetSafeHwnd())
		{
			pOperButtonsEx_[OPER_BTN_TOOL_ERROR]->bIsPress_ = TRUE;
			pOperButtonsEx_[OPER_BTN_TOOL_ERROR]->update();
		}

		else if (pMsg->hwnd == pOperButtonsEx_[OPER_BTN_BLOCK]->GetSafeHwnd())
		{
			pOperButtonsEx_[OPER_BTN_BLOCK]->bIsPress_ = TRUE;
			pOperButtonsEx_[OPER_BTN_BLOCK]->update();
		}

		else if (pMsg->hwnd == pOperButtonsEx_[OPER_BTN_NCFILE_ADD]->GetSafeHwnd())
		{
			pOperButtonsEx_[OPER_BTN_NCFILE_ADD]->bIsPress_ = TRUE;
			pOperButtonsEx_[OPER_BTN_NCFILE_ADD]->update();
		}

		else if (pMsg->hwnd == pOperButtonsEx_[OPER_BTN_NCFILE_DELETE]->GetSafeHwnd())
		{
			pOperButtonsEx_[OPER_BTN_NCFILE_DELETE]->bIsPress_ = TRUE;
			pOperButtonsEx_[OPER_BTN_NCFILE_DELETE]->update();
		}

		else if (pMsg->hwnd == pOperButtonsEx_[OPER_BTN_NCFILE_UP]->GetSafeHwnd())
		{
			pOperButtonsEx_[OPER_BTN_NCFILE_UP]->bIsPress_ = TRUE;
			pOperButtonsEx_[OPER_BTN_NCFILE_UP]->update();
		}

		else if (pMsg->hwnd == pOperButtonsEx_[OPER_BTN_NCIFLE_DOWN]->GetSafeHwnd())
		{
			pOperButtonsEx_[OPER_BTN_NCIFLE_DOWN]->bIsPress_ = TRUE;
			pOperButtonsEx_[OPER_BTN_NCIFLE_DOWN]->update();
		}

		else if (pMsg->hwnd == pOperButtonsEx_[OPER_BTN_TOOL_COLLET]->GetSafeHwnd())
		{
			pOperButtonsEx_[OPER_BTN_TOOL_COLLET]->bIsPress_ = TRUE;
			pOperButtonsEx_[OPER_BTN_TOOL_COLLET]->update();
		}

		else if (pMsg->hwnd == pOperButtonsEx_[OPER_BTN_TOOL_ATCDOOR]->GetSafeHwnd())
		{
			pOperButtonsEx_[OPER_BTN_TOOL_ATCDOOR]->bIsPress_ = TRUE;
			pOperButtonsEx_[OPER_BTN_TOOL_ATCDOOR]->update();
		}

		else if (pMsg->hwnd == pOperButtonsEx_[OPER_BTN_TOOL_RETURN]->GetSafeHwnd())
		{
			pOperButtonsEx_[OPER_BTN_TOOL_RETURN]->bIsPress_ = TRUE;
			pOperButtonsEx_[OPER_BTN_TOOL_RETURN]->update();
		}

		else if (pMsg->hwnd == pOperButtonsEx_[OPER_BTN_TOOL_SETUP]->GetSafeHwnd())
		{
			pOperButtonsEx_[OPER_BTN_TOOL_SETUP]->bIsPress_ = TRUE;
			pOperButtonsEx_[OPER_BTN_TOOL_SETUP]->update();
		}

		else if (pMsg->hwnd == pOperButtonsEx_[OPER_BTN_EXPAND]->GetSafeHwnd())
		{
			pOperButtonsEx_[OPER_BTN_EXPAND]->bIsPress_ = TRUE;
			pOperButtonsEx_[OPER_BTN_EXPAND]->update();
		}

		else if (pMsg->hwnd == pOperButtonsEx_[OPER_BTN_COLLAPSE]->GetSafeHwnd())
		{
			pOperButtonsEx_[OPER_BTN_COLLAPSE]->bIsPress_ = TRUE;
			pOperButtonsEx_[OPER_BTN_COLLAPSE]->update();
		}

		else if (pMsg->hwnd == pOperButtonsEx_[OPER_BTN_FLV_COPY_TO_USB]->GetSafeHwnd())
		{
			pOperButtonsEx_[OPER_BTN_FLV_COPY_TO_USB]->bIsPress_ = TRUE;
			pOperButtonsEx_[OPER_BTN_FLV_COPY_TO_USB]->update();
		}

		else if (pMsg->hwnd == pOperButtonsEx_[OPER_BTN_FLV_SELECT_ALL]->GetSafeHwnd())
		{
			pOperButtonsEx_[OPER_BTN_FLV_SELECT_ALL]->bIsPress_ = TRUE;
			pOperButtonsEx_[OPER_BTN_FLV_SELECT_ALL]->update();
		}

		else if (pMsg->hwnd == pOperButtonsEx_[OPER_BTN_FLV_DESELECT_ALL]->GetSafeHwnd())
		{
			pOperButtonsEx_[OPER_BTN_FLV_DESELECT_ALL]->bIsPress_ = TRUE;
			pOperButtonsEx_[OPER_BTN_FLV_DESELECT_ALL]->update();
		}

		else if (pMsg->hwnd == pOperButtonsEx_[OPER_BTN_RESCAN_CASSETTE]->GetSafeHwnd())
		{
			pOperButtonsEx_[OPER_BTN_RESCAN_CASSETTE]->bIsPress_ = TRUE;
			pOperButtonsEx_[OPER_BTN_RESCAN_CASSETTE]->update();
		}

		else if (pMsg->hwnd == pOperButtonsEx_[OPER_BTN_RETURN_ITEMS]->GetSafeHwnd())
		{
			pOperButtonsEx_[OPER_BTN_RETURN_ITEMS]->bIsPress_ = TRUE;
			pOperButtonsEx_[OPER_BTN_RETURN_ITEMS]->update();
		}

// 		else if (pMsg->hwnd == pOperButtonsEx_[OPER_BTN_PROGRAM_COLLAPSE]->GetSafeHwnd())
// 		{
// 			pOperButtonsEx_[OPER_BTN_RESCAN_CASSETTE]->bIsPress_ = TRUE;
// 			pOperButtonsEx_[OPER_BTN_RESCAN_CASSETTE]->update();
// 		}
// 
// 		else if (pMsg->hwnd == pOperButtonsEx_[OPER_BTN_PROGRAM_CLOSE]->GetSafeHwnd())
// 		{
// 			pOperButtonsEx_[OPER_BTN_RETURN_ITEMS]->bIsPress_ = TRUE;
// 			pOperButtonsEx_[OPER_BTN_RETURN_ITEMS]->update();
// 		}
	}

	else if (pMsg->message == WM_POINTERUP)
	{
		for (int j = 0; j < OPER_BTN_NUM - (6-nNumManualButton_); j++)
		{
			pOperButtonsEx_[j]->bIsPress_ = FALSE;
			pOperButtonsEx_[j]->update();
		}
 	}

	return CDialog::PreTranslateMessage(pMsg);
}

//////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////

void CEPncUIDlg2::initialize_OperButtons()
{
	UINT nID[] = {
		IDC_BUTTON_V2_EMO, IDC_BUTTON_V2_SETUP, IDC_BUTTON_V2_START, IDC_BUTTON_V2_PAUSE, IDC_BUTTON_V2_STOP, 
		IDC_BUTTON_V2_OPEN, IDC_BUTTON_V2_READY_POS, IDC_BUTTON_V2_TOOL, IDC_BUTTON_V2_TOOL_ERROR, IDC_BUTTON_V2_BLOCK,
		IDC_BUTTON_V2_NCFILE_ADD, IDC_BUTTON_V2_NCFILE_DELETE, 
		IDC_BUTTON_V2_NCFILE_UP, IDC_BUTTON_V2_NCFILE_DOWN,
		IDC_BUTTON_V2_TOOL_COLLET, 
		IDC_BUTTON_V2_TOOL_ATCDOOR, IDC_BUTTON_V2_TOOL_RETURN, IDC_BUTTON_V2_TOOL_SETUP,
		IDC_BUTTON_V2_EXPAND, IDC_BUTTON_V2_COLLAPSE, 
		IDC_BUTTON_V2_FLV_COPY_TO_USB, IDC_BUTTON_V2_FLV_SELECT_ALL, IDC_BUTTON_V2_FLV_DESELECT_ALL,
		IDC_BUTTON_V2_RESCAN_CASSETTE, IDC_BUTTON_V2_RETURN_ITEMS, 
//		IDC_BUTTON_MINIMIZE, IDC_BUTTON_CLOSE, 
		IDC_BUTTON_V2_READY_POS1, IDC_BUTTON_V2_READY_POS2, IDC_BUTTON_V2_READY_POS3, IDC_BUTTON_V2_READY_POS4, IDC_BUTTON_V2_READY_POS5, IDC_BUTTON_V2_READY_POS6
	};

	TCHAR	*pBtnImageFile[OPER_BTN_NUM][CImgButtonEx2::IMAGE_NUM] = 
	{
		{
			// EMO
			_T("btn_emo"),			// IMAGE_NORMAL_ENABLE
			_T("btn_emo_d"),		// IMAGE_NORMAL_DISABLE
			_T("btn_emo_p"),		// IMAGE_NORMAL_PRESS
			_T("btn_reset"),		// IMAGE_SELECT_ENABLE
			_T("btn_reset_d"),		// IMAGE_SELECT_DISABLE
			_T("btn_reset_p"),		// IMAFE_SELECT_DISABLE
			_T("btn_reset"),		// IMAGE_BLINK_1
			_T("btn_reset_p"),		// IMAGE_BLINK_2
		},
		{
			// SETUP
			_T("btn_setup"),
			_T("btn_setup_d"),
			_T("btn_setup_p"),
			_T(""),
			_T(""),
			_T(""),
			_T(""),
			_T(""),
		},
		{
			// START
			_T("btn_start"),
			_T("btn_start_d"),
			_T("btn_start_p"),
			_T(""),
			_T(""),
			_T(""),
			_T("btn_start"),
			_T("btn_start_p"),
		},
		{	// PAUSE
			_T("btn_pause"),
			_T("btn_pause_d"),
			_T("btn_pause_p"),
			_T(""),
			_T(""),
			_T(""),
			_T("btn_pause"),
			_T("btn_pause_p"),
		},
		{
			// STOP
			_T("btn_stop"),
			_T("btn_stop_d"),
			_T("btn_stop_p"),
			_T(""),
			_T(""),
			_T(""),
			_T("btn_stop"),
			_T("btn_stop_p"),
		},
		{
			// OPEN
			_T("btn_open"),
			_T("btn_open_d"),
			_T("btn_open_p"),
			_T("btn_close"),
			_T("btn_close_d"),
			_T("btn_close_p"),
			_T(""),
			_T(""),
		},
		{
			// READY POSITION
			_T("btn_readyposition"),
			_T("btn_readyposition_d"),
			_T("btn_readyposition_p"),
			_T("btn_readyposition_p"),
			_T("btn_readyposition_d"),
			_T("btn_readyposition"),
			_T(""),
			_T(""),
		},
		{
			// TOOL 
			_T("btn_tool"),
			_T("btn_tool_d"),
			_T("btn_tool_p"),
			_T("btn_tool_p"),
			_T("btn_tool_d"),
			_T("btn_tool"),
			_T(""),
			_T(""),
		},
		{
			// TOOL Error				// PC 버전에 추가 
			_T("btn_tool_error"),
			_T("btn_tool_d"),
			_T("btn_tool_error_p"),
			_T("btn_tool_error_p"),
			_T("btn_tool_d"),
			_T("btn_tool_error"),
			_T(""),
			_T(""),
		},
		{
			_T("btn_clean"),			// IMAGE_NORMAL_ENABLE
			_T("btn_clean_d"),			// IMAGE_NORMAL_DISABLE
			_T("btn_clean_p"),			// IMAGE_NORMAL_PRESS
			_T("btn_clean_p"),			// IMAGE_SELECT_ENABLE
			_T("btn_clean_d"),			// IMAGE_SELECT_DISABLE
			_T("btn_clean"),			// IMAFE_SELECT_DISABLE
			_T(""),						// IMAGE_BLINK_1
			_T(""),						// IMAGE_BLINK_2
		},
		{
			// NCFILE ADD
			_T("btn_add"),
			_T("btn_add_d"),
			_T("btn_add_p"),
			_T(""),
			_T(""),
			_T(""),
			_T(""),
			_T(""),
		},
		{
			// NCFILE DELETE
			_T("btn_delete"),
			_T("btn_delete_d"),
			_T("btn_delete_p"),
			_T(""),
			_T(""),
			_T(""),
			_T(""),
			_T(""),
		},
		{
			// UP NCFILE
			_T("btn_up"),
			_T("btn_up_d"),
			_T("btn_up_p"),
			_T(""),
			_T(""),
			_T(""),
			_T(""),
			_T(""),
		},
		{
			// DOWN NCFILE
			_T("btn_down"),
			_T("btn_down_d"),
			_T("btn_down_p"),
			_T(""),
			_T(""),
			_T(""),
			_T(""),
			_T(""),
		},
		{
			// Tool Collet
			_T("btn_tool_collet_close"),
			_T("btn_tool_collet_close_d"),
			_T("btn_tool_collet_close_p"),
			_T("btn_tool_collet_open"),
			_T("btn_tool_collet_open_d"),
			_T("btn_tool_collet_open_p"),
			_T(""),
			_T(""),
		},
		{
			// Tool ATC-Door
			_T("btn_tool_atcdoor_open"),
			_T("btn_tool_atcdoor_open_d"),
			_T("btn_tool_atcdoor_open_p"),
			_T("btn_tool_atcdoor_close"),
			_T("btn_tool_atcdoor_close_d"),
			_T("btn_tool_atcdoor_close_p"),
			_T(""),
			_T(""),
		},
		{
			// Tool Return
			_T("btn_tool_returntool"),
			_T("btn_tool_returntool_d"),
			_T("btn_tool_returntool_p"),
			_T(""),
			_T(""),
			_T(""),
			_T(""),
			_T(""),
		},
		{
			// Tool Setup
			_T("btn_tool_setup"),
			_T("btn_tool_setup_d"),
			_T("btn_tool_setup_p"),
			_T(""),
			_T(""),
			_T(""),
			_T(""),
			_T(""),
		},
		{
			// Expand File List
			_T("btn_expand"),
			_T("btn_expand"),
			_T("btn_expand_p"),
			_T(""),
			_T(""),
			_T(""),
			_T(""),
			_T(""),
		},
		{
			// Collapse File List
			_T("btn_collapse"),
			_T("btn_collapse"),
			_T("btn_collapse_p"),
			_T(""),
			_T(""),
			_T(""),
			_T(""),
			_T(""),
			},
		{
			// Collapse File List
			_T("btn_copy_to_usb"),
			_T("btn_copy_to_usb"),
			_T("btn_copy_to_usb_p"),
			_T(""),
			_T(""),
			_T(""),
			_T(""),
			_T(""),
		},
		{
			// Select All
			_T("btn_select_all"),
			_T("btn_select_all"),
			_T("btn_select_all_p"),
			_T(""),
			_T(""),
			_T(""),
			_T(""),
			_T(""),
		},
		{
			// Deselect All
			_T("btn_deselect_all"),
			_T("btn_deselect_all"),
			_T("btn_deselect_all_p"),
			_T(""),
			_T(""),
			_T(""),
			_T(""),
			_T(""),
		},
		{
			// RESCAN CASSETTE
			_T("btn_rescan_cassette"),
			_T("btn_rescan_cassette_d"),
			_T("btn_rescan_cassette_p"),
			_T(""),
			_T(""),
			_T(""),
			_T(""),
			_T(""),
		},
		{
			// RETURN ITEMS
			_T("btn_return_items"),
			_T("btn_return_items_d"),
			_T("btn_return_items_p"),
			_T(""),
			_T(""),
			_T(""),
			_T(""),
			_T(""),
		},
// 		{
// 			// Program Collapse
// 			_T("btn_program_collapse"),
// 			_T(""),
// 			_T("btn_program_collapse_p"),
// 			_T(""),
// 			_T(""),
// 			_T(""),
// 			_T(""),
// 			_T(""),
// 		},
// 		{
// 			// Program Close
// 			_T("btn_program_close"),
// 			_T(""),
// 			_T("btn_program_close_p"),
// 			_T(""),
// 			_T(""),
// 			_T(""),
// 			_T(""),
// 			_T(""),
// 		},

		//////////////////////////////////////////////////////////////////////////
		// Mamual Button 
		//////////////////////////////////////////////////////////////////////////

		{	// OPER_BTN_READY_POS1
			// READY POSITION #1
			_T("btn_manual_button"),
			_T("btn_manual_button_d"),
			_T("btn_manual_button_p"),
			_T(""),_T(""),_T(""),_T(""),_T(""),
		},
		{	// OPER_BTN_READY_POS2
			// READY POSITION #2
			_T("btn_manual_button"),
			_T("btn_manual_button_d"),
			_T("btn_manual_button_p"),
			_T(""),_T(""),_T(""),_T(""),_T(""),
		},
		{	// OPER_BTN_READY_POS3
			// READY POSITION #3
			_T("btn_manual_button"),
			_T("btn_manual_button_d"),
			_T("btn_manual_button_p"),
			_T(""),_T(""),_T(""),_T(""),_T(""),
		},
		{	// OPER_BTN_READY_POS4
			// READY POSITION #4
			_T("btn_manual_button"),
			_T("btn_manual_button_d"),
			_T("btn_manual_button_p"),
			_T(""),_T(""),_T(""),_T(""),_T(""),
		},
		{	// OPER_BTN_READY_POS5
			// READY POSITION #5
			_T("btn_manual_button"),
			_T("btn_manual_button_d"),
			_T("btn_manual_button_p"),
			_T(""),_T(""),_T(""),_T(""),_T(""),
		},
		{	// OPER_BTN_READY_POS6
			// READY POSITION #6
			_T("btn_manual_button"),
			_T("btn_manual_button_d"),
			_T("btn_manual_button_p"),
			_T(""),_T(""),_T(""),_T(""),_T(""),
		}
	};

	if (pa::MODEL_INFO.GetAutoLoaderType() == pa::SModelInfo2::AL_TYPE_BLOCK ||
		pa::MODEL_INFO.GetAutoLoaderType() == pa::SModelInfo2::AL_TYPE_DISK)
	{
		pBtnImageFile[OPER_BTN_BLOCK][0] = _T("btn_block");
		pBtnImageFile[OPER_BTN_BLOCK][1] = _T("btn_block_d");
		pBtnImageFile[OPER_BTN_BLOCK][2] = _T("btn_block_p");
		pBtnImageFile[OPER_BTN_BLOCK][3] = _T("btn_block_p");
		pBtnImageFile[OPER_BTN_BLOCK][4] = _T("btn_block_d");
		pBtnImageFile[OPER_BTN_BLOCK][5] = _T("btn_block");
		pBtnImageFile[OPER_BTN_BLOCK][6] = _T("");
		pBtnImageFile[OPER_BTN_BLOCK][7] = _T("");
	}

	CRect	rcButtons[OPER_BTN_NUM];

	for( int i = 0; i<OPER_BTN_NUM; i++ ) 
	{
		CButton* pBtn = (CButton*)GetDlgItem(nID[i]);
		pBtn->GetWindowRect( &rcButtons[i] );
		ScreenToClient( &rcButtons[i] );
		
		int top=rcButtons[i].top;
		int bottom=rcButtons[i].bottom;
		int left=rcButtons[i].left;
		int right=rcButtons[i].right;
		double newheight=768.0/894;

		int newtop=(int)(top*newheight+0.5);
		int newbottom=(int)(bottom*newheight+0.5);
		pBtn->MoveWindow(left,newtop, right-left,newbottom-newtop);
		pBtn->GetWindowRect( &rcButtons[i] );
		ScreenToClient( &rcButtons[i] );
		pBtn->DestroyWindow();	
	}
	
	for (int i = 0; i<OPER_BTN_MANUAL_1; i++)
	{
		pOperButtonsEx_[i] = new CImgButtonEx2();

		CString strFilePath[CImgButtonEx2::IMAGE_NUM];
		for( int j = 0; j<CImgButtonEx2::IMAGE_NUM; j++ ) {
			strFilePath[j].Format( _T("%s\\%s.bmp"), pResourcePath_, pBtnImageFile[i][j] );
		}

		pOperButtonsEx_[i]->Create( i, this, rcButtons[i], strFilePath, _T("") );
	}	

	pOperButtonsEx_[OPER_BTN_TOOL_ERROR]->ShowWindow(SW_HIDE);
	pOperButtonsEx_[OPER_BTN_TOOL_COLLET]->ShowWindow(SW_HIDE);
	pOperButtonsEx_[OPER_BTN_TOOL_ATCDOOR]->ShowWindow(SW_HIDE);
	pOperButtonsEx_[OPER_BTN_TOOL_RETURN]->ShowWindow(SW_HIDE);
	pOperButtonsEx_[OPER_BTN_TOOL_SETUP]->ShowWindow(SW_HIDE);
	pOperButtonsEx_[OPER_BTN_COLLAPSE]->SetWindowPos( &wndTop, 224, 154, 0, 0, SWP_NOSIZE );
	pOperButtonsEx_[OPER_BTN_COLLAPSE]->ShowWindow( SW_HIDE );

	//////////////////////////////////////////////////////////////////////////
	// Create Manual Buttons
	CString strManualButtonName[10] = {_T(""), _T(""), _T(""), _T(""), _T(""), _T(""), _T(""), _T(""), _T(""), _T("") };
	int nNumManualButton = 0;
	int nIndexManualButton = 0;
	getManualButtonInfo(&nNumManualButton, strManualButtonName);
	nNumManualButton_ = nNumManualButton;

	for (int i = OPER_BTN_MANUAL_1; i < OPER_BTN_MANUAL_1 + nNumManualButton_; i++)
	{
		pOperButtonsEx_[i] = new CImgButtonEx2Manual(); 

		CString strFilePath[CImgButtonEx2::IMAGE_NUM];
		for (int j = 0; j<CImgButtonEx2::IMAGE_NUM; j++) 
		{
			strFilePath[j].Format( _T("%s\\%s.bmp"), pResourcePath_, pBtnImageFile[i][j] );
		}

		pOperButtonsEx_[i]->Create(i, this, rcButtons[i], strFilePath, strManualButtonName[nIndexManualButton++]);
		pOperButtonsEx_[i]->ShowWindow(SW_HIDE);
	} 
	//////////////////////////////////////////////////////////////////////////

	//////////////////////////////////////////////////////////////////////////
	// VS로는 pixel 정확도가 안나온다.
 	pOperButtonsEx_[OPER_BTN_EXPAND]->SetWindowPos( &wndTop, 224, 607, 0, 0, SWP_SHOWWINDOW | SWP_NOSIZE );
 	pOperButtonsEx_[OPER_BTN_FLV_SELECT_ALL]->SetWindowPos( &wndTop, 374, 607, 0, 0, SWP_SHOWWINDOW | SWP_NOSIZE );
 	pOperButtonsEx_[OPER_BTN_FLV_DESELECT_ALL]->SetWindowPos( &wndTop, 524, 607, 0, 0, SWP_SHOWWINDOW | SWP_NOSIZE );
 	pOperButtonsEx_[OPER_BTN_FLV_COPY_TO_USB]->SetWindowPos( &wndTop, 674, 607, 0, 0, SWP_SHOWWINDOW | SWP_NOSIZE );
	//////////////////////////////////////////////////////////////////////////
}

void CEPncUIDlg2::destroy_OperButtons()
{
	for( int i = 0; i < OPER_BTN_NUM; i++ )
	{
		if( pOperButtonsEx_[i] ) 
		{
			pOperButtonsEx_[i]->DestroyWindow();
			delete pOperButtonsEx_[i];
			pOperButtonsEx_[i] = NULL;
		}
	}
}

BOOL CEPncUIDlg2::preinitialize_pmac_object( CString& strErrMsg )
{
	BOOL bRet = TRUE;

	pa::PSWConfig = new pa::CPSWConfig();
	if( !pa::PSWConfig->Initialzie( strErrMsg ) ) {
		bRet = FALSE;
	}

	pa::PAutoLoader = new pa::CPAutoLoader();
	pa::PAutoLoader->Initialize( CString( INI_AL_TEACHING_POINT_PATH ), strErrMsg );

	WriteLog( CLog::TYPE_OPER, 0, _T("<<< Start. EPncUI program >>>" ) );
	WriteLog( CLog::TYPE_OPER, 1, theApp.P_VERSION );
	
	return bRet;
}

BOOL CEPncUIDlg2::initialize_pmac_object( CString& strErrMsg )
{
	PPNC_IPC_CLIENT = new CPncIpcClient();
	if( !PPNC_IPC_CLIENT->Initialize( strErrMsg ) ) {
		return FALSE;
	}

	pa::PNCFileMgr = new pa::CPNCFileMgr;
	pa::PNCFileMgr->Initialize( strErrMsg );

	pa::PPAStatus = new pa::CPAStatus();
	pa::PPAStatus->Initialize( strErrMsg );

	pa::PTool = new pa::CPTool();
	pa::PTool->Initialize( strErrMsg );

	initialize_ToolPocketObject();

	return TRUE;
}

void CEPncUIDlg2::destroy_pmac_object()
{
	if( pa::PAutoLoader )
	{
		delete pa::PAutoLoader;
		pa::PAutoLoader = NULL;
	}

	if( PPNC_IPC_CLIENT ) {
		delete PPNC_IPC_CLIENT;
		PPNC_IPC_CLIENT = NULL;
	}

	if( pa::PSWConfig ) {
		delete pa::PSWConfig;
		pa::PSWConfig = NULL;
	}

	if( pa::PNCFileMgr ) {
		delete pa::PNCFileMgr;
		pa::PNCFileMgr = NULL;
	}

	if( pa::PPAStatus ) {
		delete pa::PPAStatus;
		pa::PPAStatus = NULL;
	}

	if( pa::PTool ) {
		delete pa::PTool;
		pa::PTool = NULL;
	}

	destroy_ToolPocketObject();
}

// NCFileMgr의 NC 파일 리스트를 보여 준다 
BOOL CEPncUIDlg2::initialize_NCFileListBox( CString& strErrMsg )
{
	CRect rcTemp;

	hcutil::GetControlPos2( IDC_BUTTON_NCFILE_LIST_AREA, this, &rcTemp, &CUICRect_m, TRUE );

	pNCFileListBoxEx_ = new CNCFileListBoxEx();
	ASSERT( pNCFileListBoxEx_ );
	pNCFileListBoxEx_->SetBackgroundColor( RGB(241, 241, 251) );
	pNCFileListBoxEx_->SetFontSize( 0, 18 );
	pNCFileListBoxEx_->SetItemHeight( 48 );
	pNCFileListBoxEx_->Create( WS_CHILD | WS_VISIBLE, rcTemp, this, IDC_LISTBOX_NCFILE );

	pNCFileListBoxEx_->UpdateFileList();

	pa::PNCFileMgr->RegisterObserver( (pa::INCFileMgrObserver*)pNCFileListBoxEx_ );

	return TRUE;
}

void CEPncUIDlg2::destroy_NCFileListBox()
{
	if( pNCFileListBoxEx_ ) {
		pNCFileListBoxEx_->DestroyWindow();
		delete pNCFileListBoxEx_;
		pNCFileListBoxEx_ = NULL;
	}
}

BOOL CEPncUIDlg2::initialize_AutoLoaderStateWnd( CString& strErrMsg )
{
	CRect	rcWnd;
	// 2016.11.21 
	int nNumBlock = 20; 

	if( pa::PAutoLoader != NULL )
	{
		nNumBlock = pa::PAutoLoader->GetNumBlock();
	}

	hcutil::GetControlPos2( IDC_BUTTON_AL_BLOCK_STATE_AREA, this, &rcWnd, &CUICRect_m, TRUE );

	pAutoLoaderStateWnd_ = new CAutoLoaderStateWnd();
	pAutoLoaderStateWnd_->Create( this, rcWnd, nNumBlock );
	pAutoLoaderStateWnd_->SetNumBlock( nNumBlock );			// 초기화 할 때, 화면에 status windows가 안나와서, 함수 추가 함  
	pAutoLoaderStateWnd_->ShowWindow(SW_HIDE);

	return TRUE;
}

void CEPncUIDlg2::destroy_AutoLoaderStateWnd()
{
	if( pAutoLoaderStateWnd_ ) {
		pAutoLoaderStateWnd_->DestroyWindow();
		delete pAutoLoaderStateWnd_;
		pAutoLoaderStateWnd_ = NULL;
	}
}

BOOL CEPncUIDlg2::initialize_ErrorDlg()
{
	PERROR_DLG = new CErrorDlg();

	PERROR_DLG->Create(IDD_DIALOG_ERROR, NULL );

	PERROR_DLG->ShowWindow( SW_HIDE );

	return TRUE;
}

void CEPncUIDlg2::destroy_ErrorDlg()
{
	if( PERROR_DLG ) 
	{
		PERROR_DLG->DestroyWindow();
		delete PERROR_DLG;
		PERROR_DLG = NULL;
	}
}

BOOL CEPncUIDlg2::initialize_SetupDlg()
{
	PSETUP_DLG = new CSetupDlg();

	PSETUP_DLG->Create( IDD_DIALOG_SETUP, NULL );

	PSETUP_DLG->ShowWindow( SW_HIDE );

	return TRUE;
}

void CEPncUIDlg2::destroy_SetupDlg()
{
	if( PSETUP_DLG ) 
	{
		PSETUP_DLG->DestroyWindow();
		delete PSETUP_DLG;
		PSETUP_DLG = NULL;
	}
}

BOOL CEPncUIDlg2::initialize_NcFileAddDlg()
{
	P_NCFILE_MGR_DLG2 = new CNCFileMgrDlg2();
	
	P_NCFILE_MGR_DLG2->Create( IDD_DIALOG_NCFILE_MGR2, NULL );

	PSETUP_DLG->ShowWindow( SW_HIDE );

	return TRUE;
}


void CEPncUIDlg2::destroy_NcFileAddDlg()
{
	if( P_NCFILE_MGR_DLG2 ) 
	{
		P_NCFILE_MGR_DLG2->DestroyWindow();
		delete P_NCFILE_MGR_DLG2;
		P_NCFILE_MGR_DLG2 = NULL;
	}
}

BOOL CEPncUIDlg2::initialize_ToolPocketObject()
{
	pa::SModelInfo2::EN_TOOL_POCKET_TYPE tool_pocket_type = pa::MODEL_INFO.GetToolPocketType();

	switch (tool_pocket_type)
	{
	case pa::SModelInfo2::TOOL_POCKET_5Z:
		pa::PUIToolPocketAutoTeaching = (pa::CUIToolPocketAutoTeachingBase*) new pa::CUIToolPocketAutoTeaching5Z();
		pa::PUIToolPocketAutoTeaching->Initialize(INI_AT_TOOL_POCKET_PARAM_PATH);
		break;
	case pa::SModelInfo2::TOOL_POCKET_5ZC1:
	case pa::SModelInfo2::TOOL_POCKET_5ZC2:
	default:
		pa::PUIToolPocketAutoTeaching = (pa::CUIToolPocketAutoTeachingBase*) new pa::CUIToolPocketAutoTeaching5ZC2();
		pa::PUIToolPocketAutoTeaching->Initialize(INI_AT_TOOL_POCKET_PARAM_PATH);
		break;
	case pa::SModelInfo2::TOOL_POCKET_5A:
		pa::PUIToolPocketAutoTeaching = (pa::CUIToolPocketAutoTeachingBase*) new pa::CUIToolPocketAutoTeaching5A();
		pa::PUIToolPocketAutoTeaching->Initialize(INI_AT_TOOL_POCKET_PARAM_PATH);
		break;
	case pa::SModelInfo2::TOOL_POCKET_4WG_12:
		pa::PUIToolPocketAutoTeaching = (pa::CUIToolPocketAutoTeachingBase*) new pa::CUIToolPocketAutoTeaching4WG();
		pa::PUIToolPocketAutoTeaching->Initialize(INI_AT_TOOL_POCKET_PARAM_PATH);
		break;
	}

	return TRUE;
}

void CEPncUIDlg2::destroy_ToolPocketObject()
{
	if (pa::PUIToolPocketAutoTeaching)
	{
		delete pa::PUIToolPocketAutoTeaching;
		pa::PUIToolPocketAutoTeaching = NULL;
	}
}

BOOL CEPncUIDlg2::initialize_StatusIconWnd()
{
	CString strIconImageFilePath[STATUS_ICON_NUM][CIconWnd::STATUS_NUM] = 
	{
		// USB  
		{
			_T("icon_usb.bmp"),
			_T("icon_usb_s.bmp"),
			_T(""),
		},
		// REMOTE
		{
			_T("icon_remote.bmp"),
			_T("icon_remote_s.bmp"),
			_T(""),
		},
		// BLOCK 
		{
			_T("icon_block.bmp"),
			_T("icon_block_s.bmp"),
			_T(""),
		}
	};

	for( int i = 0; i<(int)STATUS_ICON_NUM; i++ ) {
		for( int j = 0; j<(int)CIconWnd::STATUS_NUM; j++ ) {
			strIconImageFilePath[i][j] = CString( pResourcePath_ ) + CString( _T("\\") ) + strIconImageFilePath[i][j];
		}
	}

	//////////////////////////////////////////////////////////////////////////
	for( int i = 0; i<(int)(STATUS_ICON_NUM); i++ )
	{
		pIconWnd_[i] = new CIconWnd();
		ASSERT( pIconWnd_[i] );
		pIconWnd_[i]->Create( this, rcStatusIconArea_[i], strIconImageFilePath[i] );
	}
	//////////////////////////////////////////////////////////////////////////

	return TRUE;
}

void CEPncUIDlg2::destroy_StatusIconWnd()
{
	for( int i = 0; i<(int)STATUS_ICON_NUM; i++ ) 
	{
		if( pIconWnd_[i] ) {
			pIconWnd_[i]->DestroyWindow();
			delete pIconWnd_[i];
			pIconWnd_[i] = NULL;
		}
	}
}

//////////////////////////////////////////////////////////////////////////

void CEPncUIDlg2::OnTimer(UINT_PTR nIDEvent)
{
	static BOOL bBLINK_STATE = FALSE;
	static int	PREV_ERROR_MODE = -1;

	if( nIDEvent == 1 ) 
	{
		//////////////////////////////////////////////////////////////////////////
		// Button 깜박임 구현 
		//////////////////////////////////////////////////////////////////////////
		KillTimer( 1 );
		for( int i = 0; i<OPER_BTN_NUM - (6-nNumManualButton_); i++ ) {
			pOperButtonsEx_[i]->UpdateBlink( bBLINK_STATE );
		}
		bBLINK_STATE = !bBLINK_STATE;
		SetTimer( 1, 500, NULL );
	}
	else if( nIDEvent == 2 ) 
	{
		//////////////////////////////////////////////////////////////////////////
		// Screen State Timer 
		//////////////////////////////////////////////////////////////////////////
		// Stop Timer 
		KillTimer( 2 );

		// 버튼 상태 
		updateButtonState();

		//////////////////////////////////////////////////////////////////////////
		// 오토로더 상태 
		static int PREV_AUTOLOADER = -1;
		static int PREV_AUTOLOADER_NUM_BLOCK = -1;
		int curr_autoloader = pa::PAutoLoader->IsUsingAutoLoader() ? 1 : 0;
		if( PREV_AUTOLOADER != curr_autoloader ) {
			PREV_AUTOLOADER = curr_autoloader;
			if( pAutoLoaderStateWnd_ ) {
				pAutoLoaderStateWnd_->ResetUsingAutoLoader();
				pAutoLoaderStateWnd_->UpdateAutoLoaderState();
			}
			if( curr_autoloader == 0 ) {
				pAutoLoaderStateWnd_->ShowWindow( SW_HIDE );
			} else {
				pAutoLoaderStateWnd_->ShowWindow( SW_SHOW );
			}
		}
		//////////////////////////////////////////////////////////////////////////
		// 2016.11.21. AutoLoader의 블록 개수가 변했을 때, 다시 그린다 
		if( PREV_AUTOLOADER_NUM_BLOCK != pa::PAutoLoader->GetNumBlock() )
		{
			PREV_AUTOLOADER_NUM_BLOCK = pa::PAutoLoader->GetNumBlock();
			pAutoLoaderStateWnd_->SetNumBlock( PREV_AUTOLOADER_NUM_BLOCK );
		}
		//////////////////////////////////////////////////////////////////////////
		if( pAutoLoaderStateWnd_ && curr_autoloader ) {
			pAutoLoaderStateWnd_->UpdateAutoLoaderState();
		}
		//////////////////////////////////////////////////////////////////////////

		// NCFileListBoxEx, NCFileListBoxSimple 
		updateNCFileListBox();

		// 2017.07.21. bIsPauseAirLimit_==TRUE 일 때, 메시지 박스를 띄운다 
		static int PREV_IS_PAUSE_AIR_LIMIT = -1;
		int curr_is_puase_air_limit = ( pa::PPAStatus->GetThreadState()->bIsPauseAirLimit_ == TRUE ) ? 1 :0;
		if( PREV_IS_PAUSE_AIR_LIMIT != curr_is_puase_air_limit )
		{
			PREV_IS_PAUSE_AIR_LIMIT = curr_is_puase_air_limit;
			if( PREV_IS_PAUSE_AIR_LIMIT == 1 )
			{
				// 알림 메시지를 보여준다  
				CString strMsg;
				strMsg.Format( _T("Please wait until the air is charged.") );
				CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_WAIT, CMsgDlg::ICON_WARM, strMsg );
			}
			else 
			{
				// 알림 메시지를 숨긴다 
				CMsgDlgThread::GetInstance()->Hide();
			}
		}

		// 에러 모드일 경우, 에러 다이얼로그 박스를 띄운다 
		int curr_error_mode = ( pa::PPAStatus->GetRunMode() == pa::RUNMODE_ERROR ) ? 1 : 0;
		if( PREV_ERROR_MODE != curr_error_mode ) {
			PREV_ERROR_MODE = curr_error_mode;
			if( PREV_ERROR_MODE != 0 ) {
				//////////////////////////////////////////////////////////////////////////
				// 2017.07.21 
				// is_pause_ait_limit 메시지가 보여지고 있을 경우, 숨긴다	
				if( PREV_IS_PAUSE_AIR_LIMIT == 1 )
				{
					PREV_IS_PAUSE_AIR_LIMIT = 0;
					CMsgDlgThread::GetInstance()->Hide();
				}
				//////////////////////////////////////////////////////////////////////////
				PERROR_DLG->SHOW_ERROR_DLG();
			}
		}

		// Pause By Door Open 확인 
		if( pa::PPAStatus->GetThreadState()->nPauseByDoorOpen == 1 )
		{
			//////////////////////////////////////////////////////////////////////////
			// 2017.07.21 
			// is_pause_ait_limit 메시지가 보여지고 있을 경우, 숨긴다	
			if( PREV_IS_PAUSE_AIR_LIMIT == 1 )
			{
				PREV_IS_PAUSE_AIR_LIMIT = 0;
				CMsgDlgThread::GetInstance()->Hide();
			}
			//////////////////////////////////////////////////////////////////////////
			// 변수 리셋 
			pa::PPAStatus->GetThreadState()->nPauseByDoorOpen = 0;
			// 알림 메시지 
			CString strMsg;
			strMsg.Format( _T("Pause by front door open") );
			CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_INFO, strMsg );
			CMsgDlgThread::GetInstance()->Wait();
		}

// 		//
// 		updateStatus();
// 		// 
// 		updateRemoteModeDisp();
// 		//
// 		updateUsbMemConnectDisp();
// 		//
// 		updateBlockExistDisp();
// 		//
// 		updateProgressBarStatus();
		
		// 사용 안함 
		// updateDemoModeDisp();

		// Restart Timer 
		SetTimer( 2, 100, NULL );
	}
	else if( nIDEvent == 3 ) 
	{
		KillTimer( 3 );

		// update nc file list for remote control
		if( pa::PPAStatus->GetThreadState()->bUpdateNcFileList_ == TRUE ) 
		{
			pa::PNCFileMgr->UpdateNcFileList();
			pa::PPAStatus->GetThreadState()->bUpdateNcFileList_ = FALSE;

			if( pa::PAutoLoader && pa::PAutoLoader->pAutoLoaderConfig_->bUsingAutoLoader ) 
			{
				// AutoLoader의 상태도 업데이트 한다 
				if( pAutoLoaderStateWnd_ ) {
					pAutoLoaderStateWnd_->Invalidate( FALSE );
				}
			}
		}
		// update nc file list for sd memory 
		if( pa::PPAStatus->GetThreadState()->bUpdateNcFileListForSD_ == TRUE ) 
		{
			pa::PNCFileMgr->UpdateNcFileListForSD();
			pa::PPAStatus->GetThreadState()->bUpdateNcFileListForSD_ = FALSE;
		}
		// hide error message box
		if (pa::PPAStatus->GetThreadState()->bHideErrorMsgDialog_ == TRUE)
		{
			if( PERROR_DLG ) {
				PERROR_DLG->RESET_SHOW_ERROR_DLG();
			}
			pa::PPAStatus->GetThreadState()->bHideErrorMsgDialog_ == FALSE;
		}
		// show setup-tool dialog
		if (pa::PPAStatus->GetThreadState()->bShowSetupToolDlg_ == TRUE)
		{
			PostMessage(WM_SETUP, (WPARAM)SETUP_TOOL, (LPARAM)0);
			pa::PPAStatus->GetThreadState()->bShowSetupToolDlg_ = FALSE;
		}
		//
		SetTimer( 3, 1000, NULL );
	}
	else if( nIDEvent == 4 )
	{
		KillTimer( 4 );

		// USB 메모리 연결 여부 확인 
		static CString STR_USB_NAME(_T("/하드 디스크") );
		static int N_USB_EXIST = -1;
		int usb_exist = ( hcutil::IsExistDir( STR_USB_NAME ) == TRUE ) ? 1 : 0;

		if( usb_exist != N_USB_EXIST )
		{
			// usb 연결 여부 변경 
			N_USB_EXIST = usb_exist;

			if( N_USB_EXIST == 0 ) 
			{
				// 해제 
				//	AfxMessageBox( _T("usb notconnect") );
				TRACE( _T("usb notconnect\n") );
				::PostMessage( GetSafeHwnd(), WM_USB_MEMORY, (WPARAM)0, (LPARAM)0 );
			}
			else 
			{
				// 연결
				//	AfxMessageBox( _T("usb connect") );
				TRACE( _T("usb connect\n") );
				::PostMessage( GetSafeHwnd(), WM_USB_MEMORY, (WPARAM)1, (LPARAM)0 );
			}
		}

		//////////////////////////////////////////////////////////////////////////
		// updateStatus();
		updateToolInfoDisp();		// 툴 정보 
		//
		updateSpindleInfoDisp();	// 스핀들 정보 
		//
		updateFeedRateInfoDisp();	// FeedRate 정보 
		//
		updateMillingTimeDisp();	// 작업 시간 정보 
		//
		updateRemoteModeDisp();
		//
		updateUsbMemConnectDisp();
		//
		updateBlockExistDisp();
		//
		updateProgressBarStatus();
		//
		updateNumSelectNcFileDisp();

		SetTimer( 4, 1000, NULL );
	}
	else if( nIDEvent == 5 )
	{
		// 200 mase 
		KillTimer( 5 );

// 		if( pa::PPAAsyncComm[0] == NULL || pa::PPAAsyncComm[1] == NULL ) 
// 		{
// 			pa::PPAStatus->GetThreadState()->nIsConnectedPAController = 0; 
// 		}
// 		else 
// 		{
// 			pa::PPAStatus->GetThreadState()->nIsConnectedPAController = 
// 				(pa::PPAAsyncComm[0]->GetConnectState() == hcsock::ISocket::CONNECTED &&
// 				pa::PPAAsyncComm[1]->GetConnectState() == hcsock::ISocket::CONNECTED) ? 1 : 0;
// 		}

		SetTimer( 5, 200, NULL );
	}


	CDialog::OnTimer(nIDEvent);
}

LRESULT CEPncUIDlg2::OnImgButtonExClicked(WPARAM wparam, LPARAM lparam)
{
	int nID = (int)wparam;

	// Remote Lock 기능 추가 
	if( pa::PPAStatus->GetThreadState()->bRemoteLock_ == FALSE &&
		pa::PPAStatus->GetThreadState()->bIsShowUserConfirmDlg == FALSE )
	{
		switch( (EN_OPER_BUTTON)nID )
		{
		case OPER_BTN_EMO:
			doButtonEMO();
			break;
		case OPER_BTN_SETUP:
			doButtonSetup();
			break;
		case OPER_BTN_START:
		case OPER_BTN_PAUSE:
			doButtonRunPause();
			break;
		case OPER_BTN_STOP:
			doButtonStop();
			break;
		case OPER_BTN_OPEN:
			doButtonOpen();
			break;
		case OPER_BTN_READY_POS:
			doButtonReadyPos();
			break;
		case OPER_BTN_MANUAL_1:
		case OPER_BTN_MANUAL_2:
		case OPER_BTN_MANUAL_3:
		case OPER_BTN_MANUAL_4:
		case OPER_BTN_MANUAL_5:
		case OPER_BTN_MANUAL_6:
			doButtonManual(nID-OPER_BTN_MANUAL_1);
			break;
		case OPER_BTN_TOOL:
		case OPER_BTN_TOOL_ERROR:
			doButtonTool();
			break;
		case OPER_BTN_BLOCK:
			doButtonBlock();
			break;
		case OPER_BTN_NCFILE_ADD:
			doButtonNcFileAdd();
			break;
		case OPER_BTN_NCFILE_DELETE:
			doButtonNcFileDelete();
			break;
		case OPER_BTN_NCFILE_UP:
			doButtonNcFileMoveUp();
			break;
		case OPER_BTN_NCIFLE_DOWN:
			doButtonNcFileMoveDown();
			break;
		case  OPER_BTN_TOOL_COLLET:
			doButtonToolCollet();
			break;
		case OPER_BTN_TOOL_ATCDOOR:
			doButtonToolATCDoor();
			break;
		case OPER_BTN_TOOL_RETURN:
			doButtonToolReturn();
			break;
		case OPER_BTN_TOOL_SETUP:
			doButtonToolSetup();
			break;
		case OPER_BTN_EXPAND:
			doButtonExpand();
			break;
		case OPER_BTN_COLLAPSE:
			doButtonCollapse();
			break;
		case OPER_BTN_FLV_COPY_TO_USB:
			doButtonCopyToUSB();
			break;
		case OPER_BTN_FLV_SELECT_ALL:
			doButtonFLVSelectAll();
			break;
		case OPER_BTN_FLV_DESELECT_ALL:
			doButtonFLVDeselectAll();
			break;
		case OPER_BTN_RESCAN_CASSETTE:
			doButtonRescanCassette();
			break;
		case OPER_BTN_RETURN_ITEMS:
			doButtonReturnItems();
			break;
// 		case OPER_BTN_PROGRAM_COLLAPSE:
// 			doButtonProgramCollapse();
// 			break;
// 		case OPER_BTN_PROGRAM_CLOSE:
// 			doButtonProgramClose();
// 			break;
		}
	}

	return 0;
}

void CEPncUIDlg2::doButtonEMO()
{
	// 2023.04.05 
// 	if( pa::PPAStatus->GetThreadState()->nIsConnectedPAController == 0 )
// 	{
// 		return;
// 	}

	if( pa::PPAStatus->GetThreadState()->hRunMode == pa::RUNMODE_ERROR ) 
	{
		TRACE( _T("CEPncUIDlg::doButtonEmoReset(RESET)\n") );
		//////////////////////////////////////////////////////////////////////////
		// log 
		writeLog(_T("reset button click"));
		//////////////////////////////////////////////////////////////////////////

		//////////////////////////////////////////////////////////////////////////
		// 2018.02.27 EMO 버튼 플래그가 1이면 알림 메시지를 띄운다 
		if( pa::PPAStatus->GetPAStatus()->nEMOButtonFlag != 0 )
		{
			writeLog(_T("emo button pressed"));
			CString strMsg;
			strMsg.Format( _T("Emergency button is pressed\n\rRelease emergency button and try again.") );
			CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_INFO, strMsg );
			CMsgDlgThread::GetInstance()->Wait();
			return ;
		}
		//////////////////////////////////////////////////////////////////////////
		// 2018.05.18 공압 에러 사용이고, 공압이 없으면 알림 메시지를 띄운다 
		// bInput[pa::IN20006_MainAirCheck
		if( (pa::PSWConfig->GetConfigData()->bUsingAirLimitSensor == TRUE) &&
			(pa::PPAStatus->GetPAStatus()->bInput[pa::IN20006_MainAirCheck] == FALSE) )
		{
			writeLog(_T("reset button pressed"));
			CString strMsg;
			strMsg.Format( _T("Reset button is pressed\n\rbut the air is not charged") );
			CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_INFO, strMsg );
			CMsgDlgThread::GetInstance()->Wait();
			return ;
		}

		PPNC_IPC_CLIENT->ErrorReset();
		
		PERROR_DLG->RESET_SHOW_ERROR_DLG();	

		//////////////////////////////////////////////////////////////////////////
		// servo의 power 속성이 0이면, 1이될 때 까지 Wait Dialog를 띄운다 
		if( pa::PPAStatus->GetPAStatus()->nServoPower == 0 || pa::PPAStatus->GetPAStatus()->nGPLErrorCode != 0 ||
			pa::PPAStatus->GetThreadState()->nIsConnectedPAController == 0 ) 
		{
			DWORD	dwTime = GetTickCount();
			CString strMsg;
			BOOL	bIsErrorReset = TRUE;
			strMsg.Format( _T("Wait until error clear...\n") );
			if( pa::PPAStatus->GetThreadState()->nIsConnectedPAController == 0 ) {
				
				CString strTemp;
				strTemp.Format( _T("(Reconnect with controller...)\n") );
				strMsg += strTemp;
				
			/*
				strMsg.Format( _T("Disconnected with controller...") );
				for( int i = 0; i<OPER_BTN_NUM - (6-nNumManualButton_); i++ )
				{
					pOperButtonsEx_[i]->SetEnable( FALSE );
				}
				CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
				
				return;
				*/
			}
			CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_WAIT, CMsgDlg::ICON_INFO, strMsg );

			while( TRUE )
			{
			//	pa::PPAStatus->GetThreadState()->
			//	if( pa::PPAStatus->GetPAStatus()->nServoPower != 0 ) {
				if( pa::PPAStatus->GetPAStatus()->nServoPower != 0 && pa::PPAStatus->GetThreadState()->nIsConnectedPAController != 0 ) {
					break;
				}
				Sleep( 100 );
				if( ( GetTickCount() - dwTime ) > 70000 ) {
					// timeout
					CMsgDlgThread::GetInstance()->Hide();
					bIsErrorReset = FALSE;
					break;
				}
			}

			if( bIsErrorReset == FALSE )
			{
				strMsg.Format( _T("failed error clear") );
				CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
				CMsgDlgThread::GetInstance()->Wait();
			}
			else 
			{
				CMsgDlgThread::GetInstance()->Hide();
			}
		}
	} 
	else 
	{
		TRACE( _T("CEPncUIDlg::doButtonEmoReset(EMG)\n") );
		//////////////////////////////////////////////////////////////////////////
		// log 
		writeLog(_T("emg button click"));
		//////////////////////////////////////////////////////////////////////////
		PPNC_IPC_CLIENT->Emergency();
	}
}

#include "PasswordDlg.h"
void CEPncUIDlg2::doButtonSetup()
{
	BOOL b = TRUE;

	if( PSETUP_DLG->IsWindowVisible() ) {
		return ;
	}

	//////////////////////////////////////////////////////////////////////////
	// log 
	writeLog( _T("setup button click") );
	//////////////////////////////////////////////////////////////////////////

	if( theApp.bNoNeedEnterPassword_ == FALSE ) 
	{
		CPasswordDlg dlg;
		if( dlg.DoModal() != IDOK ) {
			b = FALSE;
		}
	}
	else {
		pa::SET_CURRENT_USERMODE( pa::USER_MODE_RND );
	}

	if( b ) {
		//////////////////////////////////////////////////////////////////////////
		// log 
		writeLog( _T("password ok. change setup mode") );
		//////////////////////////////////////////////////////////////////////////
		PSETUP_DLG->ShowWindow( SW_SHOW );
		PSETUP_DLG->ShowMain();
	} 
	else {
		//////////////////////////////////////////////////////////////////////////
		// log 
		writeLog( _T("password fail.") );
		//////////////////////////////////////////////////////////////////////////
	}
}

void CEPncUIDlg2::doButtonRunPause()
{
	pa::EN_RUNMODE run_mode = pa::PPAStatus->GetRunMode();
	int		nStartLine = 0;
	BOOL	bRun = FALSE;
	DWORD	dwTimeout = 0;

	//////////////////////////////////////////////////////////////////////////
	// log 
	writeLog( _T("run button click") );
	//////////////////////////////////////////////////////////////////////////

	//////////////////////////////////////////////////////////////////////////
	//Door가 열림 센서를 사용하고, 열린 상태로 가공을 시작할 경우, 멈춘다.
	BOOL isUsingOpSensor = pa::PSWConfig->GetConfigData()->bUsingOpPanel;
	BOOL isFrontDoorClosed = pa::PPAStatus->GetPAStatus()->bInput[pa::IN20007_FrontDoorCheck];
	if (isUsingOpSensor && !isFrontDoorClosed)
	{
		CString strMsg;
		writeLog( _T("front door opened before start"));
		strMsg.Format( _T("The front door is opened.\n\nPlease close the front door.") );
		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_INFO, strMsg );
		CMsgDlgThread::GetInstance()->Wait();
		return;
	}
	//////////////////////////////////////////////////////////////////////////

	if( run_mode == pa::RUNMODE_STOP ) 
	{
		// 열려 있는 파일이 없으면, Checking 된 파일을 찾는다 
		if( pa::PPAStatus->GetThreadState()->bIsOpenNCFile == FALSE )
		{
			int nNCFileIndex = pa::PNCFileMgr->FindFirstCheckingNCFileIndex( TRUE );	//PNCFileMgr->FindFirstCheckingNCFileIndex();
			
			if( nNCFileIndex == -1 ) 
			{
				// 열수 있는 파일이 없음 
				//////////////////////////////////////////////////////////////////////////
				// log 
				writeLog( _T("file not exist") );
				//////////////////////////////////////////////////////////////////////////
				return ;
			}
			else 
			{
				//////////////////////////////////////////////////////////////////////////
				// log 
				CString strLog;
				strLog.Format( _T("file open (%d)"), nNCFileIndex );				// index 번째 파일 open 
				writeLog( strLog );
				//////////////////////////////////////////////////////////////////////////

				dwTimeout = pa::PNCFileMgr->EstimateLoadingTime(nNCFileIndex);

				// 파일을 연다 
				PPNC_IPC_CLIENT->Open( nNCFileIndex );								
				Sleep( 500 );
			}
		}

		// 파일이 열려 있는지 확인 
		if( !WaitForFileToOpen(dwTimeout) )
		{
			return ;
		}

		millingStartLine = 0;

		// 이어서 실행여부 확인 
		DWORD dwtemp = pa::PPAStatus->GetThreadState()->hNCFileInfo.machining_lines;
		if( pa::PPAStatus->GetThreadState()->hNCFileInfo.machining_lines != 0 )
		{
			nStartLine = pa::PPAStatus->GetThreadState()->hNCFileInfo.machining_lines;
			int prev_start_line = nStartLine;

			CRestartDialog dlg;
			dlg.SetStartLine( nStartLine );

			if( dlg.DoModal() == IDOK )
			{
				//////////////////////////////////////////////////////////////////////////
				//
				nStartLine = dlg.GetStartLine();
				millingStartLine = nStartLine;
				// 2017.08.09. 이어서 실행할 라인 범위 확인 
				int totalLine = pa::PPAStatus->GetThreadState()->hNCFileInfo.total_lines-1;
				if( nStartLine >= totalLine )
				{
					CString strMsg;
					strMsg.Format( _T("can not input more then %d line"), totalLine );
					CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_WARM, strMsg );
					CMsgDlgThread::GetInstance()->Wait();
					return ;
				}
				//////////////////////////////////////////////////////////////////////////
				// 원래 라인과 재시작 라인이 다를 수 있으므로, 둘다 출력 한다 
				CString strLog;
				strLog.Format( _T("restart : %d [<-%d]"), nStartLine, prev_start_line );
				writeLog( strLog );
			}
			else 
			{
				//////////////////////////////////////////////////////////////////////////
				// log
				writeLog( _T("job cancel") );
				//////////////////////////////////////////////////////////////////////////
				// 작업 취소 
				return ;
			}

		}

		bRun = TRUE;
	}
	else if( run_mode == pa::RUNMODE_PAUSE ) 
	{
		// Pause면, 재시작 
		nStartLine = -1;
		bRun = TRUE;
	}
	else if( run_mode == pa::RUNMODE_RUN ) 
	{
		// Run이면, Pause 
		//////////////////////////////////////////////////////////////////////////
		PPNC_IPC_CLIENT->Pause();
		bRun = FALSE;
	}

	if( bRun ) 
	{
		PPNC_IPC_CLIENT->Run(nStartLine);

		//////////////////////////////////////////////////////////////////////////
		// run 이면 milling_time 변수 초기화 
		nPREV_MILLING_TIME_ = 999999999;
		nBEFORE_TOOLCHANGE_RUNNINGTIME_ = 0;

#ifdef _SAVE_RUNTIME_UI_
		SAVE_RUNNING_TIME(TRUE, pa::PPAStatus->GetThreadState()->hNCFileInfo.file_name, 0, 0, 0, 0 );		// 초기화 
#endif		//////////////////////////////////////////////////////////////////////////
	}
}

void CEPncUIDlg2::doButtonStop()
{
	pa::EN_RUNMODE hRunMode = pa::PPAStatus->GetRunMode();

	if( hRunMode == pa::RUNMODE_RUN || hRunMode == pa::RUNMODE_TORUN || hRunMode == pa::RUNMODE_PAUSE ) 
	{
		PPNC_IPC_CLIENT->Stop();
	} 
}

void CEPncUIDlg2::doButtonOpen()
{
	int nNumNCFiles = pa::PNCFileMgr->GetNumNCFile();
	int nSelectedIndex = -1;

	pa::PPAStatus->GetThreadState()->nNcFileLoadingRate = 0;

	if( pa::PNCFileMgr->GetCurrentWorkNCFileIndex() == -1 )
	{
		// 열려 있는 파일이 없으면, 선택된 파일 중 첫번째 파일을 Open 한다
		//////////////////////////////////////////////////////////////////////////
		// log 
		writeLog( _T("file open button click") );

		//////////////////////////////////////////////////////////////////////////
		// File을 연다 
		
		nSelectedIndex = pa::PNCFileMgr->FindFirstCheckingNCFileIndex( FALSE );

		if( nSelectedIndex != -1 ) 
		{
			int PREV_LOADING_RATE = -1;

			// 파일을 Open 한다
			if( PPNC_IPC_CLIENT ) 
			{
				pa::PPAStatus->GetThreadState()->bIsFileOpening = TRUE;

				PPNC_IPC_CLIENT->Open( nSelectedIndex );

				Sleep( 500 );

				WaitForFileToOpen( pa::PNCFileMgr->EstimateLoadingTime(nSelectedIndex) );
			}

			if( pNCFileListBoxEx_ ) 
			{
				pNCFileListBoxEx_->NCFMObsvr_UpdateNCFileInfo( nSelectedIndex );
			}
		}
		else 
		{
			// 선택된 파일이 없다
			writeLog( _T("not found selected nc-file") );
			//////////////////////////////////////////////////////////////////////////
			// 
			CString strMsg;
			strMsg.Format( _T("not found selected nc-file") );
			CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_WARM, strMsg );
			CMsgDlgThread::GetInstance()->Wait();
			//////////////////////////////////////////////////////////////////////////
		}
	}
	else 
	{
		// 열려 있는 파일이 있으면, 파일을 닫고 is_select를 0으로 리셋한다 
		//////////////////////////////////////////////////////////////////////////
		// log 
		writeLog( _T("file close button click") );
		//////////////////////////////////////////////////////////////////////////

		nSelectedIndex = pa::PNCFileMgr->GetCurrentWorkNCFileIndex();

		// File을 닫을 때 is_select를 0으로 리셋한다  
		pa::PNCFileMgr->SetNCFileSelect( nSelectedIndex, 0, TRUE );
		// File을 닫는다 

		DWORD dwTime = GetTickCount();
		pa::PPAStatus->SetIpcCommandComplete( FALSE );
		PPNC_IPC_CLIENT->Close();
		Sleep( 500 );
		while( pa::PPAStatus->GetThreadState()->bIpcCmdComplete_ == FALSE ) {
			if( (GetTickCount() - dwTime) > 50000 ) {
				// 에러. 걍 넘어간다  
				break;
			}
			Sleep( 100 );
		}

		if( pNCFileListBoxEx_ ) 
		{
			pNCFileListBoxEx_->NCFMObsvr_UpdateNCFileInfo( nSelectedIndex );
		}
	}

	nPREV_MILLING_TIME_ = 999999999;

	pNCFileListBoxEx_->UpdateFileList();
}

bool CEPncUIDlg2::WaitForFileToOpen(DWORD dwTimeout) 
{
	// 파일이 열려 있는지 확인 
	DWORD dwTime = GetTickCount();
	int PREV_LOADING_RATE = -1;
	CString strMsg;

//	if( !pa::PPAStatus->GetThreadState()->bIsOpenNCFile ) {
		strMsg.Format( _T("please...wait until the file is opened") );
		CMsgDlgThread::GetInstance()->Show(CMsgDlg::TYPE_WAIT, CMsgDlg::ICON_INFO, strMsg );
// 	}
	
	while( TRUE ) 
	{
		// 2016.12.14 
	//	if( pa::PPAStatus->GetThreadState()->bIsOpenNCFile ) {
		if( pa::PPAStatus->GetThreadState()->bIsOpenNCFile || pa::PPAStatus->GetRunMode()==pa::RUNMODE_ERROR ) {
			CMsgDlgThread::GetInstance()->Hide();
			return TRUE;
		}

		// 진행율이 변하면 출력 한다 
		int curr_loading_rate = pa::PPAStatus->GetThreadState()->nNcFileLoadingRate;
		if( PREV_LOADING_RATE !=  curr_loading_rate ) {
			PREV_LOADING_RATE = curr_loading_rate;
			strMsg.Format( _T("please...wait until the file is opened\n[%d%%]"), PREV_LOADING_RATE );
			CMsgDlgThread::GetInstance()->SetMessage( strMsg );

			dwTime = GetTickCount();
		}

		// 진행율이 60/100 초 이상 변하지 않으면, 에러 메시지 출력 
		// WinCE6.0에서 30초로 변경 
		if( (GetTickCount() - dwTime) > dwTimeout ) {
			CMsgDlgThread::GetInstance()->Hide();

			strMsg.Format( _T("Failed to open file") ); 
			CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
			CMsgDlgThread::GetInstance()->Wait();

			writeLog( _T("file open error") );
			return FALSE;
		}

		Sleep(500);
	}
}


// void CEPncUIDlg2::doButtonReadyPos()
// {
// 	//////////////////////////////////////////////////////////////////////////
// 	// log 
// 	writeLog( _T("move to ready position button click") );
// 	//////////////////////////////////////////////////////////////////////////
// 
// 	CString strMsg;
// 
// 	strMsg.Format( _T("Do you want to move to ready position ?") );
// 
// 	CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_OKCANCEL, CMsgDlg::ICON_QUEST, strMsg );
// 
// 	CMsgDlg::EN_RET hRet = CMsgDlgThread::GetInstance()->Wait();
// 
// 	if( hRet == CMsgDlg::RET_CANCEL ) {
// 		return ;
// 	}
// 
// 	// AutoLoader 가 있는 장비의 경우, PNC ARM을 up 한다 
// 	if( pa::PAutoLoader && pa::PAutoLoader->IsUsingAutoLoader() )
// 	{
// 		PPNC_IPC_CLIENT->XYS_Gripper_Up();
// 		Sleep( 500 );
// 		while( !theApp.MotionDone( TRUE ) ) {
// 			Sleep( 500 );
// 			if( pa::PPAStatus->GetRunMode() == pa::RUNMODE_ERROR ) {
// 				break;
// 			}
// 		}
// 	}
// 
// 	//
// 	PPNC_IPC_CLIENT->MoveReadyPosition();
// }

void CEPncUIDlg2::doButtonReadyPos()
{
	//////////////////////////////////////////////////////////////////////////
	// log 
	writeLog( _T("Ready Position button click") );
	//////////////////////////////////////////////////////////////////////////

	if( pa::PSWConfig->GetConfigData()->bUseMultipleReadyPos )
	{
		bReadyPosButtonPressed_ = !bReadyPosButtonPressed_;	// let the user choose the position
	}
	else
	{
		doButtonMoveReadyPos();
		bReadyPosButtonPressed_ = FALSE;	//make sure the buttons dont appear
	}
}

void CEPncUIDlg2::doButtonMoveReadyPos()
{
	//////////////////////////////////////////////////////////////////////////
	// log 
	writeLog( _T("move to ready position #1 button click") );
	//////////////////////////////////////////////////////////////////////////

	CString strMsg;
	bReadyPosButtonPressed_ = FALSE;

	if(pa::PSWConfig->GetConfigData()->bConfirmBeforeMoving) {
		strMsg.Format( _T("Do you want to move to ready position?") );
		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_OKCANCEL, CMsgDlg::ICON_QUEST, strMsg );

		CMsgDlg::EN_RET hRet = CMsgDlgThread::GetInstance()->Wait();

		if( hRet == CMsgDlg::RET_CANCEL ) {
			return;
		}
	}

	strMsg.Format(_T("Moving to ready position. please wait."));
	CMsgDlgThread::GetInstance()->Show(CMsgDlg::TYPE_WAIT, CMsgDlg::ICON_INFO, strMsg);

	// AutoLoader 가 있는 장비의 경우, PNC ARM을 up 한다 
	if( pa::PAutoLoader && pa::PAutoLoader->IsUsingAutoLoader() )
	{
		PPNC_IPC_CLIENT->XYS_Gripper_Up();
		Sleep( 500 );
		while( !theApp.MotionDone( TRUE ) ) {
			Sleep( 500 );
			if( pa::PPAStatus->GetRunMode() == pa::RUNMODE_ERROR ) {
				break;
			}
		}
	}

	PPNC_IPC_CLIENT->MoveReadyPosition();
	Sleep(500);
	while(!theApp.MotionDone(TRUE) || theApp.IsManualMoving() == TRUE)
	{
		Sleep(500);
		if (pa::PPAStatus->GetRunMode() == pa::RUNMODE_ERROR) {
			break;
		}
	}

	CMsgDlgThread::GetInstance()->Hide();
}

void CEPncUIDlg2::doButtonManual(int id)
{
	//////////////////////////////////////////////////////////////////////////
	// log 
	writeLog( _T("move to ready position #1 button click") );
	//////////////////////////////////////////////////////////////////////////

	CString strMsg;
	bReadyPosButtonPressed_ = FALSE;

	if(pa::PSWConfig->GetConfigData()->bConfirmBeforeMoving) {
		strMsg.Format( _T("Do you want to move to selected position ?") );
		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_OKCANCEL, CMsgDlg::ICON_QUEST, strMsg );

		CMsgDlg::EN_RET hRet = CMsgDlgThread::GetInstance()->Wait();

		if( hRet == CMsgDlg::RET_CANCEL ) {
			return;
		}
	}

	strMsg.Format(_T("Moving to ready position. please wait."));
	CMsgDlgThread::GetInstance()->Show(CMsgDlg::TYPE_WAIT, CMsgDlg::ICON_INFO, strMsg);

	// AutoLoader 가 있는 장비의 경우, PNC ARM을 up 한다 
	if( pa::PAutoLoader && pa::PAutoLoader->IsUsingAutoLoader() )
	{
		PPNC_IPC_CLIENT->XYS_Gripper_Up();
		Sleep( 500 );
		while( !theApp.MotionDone( TRUE ) ) {
			Sleep( 500 );
			if( pa::PPAStatus->GetRunMode() == pa::RUNMODE_ERROR ) {
				break;
			}
		}
	}

	PPNC_IPC_CLIENT->ProcManualButton(id);
	Sleep(500);

	while(!theApp.MotionDone(TRUE) || theApp.IsManualMoving() == TRUE)
	{
		Sleep(500);
		if (pa::PPAStatus->GetRunMode() == pa::RUNMODE_ERROR) {
			break;
		}
	}

	CMsgDlgThread::GetInstance()->Hide();
}

void CEPncUIDlg2::doButtonTool()
{
	//////////////////////////////////////////////////////////////////////////
	// log 
	writeLog( _T("tool clamp/unclamp button click") );
	//////////////////////////////////////////////////////////////////////////

	bToolButtonPressed_ = !bToolButtonPressed_;	// 값을 반전 시킨다

	pa::PPAStatus->GetThreadState()->bOperationScreen_ToolButtonPressed = bToolButtonPressed_;
}

void CEPncUIDlg2::doButtonBlock()
{
	if (pa::MODEL_INFO.GetAutoLoaderType() == pa::SModelInfo2::AL_TYPE_NONE)
	{
		pa::SModelInfo2::EN_M28_TYPE	hM28Type = pa::SModelInfo2::M28_TYPE_DRY;

		// M28 TYpe 결정 
		switch (pa::MODEL_INFO.GetM28Type())
		{
		case pa::SModelInfo2::M28_TYPE_WET:
			hM28Type = pa::SModelInfo2::M28_TYPE_WET; 
			break;
		case pa::SModelInfo2::M28_TYPE_DRY:
			hM28Type = pa::SModelInfo2::M28_TYPE_DRY; 
			break;
		case pa::SModelInfo2::M28_TYPE_SELECT:
			hM28Type = ( pa::PSWConfig->GetConfigData()->nSelectM28Operation == 0 ) ? 
				pa::SModelInfo2::M28_TYPE_WET : pa::SModelInfo2::M28_TYPE_DRY;
			break;
		}

		// M28 Type에 따라 다른 동작 
		if (hM28Type == pa::SModelInfo2::M28_TYPE_WET)
		{
			// DS200-4W/A/S
			if( pa::PPAStatus->GetPAStatus()->bOutput[pa::OUT20048_WaterPumpOnSignal] == FALSE ) {
				// start water pump 
				PPNC_IPC_CLIENT->CleanRoom( TRUE );
			}
			else {
				// stop water pump
				PPNC_IPC_CLIENT->CleanRoom( FALSE );
			}
		}
		else if (hM28Type == pa::SModelInfo2::M28_TYPE_DRY)
		{
			// DS200-5Z 
			if( pa::PPAStatus->GetPAStatus()->bOutput[pa::OUT20047_VacuumPumpOnSignal] == FALSE ) {
				// start room clearning 
				PPNC_IPC_CLIENT->CleanRoom( TRUE );
			}
			else {
				// stop romm clearning 
				PPNC_IPC_CLIENT->CleanRoom( FALSE );
			}
		}
	}
	else
	{
		// DS200-5P or 5A 
		if (pa::PPAStatus->GetPAStatus()->bOutput[pa::OUT20053_AB_Gripper_Ungrip] == 0) 
		{
			// Grip/Ungrip 전에 A/B축을 이동한다 
#ifdef _STANDARD_COORD_
			// A축 이동 
			PPNC_IPC_CLIENT->SendMDACommand("G00 G90 G54 A0");
#else 
			// B축 이동 
			PPNC_IPC_CLIENT->SendMDACommand("G00 G90 G54 B0");
#endif 
			Sleep(500);
			while (TRUE) { 
				if (theApp.MotionDone(TRUE)) { break; }
				if (pa::PPAStatus->GetRunMode() == pa::RUNMODE_ERROR) {
					return; 
				}
				Sleep(100);
			}
			Sleep(100);
			// 0 이면 Grip 상태. 언그립 한다 
			PPNC_IPC_CLIENT->BlockClamp(FALSE);
		}
		else
		{
			// 1이면 Ungrip 상태. 그립 한다 
			PPNC_IPC_CLIENT->BlockClamp(TRUE);
		}
	}
}

void CEPncUIDlg2::doButtonNcFileAdd()
{
// 	CFileDialog hOpenDlg( TRUE, NULL, NULL, OFN_HIDEREADONLY | OFN_ALLOWMULTISELECT | OFN_OVERWRITEPROMPT, _T("NC Files (*.nc)|*.nc|*.*|") );
	CString filename;
	wchar_t* p = filename.GetBuffer(65535);

	CFileDialog hOpenDlg(TRUE);
	OPENFILENAME& ofn = hOpenDlg.GetOFN();
	ofn.Flags |= OFN_ALLOWMULTISELECT | OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT;
	ofn.lpstrFile = p; 
	ofn.nMaxFile = 65535;
	ofn.lpstrFilter = _T("NC Files (*.nc)\0*.nc");

// 	if( hOpenDlg.DoModal() != IDOK ) {
// 		return ;
// 	}
// 	filename.ReleaseBuffer();

	//////////////////////////////////////////////////////////////////////////
	// NC File의 이름을 입력받는다
	//////////////////////////////////////////////////////////////////////////

	if (isUSBConnected_)
	{
		hOpenDlg.m_ofn.lpstrInitialDir = strDriverName_;
	}
	
	if( hOpenDlg.DoModal() != IDOK ) {
		filename.ReleaseBuffer();
		return ;
	}
	filename.ReleaseBuffer();

	POSITION pos ( hOpenDlg.GetStartPosition() );

 	int i = 0;
	while( pos )
	{
		CString ncFileFullPath(  hOpenDlg.GetNextPathName( pos ) );
		// CString ncFilePathOnly = hOpenDlg.GetPathName();
		// CString ncFileName = ncFileFullPath.Mid(ncFilePathOnly.GetLength() + 1, ncFileFullPath.GetLength());
		// CString ncFileName = hOpenDlg.GetFileName();
		int splitSpot = ncFileFullPath.ReverseFind( '\\' );
		CString ncFileName = ncFileFullPath.Mid(splitSpot+1, ncFileFullPath.GetLength());

		if (ncFileName.GetLength() == 0) {
			CString strMsg;
			strMsg.Format( _T("Failed to copy file") ); 
			CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
			CMsgDlgThread::GetInstance()->Wait();

			writeLog( _T("file copy error") );
			return;
		}

		CopyFile( (LPCTSTR)ncFileFullPath, (LPCTSTR)(CString( NCFILE_PATH ) + CString( _T("\\")) + ncFileName), FALSE );

		CTime time = CTime::GetCurrentTime();
		CString strDateTime = time.Format( _T("%y%m%d_%H%M%S") );
		CString strID;
		strID.Format( _T("%s_%03d"), strDateTime, ++i );
		
		// 작업 데이터에 추가 한다 
		CString strTemp = ncFileName;
		DWORD dwFileSize = 0;
		
		pa::GET_NCFILE_FULL_PATH( strTemp );
		hcutil::GetFileSize( strTemp, &dwFileSize, strTemp );
		
		pa::PNCFileMgr->AddWorkNCFileInfo( (TCHAR*)(LPCTSTR)strID, (TCHAR*)(LPCTSTR)ncFileName, dwFileSize, TRUE );
	}
}

void CEPncUIDlg2::doButtonNcFileDelete()
{
	//////////////////////////////////////////////////////////////////////////
	// log
	writeLog( _T("nc file delete button click") );

	//////////////////////////////////////////////////////////////////////////
	// 선택된 파일을 unregister 하고, sd 메모리에서 삭제 한다.
	// (단, 현재 작업중인 피일은 unregister, 삭제 할 수 없다)
	CString strSelectedFileNames[100];
	CString strTemp;
	int		nNum = 0;
	int		nOpendFileIndex = -1;

	nNum = pNCFileListBoxEx_->GetSelectedFileName( strSelectedFileNames );

	if (nNum == 0) 
	{
		strTemp.Format(_T("No file selected."));
		CMsgDlgThread::GetInstance()->Show(CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_INFO, strTemp);
		CMsgDlgThread::GetInstance()->Wait();
		return ;
	}
	
	for( int i = 0; i<nNum; i++ )
	{
		if( pa::PNCFileMgr->RemoveWorkNCFileInfo( strSelectedFileNames[i] ) == FALSE ) 
		{
			// 파일이 열려 있으면, 삭제할 수 없다 
			nOpendFileIndex = i;
		}
		else
		{
			CString strFile, strErrMsg;
			strFile.Format( _T("%s\\%s"), NCFILE_PATH, strSelectedFileNames[i] );
			// 파일 삭제 
			if( hcutil::DeleteFile( strFile, strErrMsg ) == FALSE ) 
			{
				// 파일 삭제 중 에러 
				// AfxMessageBox( strErrMsg, MB_OK|MB_ICONERROR );
			}
		}
	}

	if (nOpendFileIndex != -1)
	{
		strTemp.Format(_T("Opend file cannot be deleted \r\\n\r\n\"%s\""), strSelectedFileNames[nOpendFileIndex]);
		CMsgDlgThread::GetInstance()->Show(CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_INFO, strTemp);
		CMsgDlgThread::GetInstance()->Wait();
	}

	//////////////////////////////////////////////////////////////////////////
	// Registered Nc 파일 리스트를 전송 한다 
	if( pa::PPAStatus->GetThreadState()->bSendRegistered_NCFileList_ == FALSE ) {
		pa::PPAStatus->GetThreadState()->bSendRegistered_NCFileList_ = TRUE;
	}
	//////////////////////////////////////////////////////////////////////////
	// SD 메모리의 NC 파일 리스트를 전송 한다 
	if( pa::PPAStatus->GetThreadState()->bSendSDMemory_NCFileList_ == FALSE ) {
		pa::PPAStatus->GetThreadState()->bSendSDMemory_NCFileList_ = TRUE;
	}
	//////////////////////////////////////////////////////////////////////////
}

void CEPncUIDlg2::doButtonNcFileMoveUp()
{
	//////////////////////////////////////////////////////////////////////////
	// log 
	writeLog( _T("nc file up button click") );
	//////////////////////////////////////////////////////////////////////////

	if( pNCFileListBoxEx_ ) 
	{
		pNCFileListBoxEx_->MoveUp();
	}
}

void CEPncUIDlg2::doButtonNcFileMoveDown()
{
	//////////////////////////////////////////////////////////////////////////
	// log 
	writeLog( _T("nc file down button click") );
	//////////////////////////////////////////////////////////////////////////

	if( pNCFileListBoxEx_ ) 
	{
		pNCFileListBoxEx_->MoveDown();
	}
}

void CEPncUIDlg2::doButtonToolCollet()
{
	//////////////////////////////////////////////////////////////////////////
	// log 
	writeLog( _T("tool->collet button click") );
	//////////////////////////////////////////////////////////////////////////
	bToolButtonPressed_ = FALSE;
	pa::PPAStatus->GetThreadState()->bOperationScreen_ToolButtonPressed = bToolButtonPressed_;

	if( pa::PPAStatus->GetPAStatus()->bOutput[pa::OUT20040_ToolClamp] == FALSE )
	{
		PPNC_IPC_CLIENT->ToolClamp( TRUE );
		//////////////////////////////////////////////////////////////////////////
		// 언-클램프일 경우, 툴 번호를 리셋한다 
		writeLog( _T("reset tool no") );
		//////////////////////////////////////////////////////////////////////////
		PPNC_IPC_CLIENT->SendMDACommand( "M139" );
	}
	else 
	{
		PPNC_IPC_CLIENT->ToolClamp( FALSE );
	}
}

void CEPncUIDlg2::doButtonToolATCDoor()
{
	//////////////////////////////////////////////////////////////////////////
	// log 
	writeLog( _T("tool->atcdoor button click") );
	//////////////////////////////////////////////////////////////////////////
	bToolButtonPressed_ = FALSE;
	pa::PPAStatus->GetThreadState()->bOperationScreen_ToolButtonPressed = bToolButtonPressed_;

	if (pa::MODEL_INFO.IsUsingATCDoor())
	{
		if (pa::PPAStatus->GetPAStatus()->bInput[pa::IN20013_AtcDoorOpenCheck_] == FALSE)
		{
			// open 되어 있으므로, open 한다 
			PPNC_IPC_CLIENT->ATCDoor(TRUE);
		}
		else
		{
			// close 되어 있으므로 close 한다 
			PPNC_IPC_CLIENT->ATCDoor(FALSE);
		}
	}
}

void CEPncUIDlg2::doButtonToolReturn()
{
	//////////////////////////////////////////////////////////////////////////
	// log 
	writeLog( _T("tool->return button click") );
	//////////////////////////////////////////////////////////////////////////
	bToolButtonPressed_ = FALSE;
	pa::PPAStatus->GetThreadState()->bOperationScreen_ToolButtonPressed = bToolButtonPressed_;

	CString strMsg;

	strMsg.Format( _T("do you want to return tool ?") );

	CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_OKCANCEL, CMsgDlg::ICON_QUEST, strMsg );
	CMsgDlg::EN_RET ret = CMsgDlgThread::GetInstance()->Wait();
	CMsgDlgThread::GetInstance()->Hide();

	if( ret == CMsgDlg::RET_OK ) 
	{
		strMsg.Format( _T("wait for tool return complete") );
		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_WAIT, CMsgDlg::ICON_INFO, strMsg );

		PPNC_IPC_CLIENT->SendMDACommand( "M148" );
		Sleep( 500 );
		while( !theApp.MotionDone( TRUE ) ) 
		{
			Sleep(1);
			
			theApp.MsgPump();

			if( pa::PPAStatus->GetThreadState()->hRunMode == pa::RUNMODE_ERROR )
			{
				CMsgDlgThread::GetInstance()->Hide();
				break;
			}
		}

		CMsgDlgThread::GetInstance()->Hide();
	}
}

void CEPncUIDlg2::doButtonToolSetup()
{
	//////////////////////////////////////////////////////////////////////////
	// log 5
	writeLog( _T("tool->setup button click") );
	//////////////////////////////////////////////////////////////////////////
	bToolButtonPressed_ = FALSE;
	pa::PPAStatus->GetThreadState()->bOperationScreen_ToolButtonPressed = bToolButtonPressed_;

	BOOL b = TRUE;

// #ifndef _DEBUG
// 	if( theApp.bNoNeedEnterPassword_ == FALSE ) {
// 		CPasswordDlg dlg;
// 		if( dlg.DoModal() != IDOK ) {
// 			b = FALSE;
// 		}
// 	}
// #endif
//	pa::USER_MODE = pa::USER_MODE_USR;
	pa::SET_CURRENT_USERMODE( pa::USER_MODE_USR );

	if( b ) {
		//////////////////////////////////////////////////////////////////////////
		// log 
		writeLog( _T("password ok. change setup mode") );
		//////////////////////////////////////////////////////////////////////////
		PSETUP_DLG->ShowWindow( SW_SHOW );
		PSETUP_DLG->ShowToolSetup();
	} else {
		//////////////////////////////////////////////////////////////////////////
		// log 
		writeLog( _T("password fail.") );
		///////
	}
}

void CEPncUIDlg2::doButtonExpand()
{
	writeLog( _T("expand button click") );

	if( pNCFileListBoxEx_ ) 
	{
		pOperButtonsEx_[OPER_BTN_COLLAPSE]->ShowWindow( SW_SHOW );
		pOperButtonsEx_[OPER_BTN_EXPAND]->ShowWindow( SW_HIDE );
		((CStatic*)GetDlgItem(IDC_STATIC_NUM_SELECTED_FILE_COLLAPSE))->ShowWindow( SW_SHOW );
		((CStatic*)GetDlgItem(IDC_STATIC_NUM_SELECTED_FILE_EXPAND))->ShowWindow( SW_HIDE );

		pOperButtonsEx_[OPER_BTN_FLV_SELECT_ALL]->SetWindowPos( &wndTop, 374, 154, 0, 0, SWP_NOSIZE );
		pOperButtonsEx_[OPER_BTN_FLV_DESELECT_ALL]->SetWindowPos( &wndTop, 524, 154, 0, 0, SWP_NOSIZE );
		pOperButtonsEx_[OPER_BTN_FLV_COPY_TO_USB]->SetWindowPos( &wndTop, 674, 154, 0, 0, SWP_NOSIZE );

		pNCFileListBoxEx_->Expand();
		pNCFileListBoxEx_->Invalidate( FALSE );
	}
}

void CEPncUIDlg2::doButtonCollapse()
{
	writeLog( _T("collapse button click") );

	if( pNCFileListBoxEx_ ) 
	{
		pOperButtonsEx_[OPER_BTN_EXPAND]->ShowWindow( SW_SHOW );
		pOperButtonsEx_[OPER_BTN_COLLAPSE]->ShowWindow( SW_HIDE );
		((CStatic*)GetDlgItem(IDC_STATIC_NUM_SELECTED_FILE_COLLAPSE))->ShowWindow( SW_HIDE );
		((CStatic*)GetDlgItem(IDC_STATIC_NUM_SELECTED_FILE_EXPAND))->ShowWindow( SW_SHOW );

		pOperButtonsEx_[OPER_BTN_FLV_SELECT_ALL]->SetWindowPos( &wndTop, 374, 607, 0, 0, SWP_SHOWWINDOW | SWP_NOSIZE );
		pOperButtonsEx_[OPER_BTN_FLV_DESELECT_ALL]->SetWindowPos( &wndTop, 524, 607, 0, 0, SWP_SHOWWINDOW | SWP_NOSIZE );
		pOperButtonsEx_[OPER_BTN_FLV_COPY_TO_USB]->SetWindowPos( &wndTop, 674, 607, 0, 0, SWP_SHOWWINDOW | SWP_NOSIZE );	
				
		pNCFileListBoxEx_->Collapse();
		pNCFileListBoxEx_->Invalidate( FALSE );
	}
}

void CEPncUIDlg2::doButtonCopyToUSB()
{
// 	CString strMsg;
// 	strMsg.Format( _T("\"Copy\" To USB is currently not supported in PC Version.") );
// 	CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_WARM, strMsg );
// 	CMsgDlgThread::GetInstance()->Wait();

	CFileCopyDlg dlg;
	int nNum = 0;
	CString strFileName[100];

	nNum = pNCFileListBoxEx_->GetUpDownSelectedFileName(strFileName);
	CString strMsg;

	if ( nNum == 0 )
	{
		strMsg.Format( _T("Please select files to 'copy to usb' by clicking each file's \ntitle and not by it's checkbox.") );
		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_WARM, strMsg );
		CMsgDlgThread::GetInstance()->Wait();
	}

	else if ( nNum > 0 )
	{
		if ( isUSBConnected_ )
		{
			CString strPath;
			strPath.Format( _T("%s"),  strDriverName_ );

			dlg.SetSrcFileName( strFileName, nNum );
			dlg.SetSrcPath( pa::P_USB_NCFILE_PATH );
			dlg.SetDstPath( strPath );
			dlg.DoModal();
		}

		else
		{
			strMsg.Format( _T("USB cannot be found") );
			CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_WARM, strMsg );
			CMsgDlgThread::GetInstance()->Wait();
		}
	}
}

void CEPncUIDlg2::doButtonFLVSelectAll()
{
	int nNum = pa::PNCFileMgr->GetNumNCFile();

	for( int i = 0; i<nNum; i++ )
	{
		pa::PNCFileMgr->SetNCFileSelect( i, 1, TRUE );
	}
}

void CEPncUIDlg2::doButtonFLVDeselectAll()
{
	int nNum = pa::PNCFileMgr->GetNumNCFile();

	for( int i = 0; i<nNum; i++ )
	{
		pa::PNCFileMgr->SetNCFileSelect( i, 0, TRUE );
	}
}

void CEPncUIDlg2::doButtonRescanCassette()
{
	CAutoLoaderRefillDlg dlg;

	dlg.DoModal();
}

void CEPncUIDlg2::doButtonReturnItems()
{
	CString strMsg;

	strMsg.Format( _T("Do you want to return your items ?") );

	CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_OKCANCEL, CMsgDlg::ICON_QUEST, strMsg );
	CMsgDlg::EN_RET ret = CMsgDlgThread::GetInstance()->Wait();
	CMsgDlgThread::GetInstance()->Hide();

	if( ret == CMsgDlg::RET_OK ) 
	{
		
		if (! (pa::PPAStatus->GetPAStatus()->bInput[pa::IN20017_DetectedBlock] ||
			pa::PPAStatus->GetPAStatus()->bInput[pa::IN20016_AutoLoader_PNC_Sensing_Item] ||
			pa::PPAStatus->GetPAStatus()->bInput[pa::IN20028_AutoLoader_Sensing_Block])
		) {
			strMsg.Format( _T("There is no item to return.") );
			CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_QUEST, strMsg );
			CMsgDlg::EN_RET ret = CMsgDlgThread::GetInstance()->Wait();

			if ( ret == CMsgDlg::RET_OK ) {
				return;
			}
		} else {
			strMsg.Format( _T("Please wait for return to complete...") );
			CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_INFO, strMsg );

			PPNC_IPC_CLIENT->ReturnItems();
			Sleep( 500 );

			CMsgDlg* pDlg_ = CMsgDlgThread::GetInstance()->GetDlg();

			while( pa::PPAStatus->GetRunMode() != pa::RUNMODE_STOP ) 
			{
				Sleep(1);

				if ( !pDlg_->IsWindowVisible() ) 
				{
					PPNC_IPC_CLIENT->Stop();
					CMsgDlgThread::GetInstance()->Hide();
					break;
				}
				
				theApp.MsgPump();

				if( pa::PPAStatus->GetThreadState()->hRunMode == pa::RUNMODE_ERROR )
				{
					CMsgDlgThread::GetInstance()->Hide();
					break;
				}
			}

			CMsgDlgThread::GetInstance()->Hide();
		} 
	}
}

// void CEPncUIDlg2::doButtonProgramCollapse()
// {
// 	this->ShowWindow(SW_MINIMIZE);
// }
// 
// void CEPncUIDlg2::doButtonProgramClose()
// {
// 	CDialog::OnOK();
// }

//////////////////////////////////////////////////////////////////////////

LRESULT CEPncUIDlg2::OnAutoLoaderRefill(WPARAM wparam, LPARAM lparam)
{
	//////////////////////////////////////////////////////////////////////////
	// log 
	writeLog( _T("autoloader refill button click") ); 
	//////////////////////////////////////////////////////////////////////////

	CAutoLoaderRefillDlg dlg;

	dlg.DoModal();

	return 0;
}

//////////////////////////////////////////////////////////////////////////

// void CEPncUIDlg2::updateButtonState()
// {
// 	static int PREV_BTN_ENA[OPER_BTN_NUM] = { -1, -1, -1, -1, -1,  -1, -1, -1, -1, -1,  -1, -1, -1, -1, -1,  -1, -1, -1 };	// enable
// 	static int PREV_BTN_BLK[OPER_BTN_NUM] = { -1, -1, -1, -1, -1,  -1, -1, -1, -1, -1,  -1, -1, -1, -1, -1,  -1, -1, -1 };	// blink
// 	static int PREV_BTN_SEL[OPER_BTN_NUM] = { -1, -1, -1, -1, -1,  -1, -1, -1, -1, -1,  -1, -1, -1, -1, -1,  -1, -1, -1 };	// select
// 	int btn_ena[OPER_BTN_NUM] = { 0, 0, 0, 0, 0,  0, 0, 0, 0, 0,  0, 0, 0, 0, 0,  0, 0, 0 };
// 	int btn_blk[OPER_BTN_NUM] = { 0, 0, 0, 0, 0,  0, 0, 0, 0, 0,  0, 0, 0, 0, 0,  0, 0, 0 };
// 	int btn_sel[OPER_BTN_NUM] = { 0, 0, 0, 0, 0,  0, 0, 0, 0, 0,  0, 0, 0, 0, 0,  0, 0, 0 };
// 
// 	pa::EN_RUNMODE	hRunMode = pa::PPAStatus->GetThreadState()->hRunMode;
// 	BOOL	bOriginComplete = pa::PPAStatus->GetThreadState()->bIsOriginComplete_;
// 	BOOL	bIsReady = (pa::PPAStatus->GetPAStatus()->nRunStatus == pa::PA_RUN_STATUS_IDLE );
// 	BOOL	bIsSpindleRun = (pa::PPAStatus->GetPAStatus()->nSpindleRun != 0);
// 	int		nIndex = 0;
// 
// #ifdef _HAS_MACHINE_
// 
// 		//////////////////////////////////////////////////////////////////////////
// 		// EMO 버튼 
// 		btn_ena[nIndex]	= 1;
// 		btn_blk[nIndex] = ( hRunMode == pa::RUNMODE_ERROR ) ? 1 : 0; 
// 		btn_sel[nIndex] = 0;
// 		nIndex++;
// 
// 		//////////////////////////////////////////////////////////////////////////
// 		// setup 버튼 
// 		btn_ena[nIndex] = ( hRunMode == pa::RUNMODE_STOP || hRunMode == pa::RUNMODE_ERROR ) ? 1 : 0;
// 		btn_blk[nIndex] = 0;
// 		btn_sel[nIndex] = 0;
// 		nIndex++;
// 
// 		// File List View is open.
// 		if ( pOperButtonsEx_[OPER_BTN_COLLAPSE]->IsWindowVisible() ) {
// 			pOperButtonsEx_[OPER_BTN_START]->ShowWindow( SW_HIDE );
// 			pOperButtonsEx_[OPER_BTN_PAUSE]->ShowWindow( SW_HIDE );
// 			pOperButtonsEx_[OPER_BTN_STOP]->ShowWindow( SW_HIDE );
// 
// 			pOperButtonsEx_[OPER_BTN_OPEN]->ShowWindow( SW_HIDE );
// 
// 			pOperButtonsEx_[OPER_BTN_TOOL]->ShowWindow( SW_HIDE );
// 			pOperButtonsEx_[OPER_BTN_TOOL_ERROR]->ShowWindow( SW_HIDE );
// 			pOperButtonsEx_[OPER_BTN_TOOL_SETUP]->ShowWindow( SW_HIDE );
// 			pOperButtonsEx_[OPER_BTN_TOOL_RETURN]->ShowWindow( SW_HIDE );
// 			pOperButtonsEx_[OPER_BTN_TOOL_ATCDOOR]->ShowWindow( SW_HIDE );
// 			pOperButtonsEx_[OPER_BTN_TOOL_COLLET]->ShowWindow( SW_HIDE );
// 
// 			pOperButtonsEx_[OPER_BTN_READY_POS]->ShowWindow( SW_HIDE );
// 			pOperButtonsEx_[OPER_BTN_BLOCK]->ShowWindow( SW_HIDE );
// 
// 			((CStatic*)GetDlgItem(IDC_STATIC_PROGRESS_PERCENT))->ShowWindow( SW_HIDE );
// 		} else {
// 			pOperButtonsEx_[OPER_BTN_STOP]->ShowWindow( SW_SHOW );
// 			pOperButtonsEx_[OPER_BTN_OPEN]->ShowWindow( SW_SHOW );
// 			if (isToolError_ == TRUE)
// 			{
// 				pOperButtonsEx_[OPER_BTN_TOOL]->ShowWindow( SW_HIDE );
// 				pOperButtonsEx_[OPER_BTN_TOOL_ERROR]->ShowWindow( SW_SHOW );
// 			}
// 
// 			else
// 			{
// 				pOperButtonsEx_[OPER_BTN_TOOL]->ShowWindow( SW_SHOW );
// 				pOperButtonsEx_[OPER_BTN_TOOL_ERROR]->ShowWindow( SW_HIDE );
// 			}
// 
// 			((CStatic*)GetDlgItem(IDC_STATIC_PROGRESS_PERCENT))->ShowWindow( SW_SHOW );
// 		}
// 
// 		//////////////////////////////////////////////////////////////////////////
// 		// 
// 		if ( !pOperButtonsEx_[OPER_BTN_COLLAPSE]->IsWindowVisible() ) {
// 			if( hRunMode == pa::RUNMODE_STOP || hRunMode == pa::RUNMODE_PAUSE || hRunMode == pa::RUNMODE_ERROR ) {
// 				pOperButtonsEx_[OPER_BTN_START]->ShowWindow( SW_SHOW );
// 				pOperButtonsEx_[OPER_BTN_PAUSE]->ShowWindow( SW_HIDE );
// 			} else {
// 				pOperButtonsEx_[OPER_BTN_PAUSE]->ShowWindow( SW_SHOW );
// 				pOperButtonsEx_[OPER_BTN_START]->ShowWindow( SW_HIDE );
// 			}
// 		}
// 		//////////////////////////////////////////////////////////////////////////
// 
// 		//////////////////////////////////////////////////////////////////////////
// 		// start 버튼:  
// 		btn_ena[nIndex] = ( bOriginComplete && ( hRunMode == pa::RUNMODE_STOP || hRunMode == pa::RUNMODE_PAUSE ) ) ? 1 : 0;
// 		btn_blk[nIndex] = ( hRunMode == pa::RUNMODE_PAUSE ) ? 1 : 0;
// 		btn_sel[nIndex] = 0;
// 		nIndex++; 
// 
// 		//////////////////////////////////////////////////////////////////////////
// 		// pause 버튼 
// 		btn_ena[nIndex] = ( bOriginComplete && ( /*hRunMode == pa::RUNMODE_TORUN ||*/ hRunMode == pa::RUNMODE_RUN ) ) ? 1 : 0;		
// 		btn_blk[nIndex] = ( /*hRunMode == pa::RUNMODE_TORUN ||*/ hRunMode == pa::RUNMODE_RUN ) ? 1 : 0; 
// 		btn_sel[nIndex] = 0;
// 		nIndex++; 
// 
// 		//////////////////////////////////////////////////////////////////////////
// 		// stop 버튼 
// 		btn_ena[nIndex] = ( bOriginComplete && ( hRunMode == pa::RUNMODE_TORUN || hRunMode == pa::RUNMODE_RUN || hRunMode == pa::RUNMODE_PAUSE ) ) ? 1 : 0;
// 	//	btn_blk[nIndex] = 0;
// 		btn_blk[nIndex] = ( hRunMode == pa::RUNMODE_TORUN ) ? 1 : 0;
// 		btn_sel[nIndex] = 0;
// 		nIndex++;
// 
// 		//////////////////////////////////////////////////////////////////////////
// 		// open 버튼 
// 		btn_ena[nIndex] = ( bOriginComplete && hRunMode == pa::RUNMODE_STOP ) ? 1 : 0;
// 		btn_blk[nIndex] = 0;
// 		btn_sel[nIndex] = ( pa::PNCFileMgr->GetCurrentWorkNCFileIndex() != -1 ) ? 1 : 0;
// 		nIndex++; 
// 
// 		//////////////////////////////////////////////////////////////////////////
// 		// ready-pos 버튼 
// 		if( bToolButtonPressed_ ) {
// 			if( pOperButtonsEx_[OPER_BTN_READY_POS]->IsWindowVisible() == TRUE ) { pOperButtonsEx_[OPER_BTN_READY_POS]->ShowWindow( SW_HIDE ); }
// 		} else {
// 			if( pOperButtonsEx_[OPER_BTN_READY_POS]->IsWindowVisible() == FALSE && !pOperButtonsEx_[OPER_BTN_COLLAPSE]->IsWindowVisible() ) { pOperButtonsEx_[OPER_BTN_READY_POS]->ShowWindow( SW_SHOW ); }
// 		}
// 		btn_ena[nIndex] = ( bOriginComplete && bIsReady && ( hRunMode == pa::RUNMODE_STOP ) );
// 		btn_blk[nIndex] = 0;
// 		btn_sel[nIndex] = 0;
// 		nIndex++;
// 
// 		//////////////////////////////////////////////////////////////////////////
// 		// tool 버튼 
// 		btn_ena[nIndex] = ( bOriginComplete && hRunMode == pa::RUNMODE_STOP ) ? 1 : 0;
// 		btn_blk[nIndex] = 0;
// 		btn_sel[nIndex] = ( bToolButtonPressed_ == TRUE ) ? 1 : 0;
// 		nIndex++;
// 
// 		//////////////////////////////////////////////////////////////////////////
// 		// tool Error 버튼
// 		btn_ena[nIndex] = ( bOriginComplete && hRunMode == pa::RUNMODE_STOP ) ? 1 : 0;
// 		btn_blk[nIndex] = 0;
// 		btn_sel[nIndex] = ( bToolButtonPressed_ == TRUE ) ? 1 : 0;
// 		nIndex++;
// 
// 		// tool 버튼 전환
// 		static BOOL PrevToolError = TRUE;
// 		isToolError_ = FALSE;
// 
// 		for (int i = 0; i<pa::PUIToolPocketAutoTeaching->GetToolNum(); i++)
// 		{
// 			DWORD dwErrCode = pa::PTool->GetToolData(i+1)->dwErrCode;
// 			if (dwErrCode != 0)
// 			{
// 				isToolError_ = TRUE;
// 				break;
// 			}
// 		}
// 
// 		if (PrevToolError != isToolError_)
// 		{
// 			if (isToolError_)
// 			{
// 				PrevToolError = TRUE;
// 				pOperButtonsEx_[OPER_BTN_TOOL]->ShowWindow(SW_HIDE);
// 				pOperButtonsEx_[OPER_BTN_TOOL_ERROR]->ShowWindow(SW_SHOW);
// 			}
// 			else
// 			{
// 				PrevToolError = FALSE;
// 				pOperButtonsEx_[OPER_BTN_TOOL]->ShowWindow(SW_SHOW);
// 				pOperButtonsEx_[OPER_BTN_TOOL_ERROR]->ShowWindow(SW_HIDE);
// 			}
// 		}
// 
// 		//////////////////////////////////////////////////////////////////////////
// 		// block 버튼 
// 		if( bToolButtonPressed_ ) {
// 			if( pOperButtonsEx_[OPER_BTN_BLOCK]->IsWindowVisible() == TRUE ) { pOperButtonsEx_[OPER_BTN_BLOCK]->ShowWindow( SW_HIDE ); }
// 		} else {
// 			if( pOperButtonsEx_[OPER_BTN_BLOCK]->IsWindowVisible() == FALSE && !pOperButtonsEx_[OPER_BTN_COLLAPSE]->IsWindowVisible() ) { pOperButtonsEx_[OPER_BTN_BLOCK]->ShowWindow( SW_SHOW ); }
// 		}
// 		//btn_ena[nIndex] = ( bOriginComplete && bIsReady && pa::PAutoLoader->IsUsingAutoLoader() && hRunMode == pa::RUNMODE_STOP ) ? 1 : 0;
// 		btn_blk[nIndex] = 0;
// 		btn_sel[nIndex] = 0;
// 
// 		if (pa::MODEL_INFO.GetAutoLoaderType() == pa::SModelInfo2::AL_TYPE_NONE)
// 		{
// 			int nType = 0;	// 0:DRY, 1:WET
// 			switch( pa::MODEL_INFO.GetM28Type() )
// 			{
// 			case pa::SModelInfo2::M28_TYPE_DRY: nType = 0; break;
// 			case pa::SModelInfo2::M28_TYPE_WET: nType = 1; break;
// 			case pa::SModelInfo2::M28_TYPE_SELECT: 
// 				if( pa::PSWConfig->GetConfigData()->nSelectM28Operation == 0 ) nType = 1;
// 				else nType = 0;
// 				break;
// 			}
// 
// 			if( nType == 0 ) {
// 				// DRY 
// 				btn_ena[nIndex] = ( bOriginComplete && bIsReady && hRunMode == pa::RUNMODE_STOP ) ? 1 : 0;
// 				btn_sel[nIndex] = ( pa::PPAStatus->GetPAStatus()->bOutput[pa::OUT20047_VacuumPumpOnSignal] != FALSE ) ? 1 : 0;
// 			} else {
// 				// WET
// 				btn_ena[nIndex] = ( bOriginComplete && bIsReady && hRunMode == pa::RUNMODE_STOP ) ? 1 : 0;
// 				btn_sel[nIndex] = ( pa::PPAStatus->GetPAStatus()->bOutput[pa::OUT20048_WaterPumpOnSignal] != FALSE ) ? 1 : 0;
// 			}
// 		}
// 		else
// 		{
// 			// BLOCK or DISK
// 			btn_ena[nIndex] = (bOriginComplete && bIsReady && hRunMode==pa::RUNMODE_STOP) ? 1 : 0;
// 			btn_sel[nIndex] = (pa::PPAStatus->GetPAStatus()->bOutput[pa::OUT20053_AB_Gripper_Ungrip]==FALSE) ? 0 : 1;
// 		}
// 		nIndex++;
// 
// 		//////////////////////////////////////////////////////////////////////////
// 		// file add 버튼 
// 		btn_ena[nIndex] = ( bOriginComplete ) ? 1 : 0;
// 		btn_blk[nIndex] = 0;
// 		btn_sel[nIndex] = 0;
// 		nIndex++;
// 
// 		//////////////////////////////////////////////////////////////////////////
// 		// file delete 버튼 
// 		btn_ena[nIndex] = ( bOriginComplete ) ? 1 : 0;
// 		btn_blk[nIndex] = 0;
// 		btn_sel[nIndex] = 0; 
// 		nIndex++;
// 
// 		//////////////////////////////////////////////////////////////////////////
// 		// file up 버튼 
// 		btn_ena[nIndex] = ( bOriginComplete ) ? 1 : 0;
// 		btn_blk[nIndex] = 0;
// 		btn_sel[nIndex] = 0;
// 		nIndex++;
// 
// 		//////////////////////////////////////////////////////////////////////////
// 		// file down 버튼 
// 		btn_ena[nIndex] = ( bOriginComplete ) ? 1 : 0;
// 		btn_blk[nIndex] = 0;
// 		btn_sel[nIndex] = 0;
// 		nIndex++;
// 
// 		//////////////////////////////////////////////////////////////////////////
// 		// Tool - Collet 
// 		if( bToolButtonPressed_ ) 
// 		{
// 			if (!pOperButtonsEx_[OPER_BTN_COLLAPSE]->IsWindowVisible() ) {
// 				if( !pOperButtonsEx_[OPER_BTN_TOOL_COLLET]->IsWindowVisible() ) { pOperButtonsEx_[OPER_BTN_TOOL_COLLET]->ShowWindow( SW_SHOW ); }
// 				if( !pOperButtonsEx_[OPER_BTN_TOOL_ATCDOOR]->IsWindowVisible() ) { pOperButtonsEx_[OPER_BTN_TOOL_ATCDOOR]->ShowWindow( SW_SHOW ); }
// 				if( !pOperButtonsEx_[OPER_BTN_TOOL_RETURN]->IsWindowVisible() ) { pOperButtonsEx_[OPER_BTN_TOOL_RETURN]->ShowWindow( SW_SHOW ); }
// 				if( !pOperButtonsEx_[OPER_BTN_TOOL_SETUP]->IsWindowVisible() ) { pOperButtonsEx_[OPER_BTN_TOOL_SETUP]->ShowWindow( SW_SHOW ); }
// 			}
// 			//////////////////////////////////////////////////////////////////////////
// 			// Tool -> Collet 
// 			btn_ena[nIndex] = ( bOriginComplete && bIsReady && !bIsSpindleRun && hRunMode == pa::RUNMODE_STOP ) ? 1 : 0;
// 			btn_sel[nIndex] = (pa::PPAStatus->GetPAStatus()->bOutput[pa::OUT20040_ToolClamp] != FALSE ) ? 0 : 1;
// 			nIndex++;
// 
// 			//////////////////////////////////////////////////////////////////////////
// 			// Tool -> ATC-Door
// 			if (pa::MODEL_INFO.IsUsingATCDoor())
// 			{
// 				btn_ena[nIndex] = ( bOriginComplete && bIsReady && hRunMode == pa::RUNMODE_STOP ) ? 1 : 0;
// 				btn_sel[nIndex] = ( pa::PPAStatus->GetPAStatus()->bInput[pa::IN20013_AtcDoorOpenCheck_] == TRUE ) ? 1 : 0;
// 			}
// 			else
// 			{
// 				btn_ena[nIndex] = 0;
// 				btn_sel[nIndex] = 0; 
// 			}
// 			nIndex++;
// 
// 			//////////////////////////////////////////////////////////////////////////
// 			// Tool -> Return 
// 			int tool_no = pa::PPAStatus->GetPAStatus()->nCurrentToolNo; 
// 			btn_ena[nIndex] = ( bOriginComplete && bIsReady && !bIsSpindleRun && hRunMode == pa::RUNMODE_STOP && tool_no != 0 ) ? 1 : 0;
// 			nIndex++;
// 
// 			//////////////////////////////////////////////////////////////////////////
// 			// Tool -> Setup
// 			btn_ena[nIndex] = ( bOriginComplete && (hRunMode == pa::RUNMODE_STOP || hRunMode == pa::RUNMODE_ERROR) ) ? 1 : 0;
// 			nIndex++;
// 		}
// 		else 
// 		{
// 			if( pOperButtonsEx_[OPER_BTN_TOOL_COLLET]->IsWindowVisible() ) { pOperButtonsEx_[OPER_BTN_TOOL_COLLET]->ShowWindow( SW_HIDE ); }
// 			if( pOperButtonsEx_[OPER_BTN_TOOL_ATCDOOR]->IsWindowVisible() ) { pOperButtonsEx_[OPER_BTN_TOOL_ATCDOOR]->ShowWindow( SW_HIDE ); }
// 			if( pOperButtonsEx_[OPER_BTN_TOOL_RETURN]->IsWindowVisible() ) { pOperButtonsEx_[OPER_BTN_TOOL_RETURN]->ShowWindow( SW_HIDE ); }
// 			if( pOperButtonsEx_[OPER_BTN_TOOL_SETUP]->IsWindowVisible() ) { pOperButtonsEx_[OPER_BTN_TOOL_SETUP]->ShowWindow( SW_HIDE ); }
// 		}
// 		//////////////////////////////////////////////////////////////////////////
// 
// #else // HAS_MACHINE 
// 
// 	for( int i = 0; i<OPER_BTN_NUM; i++ )
// 	{
// 		btn_ena[i] = 1;
// 		btn_blk[i] = 0;
// 		btn_sel[i] = 0;
// 
// 		//////////////////////////////////////////////////////////////////////////
// 		// open 버튼 
// 		btn_sel[OPER_BTN_OPEN] = ( pa::PNCFileMgr->GetCurrentWorkNCFileIndex() != -1 ) ? 1 : 0;
// 	}
// 
// #endif // HAS_MACHINE
// 
// 	//////////////////////////////////////////////////////////////////////////
// 	// 2017.06.19
// 	// - DM200-5A 모델이고, 
// 	// - Autoloader를 사용할 경우, NCFile Up/Down 버튼을 Disable 시킨다 
// 	if ((pa::PAutoLoader && pa::PAutoLoader->IsUsingAutoLoader() == TRUE ) &&
// 		(pa::MODEL_INFO.GetAutoLoaderType() == pa::SModelInfo2::AL_TYPE_DISK))
// 	{
// 		btn_ena[OPER_BTN_NCFILE_UP]		= 0;
// 		btn_ena[OPER_BTN_NCIFLE_DOWN]	= 0;
// 
// 		pOperButtonsEx_[OPER_BTN_NCFILE_UP]->ShowWindow( SW_HIDE );
// 		pOperButtonsEx_[OPER_BTN_NCIFLE_DOWN]->ShowWindow( SW_HIDE );
// 
// 		pOperButtonsEx_[OPER_BTN_RESCAN_CASSETTE]->ShowWindow( SW_SHOW );
// 		pOperButtonsEx_[OPER_BTN_RETURN_ITEMS]->ShowWindow( SW_SHOW );
// 
// 		btn_ena[OPER_BTN_RESCAN_CASSETTE] = ( bOriginComplete && ( hRunMode == pa::RUNMODE_STOP ) ) ? 1 : 0;
// 		btn_ena[OPER_BTN_RETURN_ITEMS] = ( bOriginComplete && ( hRunMode == pa::RUNMODE_STOP ) ) ? 1 : 0;
// 	} 
// 	else
// 	{
// 		btn_ena[OPER_BTN_RESCAN_CASSETTE] = 0;
// 		btn_ena[OPER_BTN_RETURN_ITEMS] = 0;
// 
// 		pOperButtonsEx_[OPER_BTN_NCFILE_UP]->ShowWindow( SW_SHOW );
// 		pOperButtonsEx_[OPER_BTN_NCIFLE_DOWN]->ShowWindow( SW_SHOW );
// 		
// 		pOperButtonsEx_[OPER_BTN_RESCAN_CASSETTE]->ShowWindow( SW_HIDE );
// 		pOperButtonsEx_[OPER_BTN_RETURN_ITEMS]->ShowWindow( SW_HIDE );
// 	}
// 	//////////////////////////////////////////////////////////////////////////
// 
// 	//////////////////////////////////////////////////////////////////////////
// 	for( int i = 0; i<OPER_BTN_NUM; i++ )
// 	{
// 		if( PREV_BTN_ENA[i] != btn_ena[i] ) {
// 			PREV_BTN_ENA[i] = btn_ena[i];
// 			pOperButtonsEx_[i]->SetEnable( btn_ena[i] );
// 		}
// 		if( PREV_BTN_BLK[i] != btn_blk[i] ) {
// 			PREV_BTN_BLK[i] = btn_blk[i];
// 			pOperButtonsEx_[i]->SetBlink( btn_blk[i] );
// 		}
// 		if( PREV_BTN_SEL[i] != btn_sel[i] ) {
// 			PREV_BTN_SEL[i] = btn_sel[i];
// 			pOperButtonsEx_[i]->SetSelect( btn_sel[i] );
// 		}
// 	}
// }

void CEPncUIDlg2::updateButtonState()
{
	static BOOL PrevToolError = TRUE;
	static int PREV_BTN_ENA[OPER_BTN_NUM+1] = { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,  -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,  -1, -1 };	// enable
	static int PREV_BTN_BLK[OPER_BTN_NUM+1] = { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,  -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,  -1, -1 };	// blink
	static int PREV_BTN_SEL[OPER_BTN_NUM+1] = { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,  -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,  -1, -1 };	// select
	int btn_ena[OPER_BTN_NUM+1] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  0, 0 };
	int btn_blk[OPER_BTN_NUM+1] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  0, 0 };
	int btn_sel[OPER_BTN_NUM+1] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  0, 0 };

	pa::EN_RUNMODE	hRunMode = pa::PPAStatus->GetThreadState()->hRunMode;
	BOOL	bOriginComplete = pa::PPAStatus->GetThreadState()->bIsOriginComplete_;
	BOOL	bIsReady = (pa::PPAStatus->GetPAStatus()->nRunStatus == pa::PA_RUN_STATUS_IDLE );
	BOOL	bIsSpindleRun = (pa::PPAStatus->GetPAStatus()->nSpindleRun != 0);
	int		nIndex = 0;

	isToolError_ = pa::PTool->IsToolError(pa::PUIToolPocketAutoTeaching->GetToolNum());

#ifdef _HAS_MACHINE_

	//////////////////////////////////////////////////////////////////////////
	// EMO 버튼 
	btn_ena[OPER_BTN_EMO] = 1;
	btn_blk[OPER_BTN_EMO] = ( hRunMode == pa::RUNMODE_ERROR ) ? 1 : 0; 
	btn_sel[OPER_BTN_EMO] = 0;
	nIndex++;

	//////////////////////////////////////////////////////////////////////////
	// setup 버튼 
	btn_ena[OPER_BTN_SETUP] = ( hRunMode == pa::RUNMODE_STOP || hRunMode == pa::RUNMODE_ERROR ) ? 1 : 0;
	btn_blk[OPER_BTN_SETUP] = 0;
	btn_sel[OPER_BTN_SETUP] = 0;
	nIndex++;

	// File List View is open.
	if ( pOperButtonsEx_[OPER_BTN_COLLAPSE]->IsWindowVisible() ) 
	{
		pOperButtonsEx_[OPER_BTN_START]->ShowWindow( SW_HIDE );
		pOperButtonsEx_[OPER_BTN_PAUSE]->ShowWindow( SW_HIDE );
		pOperButtonsEx_[OPER_BTN_STOP]->ShowWindow( SW_HIDE );

		pOperButtonsEx_[OPER_BTN_OPEN]->ShowWindow( SW_HIDE );

		pOperButtonsEx_[OPER_BTN_TOOL]->ShowWindow( SW_HIDE );
		pOperButtonsEx_[OPER_BTN_TOOL_ERROR]->ShowWindow( SW_HIDE );
		pOperButtonsEx_[OPER_BTN_TOOL_SETUP]->ShowWindow( SW_HIDE );
		pOperButtonsEx_[OPER_BTN_TOOL_RETURN]->ShowWindow( SW_HIDE );
		pOperButtonsEx_[OPER_BTN_TOOL_ATCDOOR]->ShowWindow( SW_HIDE );
		pOperButtonsEx_[OPER_BTN_TOOL_COLLET]->ShowWindow( SW_HIDE );

		pOperButtonsEx_[OPER_BTN_READY_POS]->ShowWindow( SW_HIDE );
		pOperButtonsEx_[OPER_BTN_BLOCK]->ShowWindow( SW_HIDE );

		for (int i = OPER_BTN_MANUAL_1; i < OPER_BTN_MANUAL_1 + nNumManualButton_; i++) 
		{
			if( pOperButtonsEx_[i]->IsWindowVisible() ) { pOperButtonsEx_[i]->ShowWindow( SW_HIDE ); }
		}

		((CStatic*)GetDlgItem(IDC_STATIC_PROGRESS_PERCENT))->ShowWindow( SW_HIDE );

		return;
	} 
	else 
	{
		if (bReadyPosButtonPressed_ == FALSE)
		{
			pOperButtonsEx_[OPER_BTN_OPEN]->ShowWindow( SW_SHOW );
			if (isToolError_ == TRUE)
			{
				pOperButtonsEx_[OPER_BTN_TOOL]->ShowWindow( SW_HIDE );
				pOperButtonsEx_[OPER_BTN_TOOL_ERROR]->ShowWindow( SW_SHOW );
			}

			else
			{
				pOperButtonsEx_[OPER_BTN_TOOL]->ShowWindow( SW_SHOW );
				pOperButtonsEx_[OPER_BTN_TOOL_ERROR]->ShowWindow( SW_HIDE );
			}
		}
		else 
		{
			pOperButtonsEx_[OPER_BTN_OPEN]->ShowWindow( SW_HIDE );
			pOperButtonsEx_[OPER_BTN_TOOL]->ShowWindow( SW_HIDE );
			pOperButtonsEx_[OPER_BTN_TOOL_ERROR]->ShowWindow( SW_HIDE );
		}

		((CStatic*)GetDlgItem(IDC_STATIC_PROGRESS_PERCENT))->ShowWindow( SW_SHOW );
	}

	//////////////////////////////////////////////////////////////////////////
	// 
	if ( !pOperButtonsEx_[OPER_BTN_COLLAPSE]->IsWindowVisible() ) 
	{
		pOperButtonsEx_[OPER_BTN_STOP]->ShowWindow(SW_SHOW);
		if( hRunMode == pa::RUNMODE_STOP || hRunMode == pa::RUNMODE_PAUSE || hRunMode == pa::RUNMODE_ERROR ) 
		{
			pOperButtonsEx_[OPER_BTN_START]->ShowWindow( SW_SHOW );
			pOperButtonsEx_[OPER_BTN_PAUSE]->ShowWindow( SW_HIDE );
		} 
		else 
		{
			pOperButtonsEx_[OPER_BTN_PAUSE]->ShowWindow( SW_SHOW );
			pOperButtonsEx_[OPER_BTN_START]->ShowWindow( SW_HIDE );
		}
	}
	//////////////////////////////////////////////////////////////////////////

	//////////////////////////////////////////////////////////////////////////
	// start 버튼:  
	btn_ena[OPER_BTN_START] = ( bOriginComplete && ( hRunMode == pa::RUNMODE_STOP || hRunMode == pa::RUNMODE_PAUSE ) ) ? 1 : 0;
	btn_blk[OPER_BTN_START] = ( hRunMode == pa::RUNMODE_PAUSE ) ? 1 : 0;
	btn_sel[OPER_BTN_START] = 0;
	nIndex++; 

	//////////////////////////////////////////////////////////////////////////
	// pause 버튼 
	btn_ena[OPER_BTN_PAUSE] = ( bOriginComplete && ( /*hRunMode == pa::RUNMODE_TORUN ||*/ hRunMode == pa::RUNMODE_RUN ) ) ? 1 : 0;		
	btn_blk[OPER_BTN_PAUSE] = ( /*hRunMode == pa::RUNMODE_TORUN ||*/ hRunMode == pa::RUNMODE_RUN ) ? 1 : 0; 
	btn_sel[OPER_BTN_PAUSE] = 0;
	nIndex++; 

	//////////////////////////////////////////////////////////////////////////
	// stop 버튼 
	btn_ena[OPER_BTN_STOP] = ( bOriginComplete && ( hRunMode == pa::RUNMODE_TORUN || hRunMode == pa::RUNMODE_RUN || hRunMode == pa::RUNMODE_PAUSE ) ) ? 1 : 0;
	//	btn_blk[nIndex] = 0;
	btn_blk[OPER_BTN_STOP] = ( hRunMode == pa::RUNMODE_TORUN ) ? 1 : 0;
	btn_sel[OPER_BTN_STOP] = 0;
	nIndex++;

	//////////////////////////////////////////////////////////////////////////
	// open 버튼 
	btn_ena[OPER_BTN_OPEN] = ( bOriginComplete && hRunMode == pa::RUNMODE_STOP ) ? 1 : 0;
	btn_blk[OPER_BTN_OPEN] = 0;
	btn_sel[OPER_BTN_OPEN] = ( pa::PNCFileMgr->GetCurrentWorkNCFileIndex() != -1 ) ? 1 : 0;
	nIndex++; 

	// ready-pos 버튼 OPER_BTN_READY_POS
	if( bToolButtonPressed_ ) 
	{
		bReadyPosButtonPressed_ = FALSE;
		if( pOperButtonsEx_[OPER_BTN_READY_POS]->IsWindowVisible() == TRUE ) { pOperButtonsEx_[OPER_BTN_READY_POS]->ShowWindow( SW_HIDE ); }

		for (int i = OPER_BTN_MANUAL_1; i < OPER_BTN_MANUAL_1 + nNumManualButton_; i++)
		{
			if (pOperButtonsEx_[i]->IsWindowVisible()) { pOperButtonsEx_[i]->ShowWindow(SW_HIDE); }
		}

		// show Open button
		if( !pOperButtonsEx_[OPER_BTN_OPEN]->IsWindowVisible() ) { pOperButtonsEx_[OPER_BTN_OPEN]->ShowWindow( SW_SHOW ); }
	} 
	else 
	{
		if( pOperButtonsEx_[OPER_BTN_READY_POS]->IsWindowVisible() == FALSE ) { pOperButtonsEx_[OPER_BTN_READY_POS]->ShowWindow( SW_SHOW ); }
	}


	btn_ena[OPER_BTN_READY_POS] = ( bOriginComplete && bIsReady && ( hRunMode == pa::RUNMODE_STOP ) );
	btn_blk[OPER_BTN_READY_POS] = 0;
	btn_sel[OPER_BTN_READY_POS] = ( bReadyPosButtonPressed_ == TRUE ) ? 1 : 0;
	nIndex++;

	//////////////////////////////////////////////////////////////////////////
	// Ready position #1,2 buttons 
	if( bReadyPosButtonPressed_ ) 
	{
		if( pOperButtonsEx_[OPER_BTN_OPEN]->IsWindowVisible() ) { pOperButtonsEx_[OPER_BTN_OPEN]->ShowWindow( SW_HIDE ); }
		if( pOperButtonsEx_[OPER_BTN_TOOL]->IsWindowVisible() ) { pOperButtonsEx_[OPER_BTN_TOOL]->ShowWindow( SW_HIDE ); }
		if( pOperButtonsEx_[OPER_BTN_BLOCK]->IsWindowVisible() ) { pOperButtonsEx_[OPER_BTN_BLOCK]->ShowWindow( SW_HIDE ); }
		for (int i = OPER_BTN_MANUAL_1; i < OPER_BTN_MANUAL_1 + nNumManualButton_; i++)
		{
			if (!pOperButtonsEx_[i]->IsWindowVisible()) { pOperButtonsEx_[i]->ShowWindow(SW_SHOW); }
		}

		for (int i = OPER_BTN_MANUAL_1; i < OPER_BTN_MANUAL_1 + nNumManualButton_; i++) 
		{ 
			btn_ena[i] = ( bOriginComplete && bIsReady && hRunMode == pa::RUNMODE_STOP ) ? 1 : 0;
		}
		for (int i = OPER_BTN_MANUAL_1; i < OPER_BTN_MANUAL_1 + nNumManualButton_; i++)
		{
			btn_blk[i] = 0;
			btn_sel[i] = 0;
		}

		//////////////////////////////////////////////////////////////////////////
		// Position #1 OPER_BTN_READY_POS1
		nIndex++;
		//////////////////////////////////////////////////////////////////////////
		// Position #2 OPER_BTN_READY_POS2
		nIndex++;
		//////////////////////////////////////////////////////////////////////////
		// Position #3 OPER_BTN_READY_POS3
		nIndex++;
		//////////////////////////////////////////////////////////////////////////
		// Position #4 OPER_BTN_READY_POS4
		nIndex++;
	}
	else 
	{
		for (int i = OPER_BTN_MANUAL_1; i < OPER_BTN_MANUAL_1 + nNumManualButton_; i++) 
		{
			if( pOperButtonsEx_[i]->IsWindowVisible() ) { pOperButtonsEx_[i]->ShowWindow( SW_HIDE ); }
		}

		if( !pOperButtonsEx_[OPER_BTN_OPEN]->IsWindowVisible() ) { pOperButtonsEx_[OPER_BTN_OPEN]->ShowWindow( SW_SHOW ); }
		if (!isToolError_) {
			if( !pOperButtonsEx_[OPER_BTN_TOOL]->IsWindowVisible() ) { pOperButtonsEx_[OPER_BTN_TOOL]->ShowWindow( SW_SHOW ); }
		} else {
			if( !pOperButtonsEx_[OPER_BTN_TOOL_ERROR]->IsWindowVisible() ) { pOperButtonsEx_[OPER_BTN_TOOL_ERROR]->ShowWindow( SW_SHOW ); }
		}
	}
	//////////////////////////////////////////////////////////////////////////

	//////////////////////////////////////////////////////////////////////////
	// tool 버튼 
	btn_ena[OPER_BTN_TOOL] = ( bOriginComplete && hRunMode == pa::RUNMODE_STOP ) ? 1 : 0;
	btn_blk[OPER_BTN_TOOL] = 0;
	btn_sel[OPER_BTN_TOOL] = ( bToolButtonPressed_ == TRUE ) ? 1 : 0;
	nIndex++;

	//////////////////////////////////////////////////////////////////////////
	// tool Error 버튼
	btn_ena[OPER_BTN_TOOL_ERROR] = ( bOriginComplete && hRunMode == pa::RUNMODE_STOP ) ? 1 : 0;
	btn_blk[OPER_BTN_TOOL_ERROR] = 0;
	btn_sel[OPER_BTN_TOOL_ERROR] = ( bToolButtonPressed_ == TRUE ) ? 1 : 0;
	nIndex++;

	//////////////////////////////////////////////////////////////////////////
	// block 버튼 
	if( bToolButtonPressed_ || bReadyPosButtonPressed_ ) {
		if( pOperButtonsEx_[OPER_BTN_BLOCK]->IsWindowVisible() == TRUE ) { pOperButtonsEx_[OPER_BTN_BLOCK]->ShowWindow( SW_HIDE ); }
	} else {
		if( pOperButtonsEx_[OPER_BTN_BLOCK]->IsWindowVisible() == FALSE && !pOperButtonsEx_[OPER_BTN_COLLAPSE]->IsWindowVisible() ) { pOperButtonsEx_[OPER_BTN_BLOCK]->ShowWindow( SW_SHOW ); }
	}
	//btn_ena[nIndex] = ( bOriginComplete && bIsReady && pa::PAutoLoader->IsUsingAutoLoader() && hRunMode == pa::RUNMODE_STOP ) ? 1 : 0;
	btn_blk[OPER_BTN_BLOCK] = 0;
	btn_sel[OPER_BTN_BLOCK] = 0;

	if (pa::MODEL_INFO.GetAutoLoaderType() == pa::SModelInfo2::AL_TYPE_NONE)
	{
		int nType = 0;	// 0:DRY, 1:WET
		switch( pa::MODEL_INFO.GetM28Type() )
		{
		case pa::SModelInfo2::M28_TYPE_DRY: nType = 0; break;
		case pa::SModelInfo2::M28_TYPE_WET: nType = 1; break;
		case pa::SModelInfo2::M28_TYPE_SELECT: 
			if( pa::PSWConfig->GetConfigData()->nSelectM28Operation == 0 ) nType = 1;
			else nType = 0;
			break;
		}

		if( nType == 0 ) {
			// DRY 
			btn_ena[OPER_BTN_BLOCK] = ( bOriginComplete && bIsReady && hRunMode == pa::RUNMODE_STOP ) ? 1 : 0;
			btn_sel[OPER_BTN_BLOCK] = ( pa::PPAStatus->GetPAStatus()->bOutput[pa::OUT20047_VacuumPumpOnSignal] != FALSE ) ? 1 : 0;
		} else {
			// WET
			btn_ena[OPER_BTN_BLOCK] = ( bOriginComplete && bIsReady && hRunMode == pa::RUNMODE_STOP ) ? 1 : 0;
			btn_sel[OPER_BTN_BLOCK] = ( pa::PPAStatus->GetPAStatus()->bOutput[pa::OUT20048_WaterPumpOnSignal] != FALSE ) ? 1 : 0;
		}
	}
	else
	{
		// BLOCK or DISK
		btn_ena[OPER_BTN_BLOCK] = (bOriginComplete && bIsReady && hRunMode==pa::RUNMODE_STOP) ? 1 : 0;
		btn_sel[OPER_BTN_BLOCK] = (pa::PPAStatus->GetPAStatus()->bOutput[pa::OUT20053_AB_Gripper_Ungrip]==FALSE) ? 0 : 1;
	}
	nIndex++;

	//////////////////////////////////////////////////////////////////////////
	// file add 버튼 
	btn_ena[OPER_BTN_NCFILE_ADD] = ( bOriginComplete ) ? 1 : 0;
	btn_blk[OPER_BTN_NCFILE_ADD] = 0;
	btn_sel[OPER_BTN_NCFILE_ADD] = 0;
	nIndex++;

	//////////////////////////////////////////////////////////////////////////
	// file delete 버튼 
	btn_ena[OPER_BTN_NCFILE_DELETE] = ( bOriginComplete ) ? 1 : 0;
	btn_blk[OPER_BTN_NCFILE_DELETE] = 0;
	btn_sel[OPER_BTN_NCFILE_DELETE] = 0; 
	nIndex++;

	//////////////////////////////////////////////////////////////////////////
	// file up 버튼 
	btn_ena[OPER_BTN_NCFILE_UP] = ( bOriginComplete ) ? 1 : 0;
	btn_blk[OPER_BTN_NCFILE_UP] = 0;
	btn_sel[OPER_BTN_NCFILE_UP] = 0;
	nIndex++;

	//////////////////////////////////////////////////////////////////////////
	// file down 버튼 
	btn_ena[OPER_BTN_NCIFLE_DOWN] = ( bOriginComplete ) ? 1 : 0;
	btn_blk[OPER_BTN_NCIFLE_DOWN] = 0;
	btn_sel[OPER_BTN_NCIFLE_DOWN] = 0;
	nIndex++;

	// 
	for( int i = OPER_BTN_TOOL_COLLET; i<OPER_BTN_NUM - (6-nNumManualButton_); i++ )
	{
		btn_ena[i] = 1;
		btn_blk[i] = 0;
		btn_sel[i] = 0;
	}

	//////////////////////////////////////////////////////////////////////////
	// Tool - Collet 
	if( bToolButtonPressed_ ) 
	{
		if( !pOperButtonsEx_[OPER_BTN_TOOL_COLLET]->IsWindowVisible() ) { pOperButtonsEx_[OPER_BTN_TOOL_COLLET]->ShowWindow( SW_SHOW ); }
		if( !pOperButtonsEx_[OPER_BTN_TOOL_ATCDOOR]->IsWindowVisible() ) { pOperButtonsEx_[OPER_BTN_TOOL_ATCDOOR]->ShowWindow( SW_SHOW ); }
		if( !pOperButtonsEx_[OPER_BTN_TOOL_RETURN]->IsWindowVisible() ) { pOperButtonsEx_[OPER_BTN_TOOL_RETURN]->ShowWindow( SW_SHOW ); }
		if( !pOperButtonsEx_[OPER_BTN_TOOL_SETUP]->IsWindowVisible() ) { pOperButtonsEx_[OPER_BTN_TOOL_SETUP]->ShowWindow( SW_SHOW ); }
		//////////////////////////////////////////////////////////////////////////
		// Tool -> Collet 
		btn_ena[OPER_BTN_TOOL_COLLET] = ( bOriginComplete && bIsReady && !bIsSpindleRun && hRunMode == pa::RUNMODE_STOP ) ? 1 : 0;
		btn_sel[OPER_BTN_TOOL_COLLET] = (pa::PPAStatus->GetPAStatus()->bOutput[pa::OUT20040_ToolClamp] != FALSE ) ? 0 : 1;
		btn_blk[OPER_BTN_TOOL_COLLET] = 0;
		nIndex++;

		//////////////////////////////////////////////////////////////////////////
		// Tool -> ATC-Door
		if (pa::MODEL_INFO.IsUsingATCDoor())
		{
			btn_ena[OPER_BTN_TOOL_ATCDOOR] = ( bOriginComplete && bIsReady && hRunMode == pa::RUNMODE_STOP ) ? 1 : 0;
			btn_sel[OPER_BTN_TOOL_ATCDOOR] = ( pa::PPAStatus->GetPAStatus()->bInput[pa::IN20013_AtcDoorOpenCheck_] == TRUE ) ? 1 : 0;
			btn_blk[OPER_BTN_TOOL_ATCDOOR] = 0;
		}
		else
		{
			btn_ena[OPER_BTN_TOOL_ATCDOOR] = 0;
			btn_sel[OPER_BTN_TOOL_ATCDOOR] = 0; 
			btn_blk[OPER_BTN_TOOL_ATCDOOR] = 0;
		}
		nIndex++;

		//////////////////////////////////////////////////////////////////////////
		// Tool -> Return 
		int tool_no = pa::PPAStatus->GetPAStatus()->nCurrentToolNo; 
		btn_ena[OPER_BTN_TOOL_RETURN] = ( bOriginComplete && bIsReady && !bIsSpindleRun && hRunMode == pa::RUNMODE_STOP && tool_no != 0 ) ? 1 : 0;
		btn_sel[OPER_BTN_TOOL_RETURN] = 0; 
		btn_blk[OPER_BTN_TOOL_RETURN] = 0;
		nIndex++;

		//////////////////////////////////////////////////////////////////////////
		// Tool -> Setup
		btn_ena[OPER_BTN_TOOL_SETUP] = ( bOriginComplete && (hRunMode == pa::RUNMODE_STOP || hRunMode == pa::RUNMODE_ERROR) ) ? 1 : 0;
		btn_sel[OPER_BTN_TOOL_SETUP] = 0; 
		btn_blk[OPER_BTN_TOOL_SETUP] = 0;
		nIndex++;
	}
	else 
	{
		if( pOperButtonsEx_[OPER_BTN_TOOL_COLLET]->IsWindowVisible() ) { pOperButtonsEx_[OPER_BTN_TOOL_COLLET]->ShowWindow( SW_HIDE ); }
		if( pOperButtonsEx_[OPER_BTN_TOOL_ATCDOOR]->IsWindowVisible() ) { pOperButtonsEx_[OPER_BTN_TOOL_ATCDOOR]->ShowWindow( SW_HIDE ); }
		if( pOperButtonsEx_[OPER_BTN_TOOL_RETURN]->IsWindowVisible() ) { pOperButtonsEx_[OPER_BTN_TOOL_RETURN]->ShowWindow( SW_HIDE ); }
		if( pOperButtonsEx_[OPER_BTN_TOOL_SETUP]->IsWindowVisible() ) { pOperButtonsEx_[OPER_BTN_TOOL_SETUP]->ShowWindow( SW_HIDE ); }
	}
	//////////////////////////////////////////////////////////////////////////

#else // HAS_MACHINE 

	for( int i = 0; i<OPER_BTN_NUM; i++ )
	{
		btn_ena[i] = 1;
		btn_blk[i] = 0;
		btn_sel[i] = 0;

		//////////////////////////////////////////////////////////////////////////
		// open 버튼 
		btn_sel[OPER_BTN_OPEN] = ( pa::PNCFileMgr->GetCurrentWorkNCFileIndex() != -1 ) ? 1 : 0;
	}

#endif // HAS_MACHINE

	//////////////////////////////////////////////////////////////////////////
	// 2017.06.19
	// - DM200-5A 모델이고, 
	// - Autoloader를 사용할 경우, NCFile Up/Down 버튼을 Disable 시킨다 
	if ((pa::PAutoLoader && pa::PAutoLoader->IsUsingAutoLoader() == TRUE ) &&
		(pa::MODEL_INFO.GetAutoLoaderType() == pa::SModelInfo2::AL_TYPE_DISK))
	{
		btn_ena[OPER_BTN_NCFILE_UP]		= 0;
		btn_ena[OPER_BTN_NCIFLE_DOWN]	= 0;

		pOperButtonsEx_[OPER_BTN_NCFILE_UP]->ShowWindow( SW_HIDE );
		pOperButtonsEx_[OPER_BTN_NCIFLE_DOWN]->ShowWindow( SW_HIDE );

		pOperButtonsEx_[OPER_BTN_RESCAN_CASSETTE]->ShowWindow( SW_SHOW );
		pOperButtonsEx_[OPER_BTN_RETURN_ITEMS]->ShowWindow( SW_SHOW );

		btn_ena[OPER_BTN_RESCAN_CASSETTE] = ( bOriginComplete && ( hRunMode == pa::RUNMODE_STOP ) ) ? 1 : 0;
		btn_ena[OPER_BTN_RETURN_ITEMS] = ( bOriginComplete && ( hRunMode == pa::RUNMODE_STOP ) ) ? 1 : 0;
	} 
	else
	{
		btn_ena[OPER_BTN_RESCAN_CASSETTE] = 0;
		btn_ena[OPER_BTN_RETURN_ITEMS] = 0;

		pOperButtonsEx_[OPER_BTN_NCFILE_UP]->ShowWindow( SW_SHOW );
		pOperButtonsEx_[OPER_BTN_NCIFLE_DOWN]->ShowWindow( SW_SHOW );

		pOperButtonsEx_[OPER_BTN_RESCAN_CASSETTE]->ShowWindow( SW_HIDE );
		pOperButtonsEx_[OPER_BTN_RETURN_ITEMS]->ShowWindow( SW_HIDE );
	}
	//////////////////////////////////////////////////////////////////////////

	//////////////////////////////////////////////////////////////////////////
	// PA Controller와 연결 끊기면 모든 버튼 disable
	// 그렇지 않으면, 현재 상태 표시  
#ifdef _USE_PA_
	// 2023.04.05
// 	if( pa::PPAStatus->GetThreadState()->nIsConnectedPAController == 0 ) 
// 	{
// 		for( int i = 0; i<OPER_BTN_NUM - (6-nNumManualButton_); i++ )
// 		{
// 			pOperButtonsEx_[i]->SetEnable(FALSE);
// 			pOperButtonsEx_[i]->SetBlink(btn_blk[i]);
// 			pOperButtonsEx_[i]->SetSelect(btn_sel[i]);
// 		}
// 	}
// 	else 
// 	{
		for( int i = 0; i<OPER_BTN_NUM - (6-nNumManualButton_); i++ )
		{
			pOperButtonsEx_[i]->SetEnable(btn_ena[i]);
			pOperButtonsEx_[i]->SetBlink(btn_blk[i]);
			pOperButtonsEx_[i]->SetSelect(btn_sel[i]);
		}
// 	}
#else 
	for( int i = 0; i<OPER_BTN_NUM - (6-nNumManualButton_); i++ )
	{
		pOperButtonsEx_[i]->SetEnable(btn_ena[i]);
		pOperButtonsEx_[i]->SetBlink(btn_blk[i]);
		pOperButtonsEx_[i]->SetSelect(btn_sel[i]);
	}
#endif 
	//////////////////////////////////////////////////////////////////////////
}

//////////////////////////////////////////////////////////////////////////
// 1.RunMode가 변경되었을 때. 
void CEPncUIDlg2::updateNCFileListBox()
{
	static pa::EN_RUNMODE PREV_RUNMODE = pa::RUNMODE_NUM;
	pa::EN_RUNMODE currRunMode = pa::PPAStatus->GetRunMode();

	if( PREV_RUNMODE != currRunMode )
	{
		PREV_RUNMODE = currRunMode;

		pNCFileListBoxEx_->UpdateFileList();
	}
}

// 현재 잡고 있는 툴 정보를 화면에 표시 
// 툴 번호 |시|분|초|
// 사용율 
void CEPncUIDlg2::updateToolInfoDisp()
{
	static COLORREF		CLR_BACKGROUND = RGB(235, 234 ,239);
	static COLORREF		CLR_TEXT = RGB(82, 82, 82);
	static COLORREF		CLR_TEXT_RED = RGB(255, 64, 64);
	static int			PREV_TOOL_NO = -1;
	static int			PREV_TOOL_LENGHT_UPDATE_FLAG = -1;
	static int			PREV_TOOL_TIME[3] = { -1, -1, -1 };
	static double		PREV_USING_RATE = -1.0;

	hcutil::CCanvasCELayer* pLayer = pCanvasCE_->GetCanvasCELayerMgr()->Get(1);
	int			nBkMode= pLayer->SetBkMode( TRANSPARENT ); 
	COLORREF	clrOld = pLayer->SetTextColor( CLR_TEXT );
	CFont*		pOldFont = (CFont*)pLayer->SelectObject( &hFntStatus_ );

	CString strTemp;
	int		curr_tool_no = pa::PPAStatus->GetPAStatus()->nCurrentToolNo;
	int		curr_tool_lenght_update_flag = pa::PPAStatus->GetPAStatus()->nToolLengthUpdateFlag;
	DWORD	dwUsingTime = 0;

//	if( PREV_TOOL_NO != curr_tool_no || curr_tool_no != 0 ) 
	if( curr_tool_no != 0 )
	{
//		PREV_TOOL_NO = curr_tool_no;

		DWORD dwUsingTime = pa::PTool->GetToolData( curr_tool_no )->dwUsingTime;

		if( curr_tool_no != 0 )
		{
			// 툴을 잡고 있음 
			//////////////////////////////////////////////////////////////////////////
			// 툴 번호 
			// 2017.8.22. 툴 길이 보정이 안되었을 경우, 툴 번호를 붉은색으로 표시 한다 
			if( PREV_TOOL_NO != curr_tool_no ||
				PREV_TOOL_LENGHT_UPDATE_FLAG != curr_tool_lenght_update_flag ) {
				PREV_TOOL_NO = curr_tool_no;
				PREV_TOOL_LENGHT_UPDATE_FLAG = curr_tool_lenght_update_flag;

				if( PREV_TOOL_LENGHT_UPDATE_FLAG == 0 ) {
					pLayer->SetTextColor( CLR_TEXT_RED );
				} else {
					pLayer->SetTextColor( CLR_TEXT );
				}

				strTemp.Format( _T("No.%d"), PREV_TOOL_NO );
				pLayer->FillSolidRect( &rcStatusArea_[STATUS_TOOL_INFO1], CLR_BACKGROUND );
				pLayer->DrawText( strTemp, rcStatusArea_[STATUS_TOOL_INFO1], DT_LEFT );
				InvalidateRect( &rcStatusArea_[STATUS_TOOL_INFO1], FALSE );

				pLayer->SetTextColor( CLR_TEXT );
			}
			// 사용 시간 
			DWORD dwUsingTime = pa::PTool->GetToolData( PREV_TOOL_NO )->dwUsingTime;
			CTimeSpan tms( dwUsingTime );
			int ttm[3] = { tms.GetHours(), tms.GetMinutes(), tms.GetSeconds() };

			for( int i = 0; i<3; i++ ) {
				if( PREV_TOOL_TIME[i] != ttm[i] ) {
					PREV_TOOL_TIME[i] = ttm[i];
					strTemp.Format( _T("%02d"), PREV_TOOL_TIME[i] );
					if( i != 0 ) {
						strTemp = CString(_T(":")) + strTemp;
					}
					pLayer->FillSolidRect( &rcStatusArea_[STATUS_TOOL_INFO2_1+i], CLR_BACKGROUND );
					pLayer->DrawText( strTemp, &rcStatusArea_[STATUS_TOOL_INFO2_1+i], (i==0) ? DT_RIGHT:DT_LEFT );
					InvalidateRect( rcStatusArea_[STATUS_TOOL_INFO2_1+i], FALSE );
				}
			}

			// 사용율 
			double fUsingRate = pa::PTool->GetToolData( PREV_TOOL_NO )->fUsingRate;
			
			if( fabs(PREV_USING_RATE - fUsingRate) > 0.1 ) {
				PREV_USING_RATE = fUsingRate;
				strTemp.Format( _T("[%.1f%%]"), PREV_USING_RATE );
				pLayer->FillSolidRect( &rcStatusArea_[STATUS_TOOL_INFO3], CLR_BACKGROUND );
				pLayer->DrawText( strTemp, &rcStatusArea_[STATUS_TOOL_INFO3], DT_LEFT );
				InvalidateRect( &rcStatusArea_[STATUS_TOOL_INFO3], FALSE );
			}
		}
		else 
		{
			if( PREV_TOOL_NO != -1 ) {
				PREV_TOOL_NO = -1;
				// 툴을 잡고있지 않음 
				PREV_TOOL_TIME[0] = PREV_TOOL_TIME[1] = PREV_TOOL_TIME[2] = -1;
				PREV_USING_RATE = -1.0;
				pLayer->FillSolidRect( &rcStatusArea_[STATUS_TOOL_INFO1], CLR_BACKGROUND );		// 툴 번호 
				pLayer->FillSolidRect( &rcStatusArea_[STATUS_TOOL_INFO2_1], CLR_BACKGROUND );	// H
				pLayer->FillSolidRect( &rcStatusArea_[STATUS_TOOL_INFO2_2], CLR_BACKGROUND );	// M
				pLayer->FillSolidRect( &rcStatusArea_[STATUS_TOOL_INFO2_3], CLR_BACKGROUND );	// S
				pLayer->FillSolidRect( &rcStatusArea_[STATUS_TOOL_INFO3], CLR_BACKGROUND );		// Rate
				InvalidateRect( &rcStatusArea_[STATUS_TOOL_INFO1], FALSE );
				InvalidateRect( &rcStatusArea_[STATUS_TOOL_INFO2_1], FALSE );
				InvalidateRect( &rcStatusArea_[STATUS_TOOL_INFO2_2], FALSE );
				InvalidateRect( &rcStatusArea_[STATUS_TOOL_INFO2_3], FALSE );
				InvalidateRect( &rcStatusArea_[STATUS_TOOL_INFO3], FALSE );
			}
		}
	}
	else 
	{
		if( PREV_TOOL_NO != -1 ) {
			PREV_TOOL_NO = -1;
			// 툴을 잡고있지 않음 
			PREV_TOOL_TIME[0] = PREV_TOOL_TIME[1] = PREV_TOOL_TIME[2] = -1;
			PREV_USING_RATE = -1.0;
			pLayer->FillSolidRect( &rcStatusArea_[STATUS_TOOL_INFO1], CLR_BACKGROUND );		// 툴 번호 
			pLayer->FillSolidRect( &rcStatusArea_[STATUS_TOOL_INFO2_1], CLR_BACKGROUND );	// H
			pLayer->FillSolidRect( &rcStatusArea_[STATUS_TOOL_INFO2_2], CLR_BACKGROUND );	// M
			pLayer->FillSolidRect( &rcStatusArea_[STATUS_TOOL_INFO2_3], CLR_BACKGROUND );	// S
			pLayer->FillSolidRect( &rcStatusArea_[STATUS_TOOL_INFO3], CLR_BACKGROUND );		// Rate
			InvalidateRect( &rcStatusArea_[STATUS_TOOL_INFO1], FALSE );
			InvalidateRect( &rcStatusArea_[STATUS_TOOL_INFO2_1], FALSE );
			InvalidateRect( &rcStatusArea_[STATUS_TOOL_INFO2_2], FALSE );
			InvalidateRect( &rcStatusArea_[STATUS_TOOL_INFO2_3], FALSE );
			InvalidateRect( &rcStatusArea_[STATUS_TOOL_INFO3], FALSE );
		}
	}

	pLayer->SetBkMode( nBkMode );
	pLayer->SetTextColor( clrOld );
	pLayer->SelectObject( pOldFont );
}

// 스핀들 정보를 화면에 표시 
void CEPncUIDlg2::updateSpindleInfoDisp()
{
	static COLORREF		CLR_BACKGROUND = RGB(235, 234, 239);
	static COLORREF		CLR_TEXT = RGB(82, 82, 82);
	static int			PREV_SPINDLE_RPM = -1;
	hcutil::CCanvasCELayer	*pLayer = pCanvasCE_->GetCanvasCELayerMgr()->Get(1);

	int			nBkMode	= pLayer->SetBkMode( TRANSPARENT );
	COLORREF	clrOld	= pLayer->SetTextColor( CLR_TEXT );
	CFont*		pOldFont= (CFont*)pLayer->SelectObject( &hFntStatus_ );

	int		curr_spindle_rpm = pa::PPAStatus->GetPAStatus()->nSpindleSpeedWithOverride;
	CString strTemp;

	if( PREV_SPINDLE_RPM != curr_spindle_rpm ) 
	{
		PREV_SPINDLE_RPM = curr_spindle_rpm;
		pLayer->FillSolidRect( rcStatusArea_[STATUS_SPINDLE], CLR_BACKGROUND );
		strTemp.Format( _T("%d RPM"), curr_spindle_rpm );
		pLayer->DrawText( strTemp, &rcStatusArea_[STATUS_SPINDLE], DT_LEFT );
		InvalidateRect( rcStatusArea_[STATUS_SPINDLE] );
	}

	pLayer->SetBkMode( nBkMode );
	pLayer->SetTextColor( clrOld );
	pLayer->SelectObject( pOldFont );
}

// FeedRate 정보를 화면에 표시 
void CEPncUIDlg2::updateFeedRateInfoDisp()
{
	static COLORREF		CLR_BACKGROUND = RGB(235, 234, 239);
	static COLORREF		CLR_TEXT = RGB(82, 82, 82);
	static int			PREV_FEEDRATE = -1;
	hcutil::CCanvasCELayer	*pLayer = pCanvasCE_->GetCanvasCELayerMgr()->Get(1);

	int			nBkMode	= pLayer->SetBkMode( TRANSPARENT );
	COLORREF	clrOld	= pLayer->SetTextColor( CLR_TEXT );
	CFont*		pOldFont= (CFont*)pLayer->SelectObject( &hFntStatus_ );

	int		curr_feedrate = pa::PPAStatus->GetPAStatus()->nMotorFeedrate;
	CString	strTemp;

	if( PREV_FEEDRATE != curr_feedrate ) 
	{
		PREV_FEEDRATE = curr_feedrate;
		pLayer->FillSolidRect( rcStatusArea_[STATUS_FEEDRATE], CLR_BACKGROUND );
		strTemp.Format( _T("%d"), curr_feedrate );
		pLayer->DrawText( strTemp, &rcStatusArea_[STATUS_FEEDRATE], DT_LEFT );
		InvalidateRect( rcStatusArea_[STATUS_FEEDRATE] );
	}

	pLayer->SetBkMode( nBkMode );
	pLayer->SetTextColor( clrOld );
	pLayer->SelectObject( pOldFont );
}

// 가공 시간 정보를 화면에 표시 
void CEPncUIDlg2::updateMillingTimeDisp()
{
	static COLORREF		CLR_BACKGROUND = RGB(235, 234, 239);
	static COLORREF		CLR_TEXT = RGB(82, 82, 82);
	hcutil::CCanvasCELayer	*pLayer = pCanvasCE_->GetCanvasCELayerMgr()->Get(1);

	int			nBkMode	= pLayer->SetBkMode( TRANSPARENT );
	COLORREF	clrOld	= pLayer->SetTextColor( CLR_TEXT );
	CFont*		pOldFont= (CFont*)pLayer->SelectObject( &hFntStatus_ );

	static int PREV_MILLING_TIME[3] = { -1, -1, -1 };
	static int PREV_EXPECT_TIME[3] = { -1, -1, -1 };
	static int IS_FIRST_M = 1;
	static int IS_FIRST_R = 0;
	static int IS_DRAWED_R= 0;
	pa::EN_RUNMODE hRunMode = pa::PPAStatus->GetRunMode();
	CString strTemp;

	if( ( hRunMode==pa::RUNMODE_TORUN || hRunMode==pa::RUNMODE_RUN || 
		  hRunMode==pa::RUNMODE_TOSTOP || hRunMode==pa::RUNMODE_ERROR || hRunMode==pa::RUNMODE_PAUSE ) && 
		( pa::PPAStatus->GetThreadState()->bIsOpenNCFile == TRUE ) )
	{
		//////////////////////////////////////////////////////////////////////////
		// 작업 시간 
		DWORD		dwRunningTime = pa::PPAStatus->GetThreadState()->dwRunningTime;
		CTimeSpan	tms( dwRunningTime );
		int			milling_time[3] = { tms.GetHours(), tms.GetMinutes(), tms.GetSeconds() };

		for( int i = 0; i<3; i++ ) {
			if( PREV_MILLING_TIME[i] != milling_time[i] ) {
				PREV_MILLING_TIME[i] = milling_time[i];
				strTemp.Format( _T("%02d"), PREV_MILLING_TIME[i] );
				if( i != 0 ) { 
					strTemp = CString( _T(":") ) + strTemp;
				}
				pLayer->FillSolidRect( &rcStatusArea_[STATUS_MILLING_TIME_STATUS1_1+i], CLR_BACKGROUND );
				pLayer->DrawText( strTemp, &rcStatusArea_[STATUS_MILLING_TIME_STATUS1_1+i], (i==0) ? DT_RIGHT:DT_LEFT );
				InvalidateRect( &rcStatusArea_[STATUS_MILLING_TIME_STATUS1_1+i], FALSE );
			}
		}

		//////////////////////////////////////////////////////////////////////////
		// 예상 종료 시간 
		int		nTotalLine = pa::PPAStatus->GetThreadState()->hNCFileInfo.total_lines;
		int		nCurrLine  = pa::PPAStatus->GetThreadState()->nCurrentNCCodeStepNo;
		int		nExcpetTime= 0;
		int		nExcpetTime2= 0;
		int		n10Persent = (int)( nTotalLine * 0.10 );

		IS_FIRST_R = 1;

		nExcpetTime = findRemainingTime( nTotalLine, nCurrLine );
		pa::PPAStatus->GetThreadState()->dwRemainRunningTime = (DWORD)nExcpetTime;

#ifdef _SAVE_RUNTIME_UI_
		SAVE_RUNNING_TIME( FALSE, NULL, nCurrLine, (int)dwRunningTime, nExcpetTime, nExcpetTime2 );
#endif

// 		CString strDbg;
// 		strDbg.Format( _T("ExceptTime : %d\n"), nExcpetTime );
// 		TRACE( strDbg );

		//////////////////////////////////////////////////////////////////////////
		// 
		if( IS_FIRST_M == 1 ) 
		{
			pLayer->FillSolidRect( rcStatusArea_[STATUS_MILLING_TIME_STATUS1], CLR_BACKGROUND );
			pLayer->DrawText( _T("M"), rcStatusArea_[STATUS_MILLING_TIME_STATUS1], DT_LEFT );
			InvalidateRect( rcStatusArea_[STATUS_MILLING_TIME_STATUS1], FALSE );
			IS_FIRST_M = 0;
		}
		if( IS_FIRST_R == 1 && IS_DRAWED_R == 0 ) 
		{
			pLayer->FillSolidRect( &rcStatusArea_[STATUS_MILLING_TIME_STATUS2], CLR_BACKGROUND );
			pLayer->DrawText( _T("R"), &rcStatusArea_[STATUS_MILLING_TIME_STATUS2], DT_LEFT );
			InvalidateRect( rcStatusArea_[STATUS_MILLING_TIME_STATUS2], FALSE );
			IS_FIRST_R = 0;
			IS_DRAWED_R = 1;
		}
		//////////////////////////////////////////////////////////////////////////
	}
	else 
	{
		IS_FIRST_M = 1;
		IS_FIRST_R = 0;
		IS_DRAWED_R= 0;
		PREV_MILLING_TIME[0] = PREV_MILLING_TIME[1] = PREV_MILLING_TIME[2] = -1;
		PREV_EXPECT_TIME[0] = PREV_EXPECT_TIME[1] = PREV_EXPECT_TIME[2] = -1;
		for( int i = 0; i<3; i++ ) 
		{
			pLayer->FillSolidRect( rcStatusArea_[STATUS_MILLING_TIME_STATUS1_1+i], CLR_BACKGROUND );
			InvalidateRect( rcStatusArea_[STATUS_MILLING_TIME_STATUS1_1+i], FALSE );
		}
		pLayer->FillSolidRect( rcStatusArea_[STATUS_MILLING_TIME_STATUS1], CLR_BACKGROUND );
		InvalidateRect( rcStatusArea_[STATUS_MILLING_TIME_STATUS1], FALSE );
	}

	pLayer->SetBkMode( nBkMode );
	pLayer->SetTextColor( clrOld );
	pLayer->SelectObject( pOldFont );
}

int CEPncUIDlg2::calcExcpetTime( DWORD dwRunningTime, int nTotalLine, int nCurrLine )
{
	int nExcpetTime = 0;

	if( nCurrLine > 0 )
	{
		nExcpetTime = (int)( ( dwRunningTime * ( nTotalLine - nCurrLine ) ) / nCurrLine + 0.5 );
		nExcpetTime = (int)( nExcpetTime * 0.9 );			// 예상 종료 시간을 10% 줄인다  
	}

	return nExcpetTime;
}

// pmac::PState->GetThreadState()->nNCFileInfo_SecondToolChageLine 변수를 사용한다 
int CEPncUIDlg2::calcExcpetTime2( DWORD dwRunningTime, int nTotalLine, int nCurrLine )
{
	//	static DWORD dwFRONT_RUNNING_TIME = 0;
	int		nExcpetTime = 0;
//	int		nToolChangeLine = pmac::PState->GetThreadState()->nNCFileInfo_SecondToolChageLine;
	int		nToolChangeLine = pa::PPAStatus->GetThreadState()->nNCFileInfo_SecondToolChageLine;
	int		nToolChangeLine_plus = nToolChangeLine + (int)( nTotalLine * 0.1 );

	if( nToolChangeLine > 0 ) 
	{
		if( nCurrLine < nToolChangeLine )
		{
			// Tool Change 이전 까지 걸리는 시간 + 이후 걸리는 시간 
			double fGradient = (double)dwRunningTime / (double)nCurrLine;
			// 			 nExcpetTime = ( fGradient * ( nToolChangeLine - nCurrLine ) ) + ( ( fGradient * 0.5 ) * ( nTotalLine - nToolChangeLine ) );
			// 			 nExcpetTime = ( fGradient * ( nToolChangeLine - nCurrLine ) ) + ( ( fGradient * 0.7 ) * ( nTotalLine - nToolChangeLine ) );
			nExcpetTime = (int)( fGradient * ( nToolChangeLine - nCurrLine ) ) + ( ( fGradient * 0.6 ) * ( nTotalLine - nToolChangeLine ) );
			nBEFORE_TOOLCHANGE_RUNNINGTIME_ = (int)dwRunningTime;
		}
		else if( nCurrLine < nToolChangeLine_plus ) 
		{
			// Tool Change 이전 까지 걸린시간의 기울기/2 를 사용해서 시간 계산 
			// 			double fGradient = (double)nBEFORE_TOOLCHANGE_RUNNINGTIME_ / (double)nToolChangeLine * 0.5;
			// 			double fGradient = (double)nBEFORE_TOOLCHANGE_RUNNINGTIME_ / (double)nToolChangeLine * 0.7;
			double fGradient = (double)nBEFORE_TOOLCHANGE_RUNNINGTIME_ / (double)nToolChangeLine * 0.6;
			nExcpetTime = (int)( fGradient * ( nTotalLine - nCurrLine ) );
		}
		else 
		{
			// Tool Change 라인 부터 다시 기울기를 구해서, 예상 시간은 계산한다 
			double fGradient = (double)( dwRunningTime - nBEFORE_TOOLCHANGE_RUNNINGTIME_ ) / (double)( nCurrLine - nToolChangeLine );
			nExcpetTime = (int)(fGradient * ( nTotalLine - nCurrLine ));
		}
	}
	else 
	{
		double fGradient = (double)dwRunningTime / (double)nCurrLine;
		nExcpetTime = (int)( fGradient * (nTotalLine - nCurrLine ) );
	}

	return nExcpetTime;
}

int CEPncUIDlg2::findRemainingTime( int nTotalLine, int nCurrLine )
{
	int REQUIRED_MIN_LINES = 2000;
	double M1_CONSTANT = 0.03;
	double M2_CONSTANT = 0.015;
	double M1_M2_RATIO = 0.6; 

	DWORD dwFirstHalfRunningTime = pa::PPAStatus->GetThreadState()->dwFirstHalfRunningTime;	//pmac::PState->GetThreadState()->dwFirstHalfRunningTime;
	DWORD dwSecondHalfRunningTime= pa::PPAStatus->GetThreadState()->dwFirstHalfRunningTime;	//pmac::PState->GetThreadState()->dwFirstHalfRunningTime;

	int nTC2 = pa::PPAStatus->GetThreadState()->nNCFileInfo_SecondToolChageLine;		//pmac::PState->GetThreadState()->nNCFileInfo_SecondToolChageLine;
	int expectedRemainingTime = 0;
	int nNCSoFar = 0;

	// Before tool change 2
	if (nCurrLine < nTC2) 
	{
		// if not enough data, use constant
		nNCSoFar = nCurrLine - millingStartLine;

		// constant estimate
		double m1Constant = M1_CONSTANT;
		double m2Constant = M1_M2_RATIO * m1Constant;
		int constantEstimate = (int)(m1Constant * (nTC2 - nCurrLine) + m2Constant * (nTotalLine - nTC2));

		// learned estimate
		double m1Learned = ((double) dwFirstHalfRunningTime) / nNCSoFar;
		double m2Learned = M1_M2_RATIO * m1Learned;
		int learnedEstimate = (int)(m1Learned * (nTC2 - nCurrLine) + m2Learned * (nTotalLine - nTC2));

		// Constant를 이용한 시간, Learning을 이용한 시간 중 작은걸 사용. Constant -> Learning 으로 넘어갈때 스파이크를 없애주는 용도.
		expectedRemainingTime = (nNCSoFar < REQUIRED_MIN_LINES || constantEstimate < learnedEstimate) ? constantEstimate : learnedEstimate;

		// Tool Change 2 이후로 넘어갔을ㅤㄸㅒㅤ의 남은시간과 비례해 평균을 낸다. TC2 이후에 남은시간이 급격히 변하는걸 막아준다.
		expectedRemainingTime = (int)((((nTC2 - nCurrLine) * expectedRemainingTime) + (nCurrLine * M2_CONSTANT * (nTotalLine - nTC2))) / nTC2);
		// After tool change 2
	}
	else
	{
		nNCSoFar = nCurrLine - ((millingStartLine > nTC2) ? millingStartLine : nTC2);

		// constant estimate
		double m2Constant = M2_CONSTANT;
		int constantEstimate = (int)(m2Constant * (nTotalLine - nCurrLine));

		// learned estimate
		double m2Learned = ((double) dwSecondHalfRunningTime) / nNCSoFar;
		int learnedEstimate = (int)(m2Learned * (nTotalLine - nCurrLine));

		// Constant를 이용한 시간, Learning을 이용한 시간 중 작은걸 사용. Constant -> Learning 으로 넘어갈때 스파이크를 없애주는 용도.
		expectedRemainingTime = (nNCSoFar < REQUIRED_MIN_LINES || constantEstimate < learnedEstimate) ? constantEstimate : learnedEstimate;
	}

	return expectedRemainingTime;
}
// Maxxlink 연결여부
void CEPncUIDlg2::updateRemoteModeDisp()
{
	CString strPNCID;
	static int PREV_MODE = -1;
	static int PREV_LOCK = -1;
	int curr_mode = pa::PPAStatus->GetThreadState()->bIsClientConnected_ ? 1 : 0;
	int curr_lock = pa::PPAStatus->GetThreadState()->bRemoteLock_ ? 1 : 0;
	BOOL bUpdate = FALSE;

	if( PREV_MODE != curr_mode || PREV_LOCK != curr_lock ) {
		PREV_MODE = curr_mode;
		PREV_LOCK = curr_lock;
		bUpdate = TRUE;
	}

	if( bUpdate ) {
		if( curr_mode != 0 ) {
			pIconWnd_[STATUS_ICON_REMOTE]->SetStatus( CIconWnd::STATUS_ON );
		}
		else {
			pIconWnd_[STATUS_ICON_REMOTE]->SetStatus( CIconWnd::STATUS_OFF );
			memset(pa::PPAStatus->GetThreadState()->szPNCID_, NULL, sizeof(pa::PPAStatus->GetThreadState()->szPNCID_));
		}
	}

	// PNC ID를 상단에 적어준다.
	static CString PREV_PNCID = _T("");
	strPNCID = pa::PPAStatus->GetThreadState()->szPNCID_;
	if (strPNCID.Compare(PREV_PNCID))
	{
		PREV_PNCID = strPNCID;
		SetDlgItemText(IDC_STATIC_MAXXLINK, strPNCID);
	}
}


// USB 메모리 연결여부 
void CEPncUIDlg2::updateUsbMemConnectDisp()
{
	static int PREV_STATE = -1;
	int	curr_state = ( isUSBConnected_ ) ? 1 : 0;

	if( PREV_STATE != curr_state ) {
		PREV_STATE = curr_state;

		if( curr_state != 0 ) {
			pIconWnd_[STATUS_ICON_USB]->SetStatus( CIconWnd::STATUS_ON );
		}
		else {
			pIconWnd_[STATUS_ICON_USB]->SetStatus( CIconWnd::STATUS_OFF );
		}
	} 
}

// 블록 유/무 표시 출력 
void CEPncUIDlg2::updateBlockExistDisp()
{
	static int PREV_STATE = -1;
	int curr_state = pa::PPAStatus->GetPAStatus()->bInput[pa::IN20017_DetectedBlock];

	if( pIconWnd_[STATUS_ICON_BLOCK] != NULL )
	{
		if( PREV_STATE != curr_state ) {
			PREV_STATE = curr_state;

			if( curr_state != 0 ) {
				pIconWnd_[STATUS_ICON_BLOCK]->SetStatus( CIconWnd::STATUS_ON );
			}
			else {
				pIconWnd_[STATUS_ICON_BLOCK]->SetStatus( CIconWnd::STATUS_OFF );
			}
		} 
	}
}

// 작업 진행상태 표시 출력  
void CEPncUIDlg2::updateProgressBarStatus()
{
	static int		PREV_NCFILE_LOADING = -1;
	static double	PREV_PERSENT = -10.0;

	CRect	rcPROG_AREA = rcStatusArea_[STATUS_PROG_RATE1];
//	CRect	rcRATE_AREA = rcStatusArea_[STATUS_PROG_RATE2];

	int		nNCFileLoading  = pa::PNCFileMgr->GetCurrentWorkNCFileIndex();
	BOOL	bIsFileLoading	= FALSE;
	BOOL	bUpdateFilePath = FALSE;			// FilePath 업데이트 
	BOOL	bUpdateRate		= FALSE;			// 작업 진행율 업데이트

	hcutil::CCanvasCELayer*	pLayer = pCanvasCE_->GetCanvasCELayerMgr()->Get( nStatusLayerIndex_ );

	//////////////////////////////////////////////////////////////////////////
	if( PREV_NCFILE_LOADING != nNCFileLoading ) 
	{
		PREV_NCFILE_LOADING = nNCFileLoading;
		if( nNCFileLoading != -1 ) 
		{
			// NC 파일이 새로 열렸음. NC 파일이 열렸을때 처음 한번 실행
			// 열린 NC 파일 이름/경로 등 표시
			bIsFileLoading	= TRUE;
			bUpdateFilePath = TRUE;
			bUpdateRate		= TRUE;
			PREV_PERSENT	= 0.0;
		}
		else 
		{
			// NC 파일이 닫혔음. NC 파일이 닫혔을때 처음 한번 실행  
			// 현재 상태를 모두 지우고, 초기 상태 표시 
			bUpdateFilePath	= TRUE;
			bUpdateRate		= TRUE;
		}
	}

	if( bUpdateRate || ( pa::PPAStatus->GetRunMode() == pa::RUNMODE_RUN ) ) 
	{
		// 진행율을 계산한다 
		double fTotalLines	= (double)(pa::PPAStatus->GetThreadState()->hNCFileInfo.total_lines);
		double fCurrStep	= (double)(pa::PPAStatus->GetThreadState()->hNCFileInfo.machining_lines);
		double fCurrRate	= 0.0; //(fCurrStep / fTotalLines ) * 100.0;

		if( fCurrStep < 0.1 || fTotalLines < 0.1 ) {
			fCurrRate = 0.0;
		} else {
			fCurrRate = ( fCurrStep / fTotalLines ) * 100.0;
			fCurrRate = fCurrRate > 100.0 ? 100.0 : fCurrRate;	// 진행율이 100.0를 넘지 않도록 한다 
		}

		if( fabs( fCurrRate - PREV_PERSENT ) > 0.1 ) {
			PREV_PERSENT = fCurrRate;
			//////////////////////////////////////////////////////////////////////////
			F_CURRENT_RUN_RATE = fCurrRate;
			//////////////////////////////////////////////////////////////////////////
			bUpdateRate = TRUE;
		} else {
			bUpdateRate = FALSE;
		}
	}

	if( bUpdateRate ) 
	{
		// 진행율 표시 - 그림 
		CRect rcTemp = rcPROG_AREA;
		rcTemp.right = rcTemp.left + (int)( rcPROG_AREA.Width() * ( PREV_PERSENT / 100.0 ) + 0.5 );
		pLayer->Clear( rcPROG_AREA, FALSE );
		pLayer->FillSolidRect( &rcTemp, RGB(94, 208, 94) );

		// 진행율 표시 - 문자 
		CString strRate;

		strRate.Format( _T("%.0f%%"), PREV_PERSENT );
		((CStatic*)GetDlgItem(IDC_STATIC_PROGRESS_PERCENT))->SetWindowText( strRate );

		InvalidateRect( rcPROG_AREA );
	} 
}

// Demo 모드 여부 표시. 보류 
void CEPncUIDlg2::updateDemoModeDisp()
{
	static int PREV_MODE = -1;
	int curr_mode = pa::PPAStatus->GetThreadState()->bIsDemoMode_ ? 1 : 0;
	CString strMode;
	// 	CRect	rect(920, 10, 1020, 26);
	CRect	rect(920, 4, 1020, 20);

	if( PREV_MODE != curr_mode ) {
		PREV_MODE = curr_mode;

		hcutil::CCanvasCELayer	*pLayer = pCanvasCE_->GetCanvasCELayerMgr()->Get(1);
		if( pLayer ) {
			//	pLayer->Clear(FALSE);
			CRect rcTemp = rect;
			rcTemp.InflateRect( 1, 1, 1, 1 );
			pLayer->Clear( rcTemp, FALSE );
			if( curr_mode != 0 ) {
				int			prev_bkmode = pLayer->SetBkMode( TRANSPARENT );
				COLORREF	prev_clr	= pLayer->SetTextColor( RGB(250, 32, 32) );
				strMode.Format( _T("DEMO MODE") );
				pLayer->DrawText( strMode, rect, DT_LEFT|DT_SINGLELINE );
				pLayer->SetBkMode( prev_bkmode );
				pLayer->SetTextColor( prev_clr );
			}
			InvalidateRect( &rcTemp, FALSE );
		}
	}
}

void CEPncUIDlg2::updateNumSelectNcFileDisp()
{
// 	static COLORREF		CLR_BACKGROUND = RGB(235, 234, 239);
// 	static COLORREF		CLR_TEXT = RGB(82, 82, 82);
// 	hcutil::CCanvasCELayer	*pLayer = pCanvasCE_->GetCanvasCELayerMgr()->Get(1);
// 
// 	int			nBkMode	= pLayer->SetBkMode( TRANSPARENT );
// 	COLORREF	clrOld	= pLayer->SetTextColor( CLR_TEXT );
// 	CFont*		pOldFont= (CFont*)pLayer->SelectObject( &hFntNcFile_ );
// 
// 	//////////////////////////////////////////////////////////////////////////

	static int PREV_NUM = -1;
	static int PREV_NUM_SELECT = -1;
	int num_ncfile = pa::PNCFileMgr->GetNumNCFile();
	int num_select_ncfile = pa::PNCFileMgr->GetNumSelectedNcFile();
	CString strMsg;

	if( PREV_NUM != num_ncfile || PREV_NUM_SELECT != num_select_ncfile )
	{
		PREV_NUM = num_ncfile;
		PREV_NUM_SELECT = num_select_ncfile;
		
		strMsg.Format( _T("NcFiles [%d/%d]"), num_select_ncfile, num_ncfile );

		((CStatic*)GetDlgItem(IDC_STATIC_NUM_SELECTED_FILE_COLLAPSE))->SetWindowText( strMsg );
		((CStatic*)GetDlgItem(IDC_STATIC_NUM_SELECTED_FILE_EXPAND))->SetWindowText( strMsg );

// 		pLayer->FillSolidRect( rcStatusArea_[STATUS_NUM_SELECT_NCFILE], CLR_BACKGROUND );
// 		pLayer->DrawText( strMsg, rcStatusArea_[STATUS_NUM_SELECT_NCFILE], DT_LEFT|DT_VCENTER|DT_SINGLELINE );
	
//		InvalidateRect( rcStatusArea_[STATUS_NUM_SELECT_NCFILE] );
	}

	//////////////////////////////////////////////////////////////////////////

// 	pLayer->SetBkMode( nBkMode );
// 	pLayer->SetTextColor( clrOld );
// 	pLayer->SelectObject( pOldFont );
}

//////////////////////////////////////////////////////////////////////////

void CEPncUIDlg2::writeLog( LPCTSTR log_msg )
{
	//////////////////////////////////////////////////////////////////////////
	// log 
	WriteLog( CLog::TYPE_OPER, 1, log_msg );
	//////////////////////////////////////////////////////////////////////////
}

//////////////////////////////////////////////////////////////////////////
// USB 메모리 연결 여부 알림 
LRESULT CEPncUIDlg2::OnUsbMemory(WPARAM wparam, LPARAM lparam)
{
	BOOL	bIsConnect = (int)(wparam) == 0 ? FALSE : TRUE;

	bConnectedUsbMemory_ = bIsConnect;

	return 0;
}
//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////
#ifdef _SAVE_RUNTIME_UI_
void CEPncUIDlg2::SAVE_RUNNING_TIME(BOOL b, TCHAR* pFilePath, int nLineNo, int nRunningTime, int nRemainTime, int nRemainTime2 )
{
	if( b )
	{
		DBG_SAVE_RUNNING_TIME = 0;	// 초기화 

		FILE *pf = _tfopen( TXT_RUNNING_TIME_UI_PATH, _T("at") );

		if( pf != NULL )
		{
			_ftprintf( pf, _T("%s\n"), pFilePath );

			fclose( pf );

			pf = NULL;
		}
	}
	else if( pa::PPAStatus->GetThreadState()->hRunMode == pa::RUNMODE_RUN ) 
	{
		int nLineNo = pa::PPAStatus->GetThreadState()->nCurrentNCCodeStepNo;

		if( DBG_SAVE_RUNNING_TIME < nLineNo )
		{
			//////////////////////////////////////////////////////////////////////////
			// 파일에 저장
			FILE *pf = _tfopen( TXT_RUNNING_TIME_UI_PATH, _T("at") );

			if( pf != NULL )
			{
				_ftprintf( pf, _T("%d %d %d %d \n"), nLineNo, nRunningTime, nRemainTime, nRemainTime2 );

				fclose( pf ); 

				pf = NULL;
			}

			//////////////////////////////////////////////////////////////////////////

			DBG_SAVE_RUNNING_TIME += 1000;	// 1000 라인 단위로 저장  
		}
	}
}
#endif

LRESULT CEPncUIDlg2::OnNcHitTest(CPoint point)
{
  UINT hit = CDialog::OnNcHitTest(point);
  int vKey = GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON;
  if (hit == HTCLIENT && (GetAsyncKeyState(vKey) & 0x8000))
  {
    hit = HTCAPTION;
  }
  return hit;
}

//프로그램 창을 움직일때 창의 위치 정보에 대한 메세지를 보낸다 (PSETUP_DLG 가 이미지가 겹치는 문제로 child dlg 가 아닌 pop up dlg 로 되어있기때문에)
void CEPncUIDlg2::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	/*
	CString s;
	s.Format(_T("\n new position:x=%d, y=%d \n"),x,y ); TRACE( s );
	*/

	if ( PSETUP_DLG ) {
		NewPos->x=x;
		NewPos->y=y;
		PSETUP_DLG->PostMessage( WM_NOTIFY_WINDOW_MOVE, (WPARAM)0, (LPARAM)NewPos );
	}

	if ( PERROR_DLG ) {
		NewPos->x=x;
		NewPos->y=y;
		PERROR_DLG->PostMessage( WM_NOTIFY_WINDOW_MOVE, (WPARAM)0, (LPARAM)NewPos );
	}

	CMsgDlg* pMSGDlg = CMsgDlgThread::GetInstance()->GetDlg();
	if ( pMSGDlg ) {
		NewPos->x=x;
		NewPos->y=y;
		pMSGDlg->PostMessage( WM_NOTIFY_WINDOW_MOVE, (WPARAM)0, (LPARAM)NewPos );
	}
	
	// if (pAutoLoaderRefillDlg)
	// {
	// 	pAutoLoaderRefillDlg->PostMessage( WM_NOTIFY_WINDOW_MOVE, (WPARAM)0, (LPARAM)NewPos );
	// }

	if ( P_NCFILE_MGR_DLG2 ) {
		NewPos->x=x;
		NewPos->y=y;
		P_NCFILE_MGR_DLG2->PostMessage( WM_NOTIFY_WINDOW_MOVE, (WPARAM)0, (LPARAM)NewPos );
	}

}

void CEPncUIDlg2::DeleteLeftOverNCFiles() {
	CString strFileNames[100];
	int nNum = hcutil::GetFileNames( NCFILE_PATH, strFileNames );

	for( int i = 0; i<nNum; i++ )
	{
		if ( !pNCFileListBoxEx_->DoesExist( strFileNames[i] ) ) {
			CString strFile, strErrMsg;
			strFile.Format( _T("%s\\%s"), NCFILE_PATH, strFileNames[i] );
			if( hcutil::DeleteFile( strFile, strErrMsg ) == FALSE ) {
			}
		}
	}
}

HBRUSH CEPncUIDlg2::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

	switch(nCtlColor)
	{
	case CTLCOLOR_STATIC:
		{
			if (pWnd->GetDlgCtrlID() == IDC_STATIC_MODEL_INFO)
			{
				pDC->SetBkMode(TRANSPARENT);
				pDC->SetTextColor(RGB(103, 103, 111));
				return (HBRUSH)m_brModelInfo;
			}

			if (pWnd->GetDlgCtrlID() == IDC_STATIC_MAXXLINK)
			{
				pDC->SetBkMode(TRANSPARENT);
				pDC->SetTextColor(RGB(255, 90, 0));
				return (HBRUSH)m_brModelInfo;
			}

			if (pWnd->GetDlgCtrlID() == IDC_STATIC_NUM_SELECTED_FILE_EXPAND)
			{
				pDC->SetBkMode(TRANSPARENT);
				pDC->SetTextColor(RGB(0, 0, 0));
				return (HBRUSH)m_brNCFileInfo;
			}

			if (pWnd->GetDlgCtrlID() == IDC_STATIC_PROGRESS_PERCENT)
			{
				pDC->SetBkMode(TRANSPARENT);
				pDC->SetTextColor(RGB(224, 224, 224));
				return (HBRUSH)m_brProgressPercent;
			}
		}
	}

	return hbr;
}

BOOL CEPncUIDlg2::OnDeviceChange(UINT nEventType, DWORD dwData)
{
	int i = 0;
	PDEV_BROADCAST_HDR		hdr;
	hdr = (PDEV_BROADCAST_HDR)dwData;

	switch (nEventType)
	{
	case DBT_DEVICEARRIVAL:
		if(hdr->dbch_devicetype == DBT_DEVTYP_VOLUME)
		{
			DWORD		drive_info = ::GetLogicalDrives();
			DWORD		tempdi = drive_info;
			BOOL		bFind = FALSE;
			strDriverName_ = "";

			for (int i =0; tempdi != 0; tempdi >>=1, i++)
			{
				int rtn = tempdi & 1;
				if (rtn == 1)
				{
					TCHAR DriverName[10] = {0};
					DriverName[0] = 'A' + i;
					DriverName[1] = ':';
					DriverName[2] = '\\';
					UINT urtn = ::GetDriveType(DriverName);
					if (::GetDriveType(DriverName) == DRIVE_REMOVABLE)
					{
						strDriverName_ += CString(DriverName);
						isUSBConnected_ = TRUE;
					}
				}
			}
		}
		break;

	case DBT_DEVICEREMOVECOMPLETE:
		if(hdr->dbch_devicetype == DBT_DEVTYP_VOLUME)
		{
			isUSBConnected_ = FALSE;
		}
		break;
	}
	return TRUE;
}

void CEPncUIDlg2::OnWindowPosChanging(WINDOWPOS FAR* lpwndpos) 
{ 
	lpwndpos->flags |= SWP_NOMOVE; 
	CDialog::OnWindowPosChanging(lpwndpos); 
} 

LRESULT CEPncUIDlg2::OnEPncUIDlgQuit(WPARAM wparam, LPARAM lparam)
{
	// Splash 다이얼로그를 삭제하고
//	CSplashDlg::DELETE_DLG();
	CSplashDlgThread::DeleteInstance();

	// Connect Fail 다이얼로그를 띄운다
//	CConnectErrorDlg dlg;
	CString strTitle, strErrMsg, strTemp;

	strTitle.Format( _T("Connection Fail") );

	strErrMsg.Format( _T("") );
	strTemp.Format(_T(" Not conencted to the motion-controller.\r\n")); strErrMsg += strTemp;
	strTemp.Format(_T(" turn off power and checking the items. \r\n")); strErrMsg += strTemp;
	strTemp.Format(_T("\r\n")); strErrMsg += strTemp;
	strTemp.Format(_T("  > checking.. lan cable connection with motion controller \r\n")); strErrMsg += strTemp;
	strTemp.Format(_T("  > checking.. pc and motion controller's ip-address \r\n")); strErrMsg += strTemp;
	strTemp.Format(_T("  > checking.. motion-controller power-on \r\n")); strErrMsg += strTemp;

// 	dlg.SetTitle( strTitle );
// 	dlg.SetMessage( strErrMsg );
// 	dlg.SetButtonStatus( FALSE );
// 	dlg.DoModal();

	AfxMessageBox(strErrMsg, MB_OK|MB_ICONERROR);

	// 프로그램을 종료 한다 
	((CEPncUIDlg2*)AfxGetMainWnd())->Quit();

	CDialog::OnCancel();

	return 0;
}

void CEPncUIDlg2::Quit()
{
	CDialog::OnOK();
}


void CEPncUIDlg2::OnClose()
{
	CDialog::OnClose();
}

LRESULT CEPncUIDlg2::OnSetup(WPARAM wparam, LPARAM lparam)
{
	PSETUP_DLG->ShowWindow(SW_SHOW);
	PSETUP_DLG->PostMessage(WM_SETUP, wparam, lparam);

	return 0; 
}

