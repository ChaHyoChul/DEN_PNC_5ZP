// SetupAutoLoaderManualPage2Dlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "SetupAutoLoaderManualPage2Dlg.h"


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
}

void CSetupAutoLoaderManualPage2Dlg::StartPageWork()
{

}

void CSetupAutoLoaderManualPage2Dlg::StopPageWork()
{

}

void CSetupAutoLoaderManualPage2Dlg::UpdatePage()
{

}

//////////////////////////////////////////////////////////////////////////

BEGIN_MESSAGE_MAP(CSetupAutoLoaderManualPage2Dlg, CDialogListPage)
	ON_WM_DESTROY()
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

// 	hcutil::reposbutton((CButton*)GetDlgItem(IDC_BUTTON1), this, &recbutton, &CUIrectSALM);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CSetupAutoLoaderManualPage2Dlg::OnDestroy()
{
	CDialogListPage::OnDestroy();
}
