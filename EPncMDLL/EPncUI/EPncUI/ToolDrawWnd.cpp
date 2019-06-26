// ToolDrawWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "ToolDrawWnd.h"
#include "SetupToolDlg.h"


// CToolDrawWnd

IMPLEMENT_DYNAMIC(CToolDrawWnd, CWnd)

CToolDrawWnd::CToolDrawWnd()
{
	pCanvas_ = NULL;
}

CToolDrawWnd::~CToolDrawWnd()
{
}

BOOL CToolDrawWnd::Create( CWnd* pParent, CRect rcWnd )
{
	return CWnd::Create( NULL, NULL, WS_CHILD|WS_VISIBLE, rcWnd, pParent, 0, NULL );
}

BEGIN_MESSAGE_MAP(CToolDrawWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
END_MESSAGE_MAP()

// CToolDrawWnd 메시지 처리기입니다.

int CToolDrawWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	CDC* pDC = GetDC();
	CRect rcWmd;
	GetClientRect( &rcWmd );

	pCanvas_ = new hcutil::CCanvasCE();
	ASSERT( pCanvas_ );
	pCanvas_->Create( this, pDC->GetSafeHdc(), rcWmd.Width(), rcWmd.Height(), RGB(250, 250, 250) );
	pCanvas_->GetCanvasCELayerMgr()->Add( TRUE, RGB(1, 1, 0) );
	pCanvas_->GetCanvasCELayerMgr()->Add( TRUE, RGB(1, 1, 0) );
	//pCanvas_->GetCanvasCELayerMgr()->Get(0)->LoadImageFormFile( NULL, CPoint(0,0), CSize(rcWmd.Width(), rcWmd.Height()) ); // background Image

	pCanvas2_ = new hcutil::CCanvasCE();
	ASSERT( pCanvas2_ );
	pCanvas2_->Create( this, pDC->GetSafeHdc(), rcWmd.Width(), rcWmd.Height(), RGB(250, 250, 250) );
	pCanvas2_->GetCanvasCELayerMgr()->Add( TRUE, RGB(1, 1, 0) );
	pCanvas2_->GetCanvasCELayerMgr()->Add( TRUE, RGB(1, 1, 0) );

	nObj_Pos[0] = rcWmd.Width() / (COL_NUM + 1);	
	nObj_Pos[1] = rcWmd.Height() / (ROW_NUM + 1);

	hPen.CreatePen( PS_SOLID, 2, RGB(0, 0, 0) );
	hBrh.CreateSolidBrush( RGB(250, 250, 250) );
	hBrhSel.CreateSolidBrush( RGB(128, 128, 220) );
	hBrhErr.CreateSolidBrush( RGB(220, 128, 128) );

	fntText_.CreateFont( 
		16, 0, 
		0, 0, FW_BOLD, //FW_NORMAL, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") ); //_T("MS Sans Serif") );

	ReleaseDC( pDC );
	pDC = NULL;

	draw_Layout();

	return 0;
}

void CToolDrawWnd::OnDestroy()
{
	if( pCanvas_ ) {
		delete pCanvas_;
		pCanvas_ = NULL;
	}

	if( pCanvas2_ ) {
		delete pCanvas2_;
		pCanvas2_ = NULL;
	}

	fntText_.DeleteObject();
	hPen.DeleteObject();
	hBrh.DeleteObject();
	hBrhSel.DeleteObject();
	hBrhErr.DeleteObject();

	CWnd::OnDestroy();
}

void CToolDrawWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting

	if( pCanvas_ ) {
		pCanvas_->Draw( dc.m_hDC, dc.m_ps.rcPaint );
	}
}

void CToolDrawWnd::draw_Layout()
{
	hcutil::CCanvasCELayer* pLayer = pCanvas_->GetCanvasCELayerMgr()->Get( 0 );

	pLayer->FillSolidRect( 0, 0, pCanvas_->GetWidth(), pCanvas_->GetHeight(), RGB(32, 32, 32) );

	pLayer->FillSolidRect( 2, 2, pCanvas_->GetWidth()-4, pCanvas_->GetHeight()-4, RGB(250, 250, 250) );
}

