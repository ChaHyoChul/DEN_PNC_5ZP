// SetupAutoLoaderManualPage1Dlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "SetupAutoLoaderManualPage1Dlg.h"


// CSetupAutoLoaderManualPage1Dlg 대화 상자입니다.

IMPLEMENT_DYNCREATE(CSetupAutoLoaderManualPage1Dlg, CDialogListPage)

CSetupAutoLoaderManualPage1Dlg::CSetupAutoLoaderManualPage1Dlg(CWnd* pParent /*=NULL*/)
	: CDialogListPage(CSetupAutoLoaderManualPage1Dlg::IDD, pParent)
{

}

CSetupAutoLoaderManualPage1Dlg::~CSetupAutoLoaderManualPage1Dlg()
{
}

void CSetupAutoLoaderManualPage1Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogListPage::DoDataExchange(pDX);
}

//////////////////////////////////////////////////////////////////////////

void CSetupAutoLoaderManualPage1Dlg::StartPageWork()
{

}

void CSetupAutoLoaderManualPage1Dlg::StopPageWork()
{

}

void CSetupAutoLoaderManualPage1Dlg::UpdatePage()
{

}

//////////////////////////////////////////////////////////////////////////
BEGIN_MESSAGE_MAP(CSetupAutoLoaderManualPage1Dlg, CDialogListPage)
	ON_WM_DESTROY()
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
	CRect	recbutton; 
	GetClientRect( &CUIrectSALM );
	MoveWindow(0,0,895, 457);
	GetClientRect( &rcTemp );

//	hcutil::reposbutton((CButton*)GetDlgItem(IDC_BUTTON1), this, &recbutton, &CUIrectSALM);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CSetupAutoLoaderManualPage1Dlg::OnDestroy()
{
	CDialogListPage::OnDestroy();
}
