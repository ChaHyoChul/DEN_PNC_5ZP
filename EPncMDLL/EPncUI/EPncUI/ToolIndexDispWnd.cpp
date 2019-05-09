// ToolIndexDispWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "ToolIndexDispWnd.h"


// CToolIndexDispWnd

IMPLEMENT_DYNAMIC(CToolIndexDispWnd, CWnd)

CToolIndexDispWnd::CToolIndexDispWnd()
{
	clrBackground = RGB(240, 240, 240);
}

CToolIndexDispWnd::~CToolIndexDispWnd()
{
}


BEGIN_MESSAGE_MAP(CToolIndexDispWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_PAINT()
END_MESSAGE_MAP()

// CToolIndexDispWnd 메시지 처리기입니다.

BOOL CToolIndexDispWnd::Create( CWnd* pWndParent, CRect& rcWnd, int nID )
{
	return CWnd::Create( NULL, NULL, WS_VISIBLE | WS_CHILD, rcWnd, pWndParent, nID, NULL );
}

int CToolIndexDispWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	CDC*	pDC = GetDC();
	CRect	rcWnd;
	GetClientRect( &rcWnd );

	pCanvasCE_ = new hcutil::CCanvasCE();

	ASSERT( pCanvasCE_ );

	pCanvasCE_->Create( this, pDC->GetSafeHdc(), rcWnd.Width(), rcWnd.Height(), RGB(1, 1, 0) );

	int i0 = pCanvasCE_->GetCanvasCELayerMgr()->Add( TRUE, RGB(1, 1, 0) );	// background
	int i1 = pCanvasCE_->GetCanvasCELayerMgr()->Add( TRUE, RGB(1, 1, 0) );	// value

	pCanvasCE_->GetCanvasCELayerMgr()->Get(0)->SetIsDrawing( TRUE );
	pCanvasCE_->GetCanvasCELayerMgr()->Get(1)->SetIsDrawing( TRUE );

	ReleaseDC( pDC );

	calcLayout();

	drawBackground();

	fntText_.CreateFont( 
		18, 0, 
		0, 0, FW_BOLD, //FW_NORMAL, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") );

	return 0;
}

void CToolIndexDispWnd::OnDestroy()
{
	if ( pCanvasCE_ )
	{
		delete pCanvasCE_;
		pCanvasCE_ = NULL;
	}

	fntText_.DeleteObject();

	CWnd::OnDestroy();
}

void CToolIndexDispWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting

	if( pCanvasCE_ ) {
		pCanvasCE_->Draw( dc.GetSafeHdc(), dc.m_ps.rcPaint );
	}
}

void CToolIndexDispWnd::calcLayout()
{
	CRect	rcWnd;

	GetClientRect( &rcWnd );

	int		nTime = (int)( rcWnd.Width() / 4 );

	rcToolNumber_ = rcWnd;
	rcToolNumber_.right = nTime;

	rcUsageTime_ = rcWnd;
	rcUsageTime_.left = nTime;
	rcUsageTime_.right= rcUsageTime_.left + 2 * nTime;

	rcBackupTool_ = rcWnd;
	rcBackupTool_.left = rcUsageTime_.right;
	rcBackupTool_.right = rcBackupTool_.left + nTime;

	rcToolNumber_.DeflateRect( 2, 2, 1, 2 );
	rcUsageTime_.DeflateRect( 2, 2, 1, 2 );
	rcBackupTool_.DeflateRect( 2, 2, 2, 2 );
}

void CToolIndexDispWnd::drawBackground()
{
	hcutil::CCanvasCELayer* pLayer = pCanvasCE_->GetCanvasCELayerMgr()->Get( 0 );

	pLayer->FillSolidRect( 0, 0, pCanvasCE_->GetWidth(), pCanvasCE_->GetHeight(), RGB(32, 32, 32) );

	pLayer->FillSolidRect( &rcToolNumber_, clrBackground );
	pLayer->FillSolidRect( &rcUsageTime_, clrBackground );
	pLayer->FillSolidRect( &rcBackupTool_, clrBackground );
}

void CToolIndexDispWnd::drawText()
{
	hcutil::CCanvasCELayer* pLayer = pCanvasCE_->GetCanvasCELayerMgr()->Get( 0 );
	int nPrevBkMode = pLayer->SetBkMode( TRANSPARENT );
	COLORREF	clrPrev = pLayer->SetTextColor( RGB(0, 0, 0) );
	CFont		*pOldFont = (CFont*)pLayer->SelectObject( &fntText_ );

	CString strToolNum;
	CString strUsageTime;
	CString strBackupTool;

	strToolNum.Format(_T("Tool #"));
	strUsageTime.Format(_T("Usage Time"));
	strBackupTool.Format(_T("Backup Tool"));

	pLayer->DrawText( strToolNum, &rcToolNumber_, DT_SINGLELINE | DT_CENTER | DT_VCENTER );
	pLayer->DrawText( strUsageTime, &rcUsageTime_, DT_SINGLELINE | DT_CENTER | DT_VCENTER );
	pLayer->DrawText( strBackupTool, &rcBackupTool_, DT_SINGLELINE | DT_CENTER | DT_VCENTER );

	pLayer->SetBkMode( nPrevBkMode );
	pLayer->SetTextColor( clrPrev );
	pLayer->SelectObject( pOldFont );

	Invalidate( FALSE );
}