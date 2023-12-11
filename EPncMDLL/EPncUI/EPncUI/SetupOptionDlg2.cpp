// SetupOptionDlg2.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "SetupOptionDlg2.h"
#include "SetupOptionPage1.h"
#include "SetupOptionPage2.h"
#include "MsgDlgThread.h"
#include "NumericInputDlg.h"

// CSetupOptionDlg2 대화 상자입니다.

IMPLEMENT_DYNCREATE(CSetupOptionDlg2, CDialogListPage)

CSetupOptionDlg2::CSetupOptionDlg2(CWnd* pParent /*=NULL*/)
	: CDialogListPage(CSetupOptionDlg2::IDD, pParent)
{
	bEnableDownloadButton_ = FALSE;
	pResourcePath_ = RESOURCE_2_PATH;
}

CSetupOptionDlg2::~CSetupOptionDlg2()
{
}

void CSetupOptionDlg2::DoDataExchange(CDataExchange* pDX)
{
	CDialogListPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BUTTON_PAGE1, btnPage1_);
	DDX_Control(pDX, IDC_BUTTON_PAGE2, btnPage2_);
}

void CSetupOptionDlg2::StartPageWork()
{
	hDlgMap_.HideAll();
	hDlgMap_.Show(_T("Page1"));
	upload_to_pc();
	updateControlState();
}

void CSetupOptionDlg2::StopPageWork()
{

}

void CSetupOptionDlg2::UpdatePage()
{

}

void CSetupOptionDlg2::upload_to_pc()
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
			return ;
		}
		Sleep( 100 );
	}

	CMsgDlgThread::GetInstance()->Hide();
}

void CSetupOptionDlg2::updateControlState()
{
	static int PREV_STATE = -1;
	int	curr_state = ( pa::PPAStatus->GetRunMode() == pa::RUNMODE_STOP ) ? 1 : 0;

	//////////////////////////////////////////////////////////////////////////
	//
	if( pa::GET_CURRENT_USERMODE() < pa::USER_MODE_MGR )
	{
		((CButton*)GetDlgItem(IDC_BUTTON_SAVE))->EnableWindow(FALSE);
		((CButton*)GetDlgItem(IDC_BUTTON_LOAD_FROM_FILE))->EnableWindow(FALSE);
	}
	else 
	{
		((CButton*)GetDlgItem(IDC_BUTTON_SAVE))->EnableWindow(TRUE);
		((CButton*)GetDlgItem(IDC_BUTTON_LOAD_FROM_FILE))->EnableWindow(TRUE);
	}
}

void CSetupOptionDlg2::writeLog(LPCTSTR log_msg)
{
	//////////////////////////////////////////////////////////////////////////
	// log 
	WriteLog( CLog::TYPE_OPER, 5, log_msg );
	//////////////////////////////////////////////////////////////////////////
}

//////////////////////////////////////////////////////////////////////////

BEGIN_MESSAGE_MAP(CSetupOptionDlg2, CDialogListPage)
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_BUTTON_CLOSE, &CSetupOptionDlg2::OnBnClickedButtonClose)
	ON_BN_CLICKED(IDC_BUTTON_SAVE, &CSetupOptionDlg2::OnBnClickedButtonSave)
	ON_BN_CLICKED(IDC_BUTTON_LOAD_FROM_FILE, &CSetupOptionDlg2::OnBnClickedButtonLoadFromFile)
	ON_BN_CLICKED(IDC_BUTTON_PAGE1, &CSetupOptionDlg2::OnBnClickedButtonPage1)
	ON_BN_CLICKED(IDC_BUTTON_PAGE2, &CSetupOptionDlg2::OnBnClickedButtonPage2)
END_MESSAGE_MAP()

//////////////////////////////////////////////////////////////////////////
// CSetupOptionDlg2 메시지 처리기입니다.
//////////////////////////////////////////////////////////////////////////

BOOL CSetupOptionDlg2::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE))
		return TRUE;

	return CDialogListPage::PreTranslateMessage(pMsg);
}

void CSetupOptionDlg2::PreInitDialog()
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

