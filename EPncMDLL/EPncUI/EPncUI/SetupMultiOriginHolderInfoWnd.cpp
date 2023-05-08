// SetupMultiOriginHolderInfoWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "SetupMultiOriginHolderInfoWnd.h"


// CSetupMultiOriginHolderInfoWnd

IMPLEMENT_DYNAMIC(CSetupMultiOriginHolderInfoWnd, CWnd)

CSetupMultiOriginHolderInfoWnd::CSetupMultiOriginHolderInfoWnd()
{

}

CSetupMultiOriginHolderInfoWnd::~CSetupMultiOriginHolderInfoWnd()
{
}

BOOL CSetupMultiOriginHolderInfoWnd::Create(CWnd* pParent, CRect rcWnd, TCHAR *pFilename)
{
	strFilepath_.Format(_T("%s\\%s"), RESOURCE_2_PATH, pFilename);
	return CWnd::Create(NULL, NULL, WS_CHILD|WS_VISIBLE, rcWnd, pParent, 0, NULL);
}

//////////////////////////////////////////////////////////////////////////

BEGIN_MESSAGE_MAP(CSetupMultiOriginHolderInfoWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_PAINT()
END_MESSAGE_MAP()

//////////////////////////////////////////////////////////////////////////
// CSetupMultiOriginHolderInfoWnd 메시지 처리기입니다.
//////////////////////////////////////////////////////////////////////////

int CSetupMultiOriginHolderInfoWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	create_canvas();

	return 0;
}

void CSetupMultiOriginHolderInfoWnd::OnDestroy()
{
	delete_canvas();

	CWnd::OnDestroy();
}

void CSetupMultiOriginHolderInfoWnd::create_canvas()
{
	CDC* pDC = GetDC();
	CRect rcWnd; 
	GetClientRect(&rcWnd);

	pCanvasCE_ = new hcutil::CCanvasCE(); 
	ASSERT(pCanvasCE_);
	pCanvasCE_->Create(this, pDC->GetSafeHdc(), rcWnd.Width(), rcWnd.Height(), RGB(1, 1, 0));
	int nBackgdnIndex	= pCanvasCE_->GetCanvasCELayerMgr()->Add(TRUE, RGB(1, 1, 0));

	pCanvasCE_->GetCanvasCELayerMgr()->Get(0)->LoadImageFormFile(
		strFilepath_, 
		CPoint(0, 0), 
		CSize(pCanvasCE_->GetWidth(), pCanvasCE_->GetHeight()));

	ReleaseDC(pDC);
	pDC = NULL;
}

void CSetupMultiOriginHolderInfoWnd::delete_canvas()
{
	if (pCanvasCE_)
	{
		delete pCanvasCE_; 
		pCanvasCE_ = NULL;
	}
}

void CSetupMultiOriginHolderInfoWnd::OnPaint()
{
	CPaintDC dc(this);

	if (pCanvasCE_)
	{
		pCanvasCE_->Draw(dc.GetSafeHdc(), dc.m_ps.rcPaint);
	}
}

