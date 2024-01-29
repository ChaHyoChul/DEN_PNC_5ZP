// ToolDrawIndexWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "ToolDrawIndexWnd.h"

// CToolDrawIndexWnd

IMPLEMENT_DYNAMIC(CToolDrawIndexWnd, CWnd)

CToolDrawIndexWnd::CToolDrawIndexWnd()
{
	strFilepath_.Format(_T("%s\\%s"), RESOURCE_2_PATH, _T("tool_status_explain.bmp"));
	pCanvas_ = NULL;
}

CToolDrawIndexWnd::~CToolDrawIndexWnd()
{
}

BOOL CToolDrawIndexWnd::Create( CWnd* pParent, CRect rcWnd )
{
	return CWnd::Create( NULL, NULL, WS_CHILD|WS_VISIBLE, rcWnd, pParent, 0, NULL );
}

BEGIN_MESSAGE_MAP(CToolDrawIndexWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_PAINT()
END_MESSAGE_MAP()

// CToolDrawIndexWnd 메시지 처리기입니다.

// int CToolDrawIndexWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
// {
// 	if (CWnd::OnCreate(lpCreateStruct) == -1)
// 		return -1;
// 
// 	CDC* pDC = GetDC();
// 	CRect rcWmd;
// 	GetClientRect( &rcWmd );
// 
// 	pCanvas_ = new hcutil::CCanvasCE();
// 	ASSERT( pCanvas_ );
// 	pCanvas_->Create( this, pDC->GetSafeHdc(), rcWmd.Width(), rcWmd.Height(), RGB(250, 250, 250) );
// 	pCanvas_->GetCanvasCELayerMgr()->Add( TRUE, RGB(1, 1, 0) );
// 	pCanvas_->GetCanvasCELayerMgr()->Add( TRUE, RGB(1, 1, 0) );
// 
// 	nObj_Pos[0] = rcWmd.Width() / 3;	
// 	nObj_Pos[1] = rcWmd.Height() / 6;
// 	
// 	fntText_.CreateFont( 
// 		20, 0, 
// 		0, 0, FW_BOLD, //FW_NORMAL, 
// 		FALSE, FALSE, FALSE, 
// 		ANSI_CHARSET, 
// 		OUT_DEFAULT_PRECIS, 
// 		CLIP_DEFAULT_PRECIS, 
// 		DEFAULT_QUALITY, 
// 		DEFAULT_PITCH, _T("Arial") ); //_T("MS Sans Serif") );
// 
// 	hPen.CreatePen( PS_SOLID, 2, RGB(0, 0, 0) );
// 	hBrh.CreateSolidBrush( RGB(250, 250, 250) );
// 	hBrhSel.CreateSolidBrush( RGB(128, 128, 220) );
// 	hBrhErr.CreateSolidBrush( RGB(220, 128, 128) );
// 
// 	ReleaseDC( pDC );
// 	pDC = NULL;
// 
// 	draw_Layout();
// 	draw_object();
// 
// 	return 0;
// }
int CToolDrawIndexWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	CDC* pDC = GetDC();
	CRect rcWnd;
	GetClientRect( &rcWnd );

	pCanvas_ = new hcutil::CCanvasCE();
	ASSERT( pCanvas_ );
	pCanvas_->Create( this, pDC->GetSafeHdc(), rcWnd.Width(), rcWnd.Height(), RGB(250, 250, 250) );
						int nBackgndIndex = pCanvas_->GetCanvasCELayerMgr()->Add(TRUE, RGB(1, 1, 0));

	pCanvas_->GetCanvasCELayerMgr()->Get(0)->LoadImageFormFile(
		strFilepath_, 
		CPoint(0, 0), 
		CSize(pCanvas_->GetWidth(), pCanvas_->GetHeight()));

	ReleaseDC( pDC );
	pDC = NULL;

	return 0;
}

// void CToolDrawIndexWnd::OnDestroy()
// {
// 	if( pCanvas_ ) {
// 		delete pCanvas_;
// 		pCanvas_ = NULL;
// 	}
// 
// 	fntText_.DeleteObject();
// 
// 	hPen.DeleteObject();
// 	hBrh.DeleteObject();
// 	hBrhSel.DeleteObject();
// 	hBrhErr.DeleteObject();
// 
// 	CWnd::OnDestroy();
// }

