// SetupMenuUserDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "SetupMenuUserDlg.h"


// CSetupMenuUserDlg 대화 상자입니다.

IMPLEMENT_DYNCREATE(CSetupMenuUserDlg, CDialogListPage)

CSetupMenuUserDlg::CSetupMenuUserDlg(CWnd* pParent /*=NULL*/)
	: CDialogListPage(CSetupMenuUserDlg::IDD, pParent)
{
	pWndParent_ = NULL;
}

CSetupMenuUserDlg::~CSetupMenuUserDlg()
{
}

void CSetupMenuUserDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogListPage::DoDataExchange(pDX);
}

void CSetupMenuUserDlg::StartPageWork()
{

}

void CSetupMenuUserDlg::StopPageWork()
{

}

void CSetupMenuUserDlg::UpdatePage()
{

}

//////////////////////////////////////////////////////////////////////////

BEGIN_MESSAGE_MAP(CSetupMenuUserDlg, CDialogListPage)
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_BUTTON_SU_CLOSE, &CSetupMenuUserDlg::OnBnClickedButtonSuClose)
	ON_BN_CLICKED(IDC_BUTTON_SU_AUTO_TEACHING, &CSetupMenuUserDlg::OnBnClickedButtonSuAutoTeaching)
	ON_BN_CLICKED(IDC_BUTTON_SU_AUTO_CALIBRATION, &CSetupMenuUserDlg::OnBnClickedButtonSuAutoCalibration)
	ON_BN_CLICKED(IDC_BUTTON_SU_TOOL, &CSetupMenuUserDlg::OnBnClickedButtonSuTool)
	ON_BN_CLICKED(IDC_BUTTON_SU_OPTION, &CSetupMenuUserDlg::OnBnClickedButtonSuOption)
	ON_WM_DRAWITEM()
END_MESSAGE_MAP()

//////////////////////////////////////////////////////////////////////////
// CSetupMenuUserDlg 메시지 처리기입니다.
//////////////////////////////////////////////////////////////////////////

BOOL CSetupMenuUserDlg::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE))
		return TRUE;

	return CDialogListPage::PreTranslateMessage(pMsg);
}

void CSetupMenuUserDlg::PreInitDialog()
{
	CString strImageFilePath;
	CDC*	pDC = GetDC();
	CRect	rcWnd;

	//////////////////////////////////////////////////////////////////////////
	strImageFilePath.Format( _T("%s\\Background_setup.bmp"), RESOURCE_2_PATH );

	MoveWindow(0,0, 1279,646);
	GetClientRect( &rcWnd );

	pCanvasCE_ = new hcutil::CCanvasCE();
	ASSERT(pCanvasCE_ );
	pCanvasCE_->Create( this, pDC->GetSafeHdc(), rcWnd.Width(), rcWnd.Height(), RGB(1, 1, 0) );
	pCanvasCE_->GetCanvasCELayerMgr()->Add( FALSE, RGB(0, 0, 0) );
	pCanvasCE_->GetCanvasCELayerMgr()->Add( TRUE, RGB(255, 0, 255) );

	pCanvasCE_->GetCanvasCELayerMgr()->Get( 0 )->FillSolidRect( rcWnd, pa::CLR_SETUP_MAIN_USER );
	pCanvasCE_->GetCanvasCELayerMgr()->Get( 1 )->LoadImageFormFile( strImageFilePath, CPoint(0, 0), CPoint(rcWnd.Width(), rcWnd.Height()) );
	//////////////////////////////////////////////////////////////////////////

	ReleaseDC( pDC );
	pDC = NULL;

	CDialogListPage::PreInitDialog();
}

