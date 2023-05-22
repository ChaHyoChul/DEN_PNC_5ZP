// TouchSignalCheckBox.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "TouchSignalCheckBox.h"


// CTouchSignalCheckBox

IMPLEMENT_DYNAMIC(CTouchSignalCheckBox, CButton)

CTouchSignalCheckBox::CTouchSignalCheckBox()
{
	bChecked_ = FALSE;
	clrBackgnd_ = RGB(255, 2552, 255);
	clrChecked_ = RGB(255, 0, 0);
	clrUnchecked_ = RGB(128, 128, 128); //RGB(255, 255, 255);
}

CTouchSignalCheckBox::~CTouchSignalCheckBox()
{
}

void CTouchSignalCheckBox::SetColor(COLORREF clrBackgnd, COLORREF clrChecked, COLORREF clrUnchecked)
{
	clrBackgnd_ = clrBackgnd;
	clrChecked_ = clrChecked;
	clrUnchecked_ = clrUnchecked;
}

BEGIN_MESSAGE_MAP(CTouchSignalCheckBox, CButton)
	ON_WM_DRAWITEM()
END_MESSAGE_MAP()

//////////////////////////////////////////////////////////////////////////
// CTouchSignalCheckBox 메시지 처리기입니다.
//////////////////////////////////////////////////////////////////////////

void CTouchSignalCheckBox::OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	CButton::OnDrawItem(nIDCtl, lpDrawItemStruct);
}

void CTouchSignalCheckBox::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	CDC*	pDC = CDC::FromHandle(lpDrawItemStruct->hDC);
	CRect	rcItem = lpDrawItemStruct->rcItem;
	CRect	rcCheckBox, rcTitle; 
	BOOL	bChecked = (lpDrawItemStruct->itemState & ODS_CHECKED);
	bChecked = bChecked_;

	int nHeight = rcItem.Height();
	rcCheckBox = rcTitle = rcItem; 
	rcCheckBox.right = nHeight; 
	rcTitle.left = nHeight;
	rcTitle.top -= 2;
	rcTitle.bottom += 2;

	rcCheckBox.DeflateRect(1, 1, 1, 1);
	rcTitle.DeflateRect(1, 1, 1, 1);

	// 배경색 
	pDC->FillSolidRect(&rcItem, clrBackgnd_);
	// Checkbox 
	pDC->Draw3dRect(&rcCheckBox, RGB(64, 64, 64), RGB(210, 210, 210));
	rcCheckBox.DeflateRect(2, 2, 2, 2);
	pDC->FillSolidRect(&rcCheckBox, ((bChecked) ? clrChecked_ : clrUnchecked_));
	// Text 
	CString strTitle; 
	GetWindowText(strTitle);
	int prev_mode = pDC->SetBkMode(TRANSPARENT);
	pDC->DrawText(strTitle, rcTitle, DT_SINGLELINE|DT_CENTER|DT_VCENTER);
	pDC->SetBkMode(prev_mode);
}