void CToolDrawIndexWnd::OnDestroy()
{
	if( pCanvas_ ) {
		delete pCanvas_;
		pCanvas_ = NULL;
	}

	CWnd::OnDestroy();
}

void CToolDrawIndexWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting

	if( pCanvas_ ) {
		pCanvas_->Draw( dc.m_hDC, dc.m_ps.rcPaint );
	}
}

void CToolDrawIndexWnd::draw_Layout()
{
	hcutil::CCanvasCELayer* pLayer = pCanvas_->GetCanvasCELayerMgr()->Get( 0 );

	pLayer->FillSolidRect( 0, 0, pCanvas_->GetWidth(), pCanvas_->GetHeight(), pa::CLR_SETUP_TOOL );

	pLayer->FillSolidRect( 2, 2, pCanvas_->GetWidth()-4, pCanvas_->GetHeight()-4, pa::CLR_SETUP_TOOL );
}

void CToolDrawIndexWnd::draw_object()
{
	static CRect rcPrev;
	int nObject_Diameter = 13;
	int nObject_Diameter_sel = 9;

	for (int i = 0; i < 3; i++)
	{
		rcObj[i].left = nObj_Pos[0] - nObject_Diameter;
		rcObj[i].top = nObj_Pos[1] * ( 2 * i + 1 ) - nObject_Diameter;
		rcObj[i].right = nObj_Pos[0] + nObject_Diameter;
		rcObj[i].bottom = nObj_Pos[1] * ( 2 * i + 1 ) + nObject_Diameter;

		rcText[i].left = nObj_Pos[0] * 2 - 40;
		rcText[i].top = nObj_Pos[1] * ( 2 * i + 1 ) - 12;
		rcText[i].right = nObj_Pos[0] * 2 + 40;
		rcText[i].bottom = nObj_Pos[1] * ( 2 * i + 1 ) + 12;
	}

	rcObjSel.left = nObj_Pos[0] - nObject_Diameter_sel;
	rcObjSel.top = nObj_Pos[1] - nObject_Diameter_sel;
	rcObjSel.right = nObj_Pos[0] + nObject_Diameter_sel;
	rcObjSel.bottom = nObj_Pos[1] + nObject_Diameter_sel;

	//////////////////////////////////////////////////////////////////////////
	hcutil::CCanvasCELayer	*pLayer = pCanvas_->GetCanvasCELayerMgr()->Get(1);
	//////////////////////////////////////////////////////////////////////////

	pLayer->Clear( FALSE );

	CPen *pOldPen = NULL;
	CBrush *pOldBrh;
	CFont *pOldFont;

	//pOldBrh = (CBrush*)pLayer->SelectObject( &hBrh );
	pOldFont = (CFont*)pLayer->SelectObject( &fntText_ );

	pOldPen = (CPen *)pLayer->SelectObject( &hPen );
	pOldBrh = (CBrush*)pLayer->SelectObject( &hBrh );
	pLayer->Ellipse( &rcObj[0] );
	pLayer->Ellipse( &rcObjSel );

	pOldBrh = (CBrush*)pLayer->SelectObject( &hBrhSel );
	pLayer->Ellipse( &rcObj[1] );

	pOldBrh = (CBrush*)pLayer->SelectObject( &hBrhErr );
	pLayer->Ellipse( &rcObj[2] );

	pLayer->SetTextColor(RGB(0, 0, 0));
	pLayer->SetBkMode(TRANSPARENT);

	CString strText[3];
	strText[0].Format(_T("Current"));
	strText[1].Format(_T("Selected"));
	strText[2].Format(_T("Error"));

	pLayer = pCanvas_->GetCanvasCELayerMgr()->Get(0);
	pOldFont = (CFont*)pLayer->SelectObject( &fntText_ );

	for (int i = 0; i < 3; i++)
	{
		pLayer->DrawText( strText[i], &rcText[i], DT_SINGLELINE|DT_CENTER|DT_VCENTER );
	}

	pLayer->SelectObject( pOldPen );
	pLayer->SelectObject( pOldBrh );
	pLayer->SelectObject( pOldFont );

	CRect rcTemp = rcPrev;
	rcTemp.InflateRect( 2, 2, 2, 2 );
	InvalidateRect( rcTemp );
	//rcTemp = rcObj;
	rcTemp.InflateRect( 2, 2, 2, 2 );
	InvalidateRect( rcTemp );

	Invalidate(TRUE);
}
