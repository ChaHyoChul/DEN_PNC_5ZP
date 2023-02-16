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
	CRect rcWnd;
	GetClientRect( &rcWnd );

	pCanvas_ = new hcutil::CCanvasCE();
	ASSERT( pCanvas_ );
	pCanvas_->Create( this, pDC->GetSafeHdc(), rcWnd.Width(), rcWnd.Height(), RGB(250, 250, 250) );
	pCanvas_->GetCanvasCELayerMgr()->Add( TRUE, RGB(1, 1, 0) );
	pCanvas_->GetCanvasCELayerMgr()->Add( TRUE, RGB(1, 1, 0) );

	hPen.CreatePen( PS_SOLID, 2, RGB(0, 0, 0) );
	hBrh.CreateSolidBrush( RGB(250, 250, 250) );
	hBrhSel.CreateSolidBrush( RGB(128, 128, 220) );
	hBrhErr.CreateSolidBrush( RGB(220, 128, 128) );

	fntText_.CreateFont( 
		16, 0, 
		0, 0, FW_NORMAL, //FW_BOLD, //FW_NORMAL, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") ); //_T("MS Sans Serif") );

	fntErrMsg_.CreateFont( 
		14, 0, 
		0, 0, FW_THIN, //FW_BOLD, //FW_NORMAL, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("MS Sans Serif") );

	ReleaseDC( pDC );
	pDC = NULL;

	// 각 Tool 위치 및 메시지 출력 위치를 초기화 한다 
	pa::PUIToolPocketAutoTeaching->InitToolPocketLayout(rcWnd);

	draw_Layout();

	return 0;
}

void CToolDrawWnd::OnDestroy()
{
	if( pCanvas_ ) {
		delete pCanvas_;
		pCanvas_ = NULL;
	}

	fntText_.DeleteObject();
	fntErrMsg_.DeleteObject();
	hPen.DeleteObject();
	hBrh.DeleteObject();
	hBrhSel.DeleteObject();
	hBrhErr.DeleteObject();

	CWnd::OnDestroy();
}

void CToolDrawWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting

	if( pCanvas_ ) 
	{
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
	CString strErrMsg[pa::MAX_TOOL_NUM];
	CString strToolName;
	BOOL	bIsError[pa::MAX_TOOL_NUM];
	
	int		nToolNum = pa::PUIToolPocketAutoTeaching->GetToolNum();
	int		nCurSel = ((CSetupToolDlg*)GetParent())->GetCurSel();
	int		nCurrentTool = pa::PPAStatus->GetPAStatus()->nCurrentToolNo - 1;

	hcutil::CCanvasCELayer* pLayer = pCanvas_->GetCanvasCELayerMgr()->Get(1);
	pLayer->Clear(FALSE);

	COLORREF oldTextColor;
	CPen* pOldPen = NULL;
	CBrush* pOldBrh = NULL;
	CFont* pOldFont = NULL;
	int oldBkMode;
	
	oldBkMode = pLayer->SetBkMode(TRANSPARENT);
	pOldFont = (CFont*)pLayer->SelectObject(&fntText_);
	pOldPen = (CPen*)pLayer->SelectObject(&hPen);
	oldTextColor = pLayer->SetTextColor(RGB(0, 0, 0));

	if (nCurrentTool != -1) 
	{
		pOldPen = (CPen*)pLayer->SelectObject(&hPen);
		pOldBrh = (CBrush*)pLayer->SelectObject(&hBrh);
		pLayer->Ellipse(&pa::PUIToolPocketAutoTeaching->GetToolSelPos(nCurrentTool));
	}
	
	for (int i = 0; i<nToolNum; i++)
	{
		if (!((CSetupToolDlg*)GetParent())->GetToolErrMsg(i).IsEmpty())
		{
			strErrMsg[i] = ((CSetupToolDlg*)GetParent())->GetToolErrMsg(i);
		}
		else 
		{
			strErrMsg[i].Format(_T("           \r\n           "));
		}
		bIsError[i] = ((CSetupToolDlg*)GetParent())->GetToolErrStatus(i);
	}

	for (int i = 0; i<nToolNum; i++)
	{
		if (i == nCurSel)
		{
			pOldBrh = (CBrush*)pLayer->SelectObject(&hBrhSel);
		}
		else 
		{
			if (bIsError[i])
			{
				pOldBrh = (CBrush*)pLayer->SelectObject(&hBrhErr);
			}
			else 
			{
				pOldBrh = (CBrush*)pLayer->SelectObject(&hBrh);
			}
		}
		pLayer->Ellipse(&pa::PUIToolPocketAutoTeaching->GetToolPos(i));	

		strToolName.Format(_T("T%d"), i+1);
		pLayer->DrawText(strToolName, pa::PUIToolPocketAutoTeaching->GetToolPos(i), DT_SINGLELINE|DT_CENTER|DT_VCENTER);
	}

	pLayer->SelectObject(&fntErrMsg_);

	for (int i = 0; i<nToolNum; i++)
	{
		if (bIsError[i])
		{
			pLayer->SetTextColor(RGB(220, 32, 32));
			pLayer->DrawText(
				strErrMsg[i], 
				&pa::PUIToolPocketAutoTeaching->GetToolErrorMegPos(i), 
				DT_LEFT|DT_VCENTER);
			pLayer->Update(pa::PUIToolPocketAutoTeaching->GetToolErrorMegPos(i), FALSE);
		}
		else
		{
			pLayer->Clear(pa::PUIToolPocketAutoTeaching->GetToolErrorMegPos(i), FALSE);
		}
	}

	pLayer->SetTextColor(oldTextColor);
	pLayer->SetBkMode(oldBkMode);
	pLayer->SelectObject(pOldPen);
	pLayer->SelectObject(pOldBrh);
	pLayer->SelectObject(pOldFont);

	Invalidate(FALSE);
}

void CToolDrawWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	int nToolNum = pa::PUIToolPocketAutoTeaching->GetToolNum();

	for (int i = 0; i<nToolNum; i++)
	{
		CRect rc = pa::PUIToolPocketAutoTeaching->GetToolPos(i);

		if (point.x > rc.left-20 && 
			point.x < rc.right+20 && 
			point.y > rc.top-20 &&
			point.y < rc.bottom+20)
		{
			int cur_sel = i;
			((CSetupToolDlg*)GetParent())->RedrawListBox(cur_sel);
			draw_object();
		}
	}

	CWnd::OnLButtonDown(nFlags, point);
}
