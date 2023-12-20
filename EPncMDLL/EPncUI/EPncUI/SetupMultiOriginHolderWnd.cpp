// SetupMultiOriginHolderWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "SetupMultiOriginHolderWnd.h"


// CSetupMultiOriginHolderWnd

IMPLEMENT_DYNAMIC(CSetupMultiOriginHolderWnd, CWnd)

CSetupMultiOriginHolderWnd::CSetupMultiOriginHolderWnd()
{
	bIsEnable_ = TRUE;
	gcode_index_ = 0;

	clrAbutmentState_[NOTSELECTED]	= RGB(180, 180, 180);
	clrAbutmentState_[SELECTED]		= RGB(255, 128, 64);
	clrAbutmentState_[WORKING]		= RGB(64, 255, 64);
	clrAbutmentState_[COMPLETE]		= RGB(64, 64, 255);
}

CSetupMultiOriginHolderWnd::~CSetupMultiOriginHolderWnd()
{
}

BOOL CSetupMultiOriginHolderWnd::Create(CWnd* pParent, CRect rcWnd)
{
	return CWnd::Create(NULL, NULL, WS_VISIBLE|WS_CHILD, rcWnd, pParent, 0, NULL);
}

//////////////////////////////////////////////////////////////////////////

BEGIN_MESSAGE_MAP(CSetupMultiOriginHolderWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
END_MESSAGE_MAP()

// CSetupMultiOriginHolderWnd 메시지 처리기입니다.

int CSetupMultiOriginHolderWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	
	create_canvas();

	create_font();

	return 0;
}

void CSetupMultiOriginHolderWnd::OnDestroy()
{
	delete_font();
	
	delete_canvas();

	CWnd::OnDestroy();
}

void CSetupMultiOriginHolderWnd::create_canvas()
{
	CDC* pDC = GetDC();
	CRect rcWnd; 
	GetClientRect(&rcWnd);

	pCanvasCE_ = new hcutil::CCanvasCE(); 
	ASSERT(pCanvasCE_);
	pCanvasCE_->Create(this, pDC->GetSafeHdc(), rcWnd.Width(), rcWnd.Height(), RGB(1, 1, 0));
	int nBackgdnIndex	= pCanvasCE_->GetCanvasCELayerMgr()->Add(TRUE, RGB(1, 1, 0));
	int nStateIndex		= pCanvasCE_->GetCanvasCELayerMgr()->Add(TRUE, RGB(1, 1, 0));

	ReleaseDC(pDC);
	pDC = NULL;
}

void CSetupMultiOriginHolderWnd::delete_canvas()
{
	if (pCanvasCE_)
	{
		delete pCanvasCE_; 
		pCanvasCE_ = NULL;
	}
}

void CSetupMultiOriginHolderWnd::create_font()
{
	fntIndex_.CreateFont( 
		14, 0, 
		0, 0, FW_BOLD,
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("MS Sans Serif") );
}

void CSetupMultiOriginHolderWnd::delete_font()
{
	fntIndex_.DeleteObject();
}

//////////////////////////////////////////////////////////////////////////

void CSetupMultiOriginHolderWnd::OnPaint()
{
	CPaintDC dc(this);

	if (pCanvasCE_)
	{
		pCanvasCE_->Draw(dc.GetSafeHdc(), dc.m_ps.rcPaint);
	}
}

void CSetupMultiOriginHolderWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	if (bIsEnable_ == TRUE && pMOD_) 
	{
		EM_ABUTMENT_STATE state = NOTSELECTED;

		for (int i = 0; i<pMOD_->nNumAbutment; i++)
		{
			int gcode_no = pMOD_->hMultiOrigin[gcode_index_].nGcode;
// 			CRect rcTemp(pMOD_->hMultiOrigin[gcode_index_].nAbutmentArea[i][0], 
// 						 pMOD_->hMultiOrigin[gcode_index_].nAbutmentArea[i][1], 
// 						 pMOD_->hMultiOrigin[gcode_index_].nAbutmentArea[i][2], 
// 						 pMOD_->hMultiOrigin[gcode_index_].nAbutmentArea[i][3]);

			CRect rcTemp = rcAbutment_[i];

			if (rcTemp.PtInRect(point))
			{
				if (hAbutmentState_[i] == NOTSELECTED)
				{
					state = SELECTED;
				}
				else if (hAbutmentState_[i] == SELECTED)
				{
					state = NOTSELECTED;
				}

				SetAbutmentState(i, state);

				break; 
			}
		}
	}
	
	CWnd::OnLButtonDown(nFlags, point);
}

void CSetupMultiOriginHolderWnd::OnLButtonUp(UINT nFlags, CPoint point)
{
	CWnd::OnLButtonUp(nFlags, point);
}