BOOL CSetupOptionDlg2::OnInitDialog()
{
	CDialogListPage::OnInitDialog();

	fntMenuButton_.CreateFont(
		22, 0, 
		0, 0, FW_BOLD,
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") ); //_T("Courier New") ); //_T("MS Sans Serif") );

	// 버튼의 폰트 설정 
	btnPage1_.SetFont(&fntMenuButton_, TRUE);
	btnPage2_.SetFont(&fntMenuButton_, TRUE);
	((CButton*)GetDlgItem(IDC_BUTTON_DOWNLOAD_TO_COLTROLLOR))->SetFont( &fntMenuButton_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_SAVE))->SetFont( &fntMenuButton_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_LOAD_FROM_FILE))->SetFont( &fntMenuButton_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_CLOSE))->SetFont( &fntMenuButton_, TRUE );

	// 버튼 영역 설정 
	CRect recbutton; 
	hcutil::reposbutton(&btnPage1_, this, &recbutton, &CUIrectSO);
	hcutil::reposbutton(&btnPage2_, this, &recbutton, &CUIrectSO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_DOWNLOAD_TO_COLTROLLOR), this, &recbutton, &CUIrectSO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_SAVE), this, &recbutton, &CUIrectSO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_LOAD_FROM_FILE), this, &recbutton, &CUIrectSO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_CLOSE), this, &recbutton, &CUIrectSO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON4), this, &recbutton, &CUIrectSO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON6), this, &recbutton, &CUIrectSO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON8), this, &recbutton, &CUIrectSO);

	// 서브 페이지 설정
	CRect rcSubPage;
	hcutil::reposstatic((CStatic*)GetDlgItem(IDC_STATIC_PAGE_AREA), this, &recbutton, &CUIrectSO);
	hcutil::GetControlPos(IDC_STATIC_PAGE_AREA, this,  &rcSubPage, TRUE);	

	hDlgMap_.Initialize(this);
	hDlgMap_.AddDialog(_T("Page1"), RUNTIME_CLASS(CSetupOptionPage1), IDD_DIALOG_SETUP_OPTION_PAGE1, rcSubPage);
	hDlgMap_.AddDialog(_T("Page2"), RUNTIME_CLASS(CSetupOptionPage2), IDD_DIALOG_SETUP_OPTION_PAGE2, rcSubPage);

	((CSetupOptionPage1*)hDlgMap_.GetDialog(_T("Page1")))->SetParentWnd(this);

	hDlgMap_.HideAll();
	hDlgMap_.Show(_T("Page1"));

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CSetupOptionDlg2::OnDestroy()
{
	fntMenuButton_.DeleteObject();

	CDialogListPage::OnDestroy();
}

void CSetupOptionDlg2::OnPaint()
{
	CPaintDC dc(this); 
	if( pCanvasCE_ ) 
	{
		pCanvasCE_->Draw( dc.m_hDC, dc.m_ps.rcPaint );
	}
}


HBRUSH CSetupOptionDlg2::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogListPage::OnCtlColor(pDC, pWnd, nCtlColor);


	return hbr;
}

//////////////////////////////////////////////////////////////////////////

void CSetupOptionDlg2::OnBnClickedButtonPage1()
{
	hDlgMap_.HideAll();
	hDlgMap_.Show(_T("Page1"));
}

void CSetupOptionDlg2::OnBnClickedButtonPage2()
{
	hDlgMap_.HideAll();
	hDlgMap_.Show(_T("Page2"));
}

//////////////////////////////////////////////////////////////////////////

void CSetupOptionDlg2::OnBnClickedButtonClose()
{
	//////////////////////////////////////////////////////////////////////////
	// log
	writeLog( _T("back button click") );
	//////////////////////////////////////////////////////////////////////////
	ASSERT( pParentWnd_ );
	pParentWnd_->PostMessage(WM_SETUP, (WPARAM)SETUP_BACK, (LPARAM)0);
}

void CSetupOptionDlg2::OnBnClickedButtonSave()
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

	CString strSelectedID = hDlgMap_.GetCurrSelectedPageID();
	if (strSelectedID == _T("Page1"))
	{
		((CSetupOptionPage1*)hDlgMap_.GetDialog(strSelectedID))->Save(INI_SW_CONFIG_PATH);
		if (!downloadPage1Parameter(strErrMsg))
		{
			CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
			CMsgDlgThread::GetInstance()->Wait();
			return ;
		}
	}
	else if (strSelectedID == _T("Page2"))
	{
		((CSetupOptionPage2*)hDlgMap_.GetDialog(strSelectedID))->Save(INI_SW_CONFIG_PATH);
		if (!downloadPage2Parameter(strErrMsg))
		{
			CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
			CMsgDlgThread::GetInstance()->Wait();
			return ;
		}
	}

	CMsgDlgThread::GetInstance()->Hide();
}

