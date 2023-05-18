// TouchSignalCheckBox.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "TouchSignalCheckBox.h"


// CTouchSignalCheckBox

IMPLEMENT_DYNAMIC(CTouchSignalCheckBox, CButton)

CTouchSignalCheckBox::CTouchSignalCheckBox()
{

}

CTouchSignalCheckBox::~CTouchSignalCheckBox()
{
}


BEGIN_MESSAGE_MAP(CTouchSignalCheckBox, CButton)
	ON_WM_DRAWITEM()
END_MESSAGE_MAP()



// CTouchSignalCheckBox 메시지 처리기입니다.



void CTouchSignalCheckBox::OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	// 체크 여부 확인 
	BOOL bChecked = (lpDrawItemStruct->itemState & ODS_CHECKED);

	COLORREF clrBackgnd = RGB(255, 255, 255);
	COLORREF clrCheck   = RGB(255, 0, 0);

	// 체크 박스를 그린다 
	CRect rc = lpDrawItemStruct->rcItem;
	CDC* pDC = CDC::FromHandle(lpDrawItemStruct->hDC);
	pDC->FillSolidRect(&rc, clrBackgnd);

	rc.DeflateRect(3, 3);
	rc.right = rc.left + rc.Height();

	pDC->FillSolidRect(&rc, clrCheck);

	// 
	CString strText;
	GetWindowText(strText);
	pDC->DrawText(strText, &lpDrawItemStruct->rcItem, DT_SINGLELINE|DT_VCENTER|DT_SINGLELINE);

	CButton::OnDrawItem(nIDCtl, lpDrawItemStruct);
}

void CTouchSignalCheckBox::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	// 체크 여부 확인 
	BOOL bChecked = (lpDrawItemStruct->itemState & ODS_CHECKED);

	COLORREF clrBackgnd = RGB(255, 255, 255);
	COLORREF clrCheck   = RGB(255, 0, 0);

	// 체크 박스를 그린다 
	CRect rc = lpDrawItemStruct->rcItem;
	CDC* pDC = CDC::FromHandle(lpDrawItemStruct->hDC);
	pDC->FillSolidRect(&rc, clrBackgnd);

	rc.DeflateRect(3, 3);
	rc.right = rc.left + rc.Height();

	pDC->FillSolidRect(&rc, clrCheck);

	// 
	CString strText;
	GetWindowText(strText);
	pDC->DrawText(strText, &lpDrawItemStruct->rcItem, DT_SINGLELINE|DT_VCENTER|DT_SINGLELINE);

//	CButton::OnDrawItem(nIDCtl, lpDrawItemStruct);
}