//////////////////////////////////////////////////////////////////////////
// holder가 변경되면, 
//	이미지 및 현재 상태를 기반으로 
//	Window를 초기화 한다 
void CSetupMultiOriginHolderWnd::InitState(pa::SMultiOriginData* pMOD, int gcode_index)
{
	CString strFilepath;
	
	pMOD_ = pMOD;
	gcode_index_ = gcode_index;

	if (pMOD_)
	{
		strFilepath.Format(_T("%s\\%s"), RESOURCE_2_PATH, pMOD_->hMultiOrigin[gcode_index_].szImageFilename);

		// background 이미지를 로딩하고 
		pCanvasCE_->GetCanvasCELayerMgr()->Get(0)->LoadImageFormFile(
			strFilepath, 
			CPoint(0, 0), 
			CSize(pCanvasCE_->GetWidth(), pCanvasCE_->GetHeight())
			);

		pCanvasCE_->GetCanvasCELayerMgr()->Get(1)->Clear(FALSE);

		// abutemnt의 위치를 저장한다 
		double fWR = 1.0, fHR = 1.0;
		pCanvasCE_->GetCanvasCELayerMgr()->Get(0)->GetBitmapSizeRatio(&fWR, &fHR);
		for (int i = 0; i<pMOD_->nNumAbutment; i++)
		{
			if (pMOD->hMultiOrigin[gcode_index_].nAbutmentArea[i][0] == 0 ||
				pMOD->hMultiOrigin[gcode_index_].nAbutmentArea[i][1] == 0 ||
				pMOD->hMultiOrigin[gcode_index_].nAbutmentArea[i][2] == 0 ||
				pMOD->hMultiOrigin[gcode_index_].nAbutmentArea[i][3] == 0)
			{
				rcAbutment_[i].SetRect(0, 0, 0, 0);
				isEnabledAbutment_[i] = FALSE;
			}
			else 
			{
				rcAbutment_[i].SetRect(
					(int)((pMOD->hMultiOrigin[gcode_index_].nAbutmentArea[i][0] * fWR) + 0.5), 
					(int)((pMOD->hMultiOrigin[gcode_index_].nAbutmentArea[i][1] * fHR) + 0.5), 
					(int)((pMOD->hMultiOrigin[gcode_index_].nAbutmentArea[i][2] * fWR) + 0.5) + 1, 
					(int)((pMOD->hMultiOrigin[gcode_index_].nAbutmentArea[i][3] * fHR) + 0.5) + 1);
				isEnabledAbutment_[i] = TRUE;
			}
			hAbutmentState_[i] = NOTSELECTED;
		}

		// abutment 상태를 업데이트 한다 
		UpdateState();
	}
	else
	{
		pCanvasCE_->GetCanvasCELayerMgr()->Get(0)->Clear(FALSE);
		pCanvasCE_->GetCanvasCELayerMgr()->Get(1)->Clear(FALSE);
	}

	Invalidate(FALSE);
}

// holder의 abutment 상태를 업데이트 한다 
void CSetupMultiOriginHolderWnd::UpdateState(int index)
{
	hcutil::CCanvasCELayer* pLayerBase = pCanvasCE_->GetCanvasCELayerMgr()->Get(0);
	hcutil::CCanvasCELayer* pLayer = pCanvasCE_->GetCanvasCELayerMgr()->Get(1);
	CRect rcAbutment = rcAbutment_[index]; 
	CSetupMultiOriginHolderWnd::EM_ABUTMENT_STATE hState = hAbutmentState_[index];
	COLORREF clrAbutment;

	rcAbutment.DeflateRect(2, 2, 2, 2);

	pLayer->FillSolidRect(&rcAbutment, clrAbutmentState_[(int)hState]); 

	InvalidateRect(rcAbutment_[index], FALSE);
}

void CSetupMultiOriginHolderWnd::UpdateState()
{
	if (pMOD_)
	{
		for (int i = 0; i<pMOD_->nNumAbutment; i++)
		{
			if (isEnabledAbutment_[i] == TRUE) {
				UpdateState(i);
			} else {
				;
			}
		}
	}
}

//
void CSetupMultiOriginHolderWnd::SetEnable(BOOL is_enable)
{
	bIsEnable_ = is_enable; 
}

//
CSetupMultiOriginHolderWnd::EM_ABUTMENT_STATE CSetupMultiOriginHolderWnd::GetAbutmentState(int index)
{
	return hAbutmentState_[index];
}

// 
void CSetupMultiOriginHolderWnd::SetAbutmentState(int index, CSetupMultiOriginHolderWnd::EM_ABUTMENT_STATE state)
{ 
	if (isEnabledAbutment_[index] == TRUE)
	{
		hAbutmentState_[index] = state; 
	}
	else 
	{
		hAbutmentState_[index] = NOTSELECTED;
	}
	UpdateState(index);
}

//
void CSetupMultiOriginHolderWnd::SelectAll()
{
	if (pMOD_)
	{
		for (int i = 0; i<pMOD_->nNumAbutment; i++)
		{
			SetAbutmentState(i, SELECTED);
		}
	}
}

void CSetupMultiOriginHolderWnd::ClearAll()
{
	if (pMOD_)
	{
		for (int i = 0; i<pMOD_->nNumAbutment; i++)
		{
			SetAbutmentState(i, NOTSELECTED);
		}
	}
}