void CSetupOptionDlg2::OnBnClickedButtonLoadFromFile()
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

	CString strSelectedID = hDlgMap_.GetCurrSelectedPageID();
	if (strSelectedID == _T("Page1"))
	{
		((CSetupOptionPage1*)hDlgMap_.GetDialog(strSelectedID))->Load(INI_SW_CONFIG_PATH);
	}
	else if (strSelectedID == _T("Page2"))
	{
		((CSetupOptionPage2*)hDlgMap_.GetDialog(strSelectedID))->Load(INI_SW_CONFIG_PATH);
	}

	CMsgDlgThread::GetInstance()->Hide();
}

BOOL CSetupOptionDlg2::downloadPage1Parameter(CString& strErrMsg)
{
	DWORD dwTime = 0;

	pa::PPAStatus->SetIpcCommandComplete( FALSE );
	PPNC_IPC_CLIENT->SendWPAR();
	Sleep( 100 );
	dwTime = GetTickCount();
	while( pa::PPAStatus->GetThreadState()->bIpcCmdComplete_ == FALSE ) {
		if( ( GetTickCount() - dwTime ) > 5*1000 ) {
			// 에러 
			strErrMsg.Format( _T("Timeout error: send purge air hold time data") );
			return FALSE;
		}
		Sleep( 100 );
	}

	pa::PPAStatus->SetIpcCommandComplete( FALSE );
	PPNC_IPC_CLIENT->SendSALF();
	Sleep( 100 );
	dwTime = GetTickCount();
	while( pa::PPAStatus->GetThreadState()->bIpcCmdComplete_ == FALSE ) {
		if( ( GetTickCount() - dwTime ) > 5*1000 ) {
			// 에러 
			strErrMsg.Format( _T("Timeout error: send air limit parameter data") );
			return FALSE;
		}
		Sleep( 100 );
	}

	pa::PPAStatus->SetIpcCommandComplete( FALSE );
	PPNC_IPC_CLIENT->SendSFSF();
	Sleep( 100 );
	dwTime = GetTickCount();
	while( pa::PPAStatus->GetThreadState()->bIpcCmdComplete_ == FALSE ) {
		if( ( GetTickCount() - dwTime ) > 5*1000 ) {
			// 에러 
			strErrMsg.Format( _T("Timeout error: send flow sensor parameter data") );
			return FALSE;
		}
		Sleep( 100 );
	}

	pa::PPAStatus->SetIpcCommandComplete(FALSE);
	PPNC_IPC_CLIENT->SendSaveFlash();
	Sleep(100);
	dwTime = GetTickCount();
	while (pa::PPAStatus->GetThreadState()->bIpcCmdComplete_ == FALSE)
	{
		if ((GetTickCount() - dwTime) > 10000)
		{
			strErrMsg.Format( _T("Timeout error: send save flash data") );
			return FALSE;
		}
		Sleep(500);
	}

	return TRUE;
}

BOOL CSetupOptionDlg2::downloadPage2Parameter(CString& strErrMsg)
{
	DWORD dwTime = 0; 

	pa::PPAStatus->SetIpcCommandComplete( FALSE );
	PPNC_IPC_CLIENT->DownloadOperationM28();
	Sleep( 100 );
	dwTime = GetTickCount();
	while( pa::PPAStatus->GetThreadState()->bIpcCmdComplete_ == FALSE )  
	{
		if( GetTickCount() - dwTime > 3000 ) 
		{
			strErrMsg.Format( _T("Timeout error: send opertion m28 type data") );
			return FALSE;
		}
		Sleep( 100 );
	}

	pa::PPAStatus->SetIpcCommandComplete(FALSE);
	PPNC_IPC_CLIENT->SendSaveFlash();
	Sleep(100);
	dwTime = GetTickCount();
	while (pa::PPAStatus->GetThreadState()->bIpcCmdComplete_ == FALSE)
	{
		if ((GetTickCount() - dwTime) > 10000)
		{
			strErrMsg.Format( _T("Timeout error: send save flash data") );
			return FALSE;
		}
		Sleep(500);
	}

	return TRUE;
}