BOOL CSetupMenuUserDlg::OnInitDialog()
{
	CDialogListPage::OnInitDialog();

	//////////////////////////////////////////////////////////////////////////
	// Brush 초기화 
	brhSetupMainUser_.CreateSolidBrush(pa::CLR_SETUP_MAIN_USER);
	brhAutoTeachingButton_.CreateSolidBrush(RGB(255, 0, 0)); //pa::CLR_SETUP_AUTO_TEACHING);
	brhAutoCalibrationButton_.CreateSolidBrush(RGB(0, 244, 0)); //pa::CLR_SETUP_AUTO_CALIBRATION);
	brhToolButton_.CreateSolidBrush(pa::CLR_SETUP_TOOL);
	brhOptionButton_.CreateSolidBrush(pa::CLR_SETUP_OPTION);
	brhBackButton_.CreateSolidBrush(pa::CLR_BUTTON_BACK);

	//////////////////////////////////////////////////////////////////////////
	// Button Font 초기화 
	fntButton_.CreateFont(
		28, 0, 
		0, 0, FW_BOLD, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial"));

	((CButton*)GetDlgItem(IDC_BUTTON_SU_AUTO_TEACHING))->SetFont(&fntButton_, FALSE);
	((CButton*)GetDlgItem(IDC_BUTTON_SU_AUTO_CALIBRATION))->SetFont(&fntButton_, FALSE);
	((CButton*)GetDlgItem(IDC_BUTTON_SU_TOOL))->SetFont(&fntButton_, FALSE);
	((CButton*)GetDlgItem(IDC_BUTTON_SU_OPTION))->SetFont(&fntButton_, FALSE);
	((CButton*)GetDlgItem(IDC_BUTTON_SU_CLOSE))->SetFont(&fntButton_, FALSE);

	reposbutton((CButton*)GetDlgItem(IDC_BUTTON_SU_AUTO_TEACHING));
	reposbutton((CButton*)GetDlgItem(IDC_BUTTON_SU_AUTO_CALIBRATION));
	reposbutton((CButton*)GetDlgItem(IDC_BUTTON_SU_TOOL));
	reposbutton((CButton*)GetDlgItem(IDC_BUTTON_SU_OPTION));
	reposbutton((CButton*)GetDlgItem(IDC_BUTTON_SU_CLOSE));

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

//메뉴 버튼 위치 변경
void CSetupMenuUserDlg::reposbutton(CButton* Cbuttn)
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

void CSetupMenuUserDlg::OnDestroy()
{
	fntButton_.DeleteObject();

	brhSetupMainUser_.DeleteObject();
	brhAutoTeachingButton_.DeleteObject();
	brhAutoCalibrationButton_.DeleteObject();
	brhToolButton_.DeleteObject();
	brhOptionButton_.DeleteObject();
	brhBackButton_.DeleteObject();

	if (pCanvasCE_)
	{
		delete pCanvasCE_;
		pCanvasCE_ = NULL;
	}

	CDialogListPage::OnDestroy();
}

void CSetupMenuUserDlg::OnPaint()
{
	CPaintDC dc(this); 

	if (pCanvasCE_)
	{
		pCanvasCE_->Draw(dc.m_hDC, dc.m_ps.rcPaint);
	}
}

HBRUSH CSetupMenuUserDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogListPage::OnCtlColor(pDC, pWnd, nCtlColor);

	if (nCtlColor == 4)
	{
		hbr = (HBRUSH)brhSetupMainUser_;
	}
	else if (nCtlColor == CTLCOLOR_BTN) 
	{
// 		int nBtnID = pWnd->GetDlgCtrlID();
// 		switch (nBtnID)
// 		{
// 		case IDC_BUTTON_SU_AUTO_TEACHING:
// 			hbr = (HBRUSH)brhAutoTeachingButton_;
// 			break;
// 		case IDC_BUTTON_SU_AUTO_CALIBRATION:
// 			hbr = (HBRUSH)brhAutoCalibrationButton_;
// 			break;
// 		case IDC_BUTTON_OPTION:
// 			hbr = (HBRUSH)brhOptionButton_;
// 			break;
// 		case IDC_BUTTON_CLOSE:
// 			hbr = (HBRUSH)brhBackButton_;
// 			break;
// 		default:
// 			hbr = (HBRUSH)brhSetupMainUser_;
// 			break;
// 		}
	}
	else 
	{
		pDC->SetBkMode( TRANSPARENT );
		hbr = (HBRUSH)brhSetupMainUser_;
	}

	return hbr;
}

void CSetupMenuUserDlg::OnBnClickedButtonSuClose()
{
	ASSERT(pWndParent_);
	pWndParent_->PostMessage(WM_SETUP, (WPARAM)SETUP_EXIT, (LPARAM)0);
}

void CSetupMenuUserDlg::OnBnClickedButtonSuAutoTeaching()
{
	ASSERT( pWndParent_ );
	pWndParent_->PostMessage( WM_SETUP, (WPARAM)SETUP_USERMODE_AUTOTEACH, (LPARAM)0 );
}

void CSetupMenuUserDlg::OnBnClickedButtonSuAutoCalibration()
{
	ASSERT( pWndParent_ );
	pWndParent_->PostMessage( WM_SETUP, (WPARAM)SETUP_USERMODE_AUTOCAL, (LPARAM)0 );
}

void CSetupMenuUserDlg::OnBnClickedButtonSuTool()
{
	ASSERT( pWndParent_ );
	pWndParent_->PostMessage( WM_SETUP, (WPARAM)SETUP_TOOL, (LPARAM)0 );
}

void CSetupMenuUserDlg::OnBnClickedButtonSuOption()
{
	ASSERT( pWndParent_ );
	pWndParent_->PostMessage( WM_SETUP, (WPARAM)SETUP_OPTION, (LPARAM)0 );
}

void CSetupMenuUserDlg::OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct)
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
	case IDC_BUTTON_SU_AUTO_TEACHING:
		dc.FillSolidRect(&rctBtn, pa::CLR_SETUP_TEACHING);		//Setting the Text Background color
		dc.SetBkColor(pa::CLR_SETUP_TEACHING);					//Setting the Text Background color
		break;

	case IDC_BUTTON_SU_AUTO_CALIBRATION:
		dc.FillSolidRect(&rctBtn, pa::CLR_SETUP_AUTOLOADER);	//Setting the Text Background color
		dc.SetBkColor(pa::CLR_SETUP_AUTOLOADER);				//Setting the Text Background color
		break;

	case IDC_BUTTON_SU_TOOL:
		dc.FillSolidRect(&rctBtn, pa::CLR_SETUP_TOOL);	//Setting the Text Background color
		dc.SetBkColor(pa::CLR_SETUP_TOOL);						//Setting the Text Background color
		break;

	case IDC_BUTTON_SU_OPTION:
		dc.FillSolidRect(&rctBtn, pa::CLR_SETUP_OPTION);	//Setting the Text Background color
		dc.SetBkColor(pa::CLR_SETUP_OPTION);					//Setting the Text Background color
		break;

	case IDC_BUTTON_SU_CLOSE:
		dc.FillSolidRect(&rctBtn, pa::CLR_BUTTON_BACK);
		dc.SetBkColor(pa::CLR_BUTTON_BACK);
		break;
	}

	int old = dc.SetBkMode(TRANSPARENT);
	dc.SetTextColor(RGB(0, 0, 0));							//Setting the Text Color
	dc.SetBkMode(old);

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