void CToolDrawWnd::draw_object()
{
	static CRect rcPrev;
	CString strErrMsg[ROW_NUM][COL_NUM];
	BOOL bisError[ROW_NUM][COL_NUM];

	int nCurSel = ((CSetupToolDlg*)GetParent())->GetCurSel();
	int CurSelMatrix[ROW_NUM][COL_NUM];
	int CurrentToolMatrix[ROW_NUM][COL_NUM];

	int p = nCurSel / ROW_NUM;
	int q = nCurSel % ROW_NUM;

	int nCurrentTool = pa::PPAStatus->GetPAStatus()->nCurrentToolNo - 1;

	for (int i = 0; i < ROW_NUM; i++)
	{
		for (int j = 0; j < COL_NUM; j++)
		{
			CurrentToolMatrix[i][j] = 0;
		}
	}

	int k = nCurrentTool / ROW_NUM;
	int r = nCurrentTool % ROW_NUM;

 	if (nCurrentTool != -1)
 	{
		CurrentToolMatrix[r][k] = 1;
 	}

	int nObject_Diameter = 20;
	int nObject_Sel_Diameter = 23;

	for (int i = 0; i < ROW_NUM; i++)
	{
		for (int j = 0; j < COL_NUM; j++)
		{
			rcObj[i][j].left	= nObj_Pos[0]*(j + 1) - nObject_Diameter;
			rcObj[i][j].top	= nObj_Pos[1]*(i + 1) - nObject_Diameter;
			rcObj[i][j].right	= nObj_Pos[0]*(j + 1) + nObject_Diameter;
			rcObj[i][j].bottom	= nObj_Pos[1]*(i + 1) + nObject_Diameter;

			rcObjSel[i][j].left	= (rcObj[i][j].left + rcObj[i][j].right) / 2 -nObject_Sel_Diameter;
			rcObjSel[i][j].top	= nObj_Pos[1]*(i + 1) - nObject_Sel_Diameter;
			rcObjSel[i][j].right	= (rcObj[i][j].left + rcObj[i][j].right) / 2 + nObject_Sel_Diameter;
			rcObjSel[i][j].bottom	= nObj_Pos[1]*(i + 1)+ nObject_Sel_Diameter;

			rcText[i][j].left	= rcObj[i][j].left;
			rcText[i][j].top	= rcObj[i][j].top;
			rcText[i][j].right	= rcObj[i][j].right;
			rcText[i][j].bottom = rcObj[i][j].bottom;

			rcText2[i][j].left	= rcObj[i][j].right + 5;
			rcText2[i][j].top	= rcObj[i][j].bottom - 20;
			rcText2[i][j].right	= rcObj[i][j].right + 55;
			rcText2[i][j].bottom = rcObj[i][j].bottom ;
		}
	}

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

	for (int i = 0; i < ROW_NUM; i++)
	{
		for (int j = 0; j < COL_NUM; j++)
		{
			if (CurrentToolMatrix[i][j] == 1)
			{
				pOldPen = (CPen *)pLayer->SelectObject( &hPen );
				pOldBrh = (CBrush *)pLayer->SelectObject( &hBrh );
				pLayer->Ellipse( &rcObjSel[i][j] );
			}
		}
	}

	for (int i = 0; i < ROW_NUM; i++)
	{
		for (int j = 0; j < COL_NUM; j++)
		{
			CurSelMatrix[i][j] = 0;
		}
	}

	if (nCurSel != -1)
	{
		CurSelMatrix[q][p] = 1;
	}

	for (int i = 0; i < ROW_NUM; i++)
	{
		for (int j = 0; j < COL_NUM; j++)
		{
			if (!((CSetupToolDlg*)GetParent())->GetToolErrMsg(i + j*ROW_NUM).IsEmpty())
			{
				strErrMsg[i][j] = ((CSetupToolDlg*)GetParent())->GetToolErrMsg(i + j*ROW_NUM);
			}
			else
			{
				strErrMsg[i][j] = _T("           ");
			}
			bisError[i][j] = ((CSetupToolDlg*)GetParent())->GetToolErrStatus(i + j*ROW_NUM);
		}
	}

	for (int i = 0; i < ROW_NUM; i++)
	{
		for (int j = 0; j < COL_NUM; j++)
		{
			if (CurSelMatrix[i][j] != 1)
			{
				if (bisError[i][j] == TRUE)
				{
					pOldBrh = (CBrush*)pLayer->SelectObject( &hBrhErr );
					pLayer->Ellipse( &rcObj[i][j] );
				}

				else
				{
					pOldBrh = (CBrush*)pLayer->SelectObject( &hBrh );
					pLayer->Ellipse( &rcObj[i][j] );
				}
			}
			else
			{
				pOldBrh = (CBrush*)pLayer->SelectObject( &hBrhSel );
				pLayer->Ellipse( &rcObj[i][j] );
			}
		}
	}

	CString strToolName[ROW_NUM][COL_NUM];
	pLayer->SetTextColor(RGB(0, 0, 0));
	pLayer->SetBkMode(TRANSPARENT);
	
	for (int i = 0; i < ROW_NUM; i++)
	{
		for (int j = 0; j < COL_NUM; j++)
		{
			strToolName[i][j].Format(_T("T%d"), i + j * ROW_NUM + 1 );
			pLayer->DrawText( strToolName[i][j], &rcText[i][j], DT_SINGLELINE|DT_CENTER|DT_VCENTER );
		}
	}

	pLayer = pCanvas_->GetCanvasCELayerMgr()->Get(0);
	pOldFont = (CFont*)pLayer->SelectObject( &fntText_ );

	for (int i = 0; i < ROW_NUM; i++)
	{
		for (int j = 0; j < COL_NUM; j++)
		{
			pLayer->SetTextColor(RGB(190, 64, 64));
			pLayer->DrawText( strErrMsg[i][j], &rcText2[i][j], DT_SINGLELINE|DT_LEFT|DT_VCENTER );
		    pLayer->Update(&rcText2[i][j], FALSE);
		}
	}

	pLayer->SelectObject( pOldPen );
	pLayer->SelectObject( pOldBrh );
	pLayer->SelectObject( pOldFont );

	CRect rcTemp = rcPrev;
	rcTemp.InflateRect( 2, 2, 2, 2 );
	InvalidateRect( rcTemp );
	rcTemp.InflateRect( 2, 2, 2, 2 );
	InvalidateRect( rcTemp );

	Invalidate(TRUE);
}

void CToolDrawWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	for (int i = 0; i < ROW_NUM; i++)
	{
		for (int j = 0; j < COL_NUM; j++)
		{
			if (point.x > rcObj[i][j].left - 20 && point.x < rcText[i][j].right + 20 && point.y > rcObj[i][j].top - 20 && point.y < rcText[i][j].bottom + 20)
			{
				int Cursel = i + j * ROW_NUM;
				((CSetupToolDlg*)GetParent())->RedrawListBox(Cursel);
				draw_object();
			}
		}
	}

	CWnd::OnLButtonDown(nFlags, point);
}