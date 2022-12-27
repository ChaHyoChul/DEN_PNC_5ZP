// ToolListBoxEx.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "ToolListBoxEx.h"
#include "SetupToolDlg.h"
#include "MsgDlg.h"
#include "MsgDlgThread.h"

// CToolListBoxEx

IMPLEMENT_DYNAMIC(CToolListBoxEx, CListBox)

CToolListBoxEx::CToolListBoxEx()
{
	clrBkgnd_ = RGB( 128, 128, 128 ); 

	szFont_.SetSize( 16, 10 );
	nItemHeight_ = 24; 
	nItemWidth_[0] = 30;
	nItemWidth_[1] = 30;
	nItemWidth_[2] = 30;

	nPrevCurSel_ = -1;
	nPrevCurSelItem_ = -1;

	nID_ = -1;

	nNumItem_ = 0;
}

CToolListBoxEx::~CToolListBoxEx()
{
}

void CToolListBoxEx::SetBackgroundColor( COLORREF clrBkgnd )
{
	clrBkgnd_ = clrBkgnd;
}

void CToolListBoxEx::SetFontSize( int nCX, int nCY )
{
	szFont_.SetSize( nCX, nCY );
}

void CToolListBoxEx::SetItemHeight( int nItemHeight )
{
	nItemHeight_ = nItemHeight;
}

void CToolListBoxEx::SetItemWidth( int nNumItem, int nItemWidth[] )
{
	nNumItem_ = nNumItem;

	for( int i = 0; i < nNumItem; i++ ) {
		nItemWidth_[i] = nItemWidth[i];
	}
}

BEGIN_MESSAGE_MAP(CToolListBoxEx, CListBox)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_LBUTTONUP()
	ON_WM_CTLCOLOR_REFLECT()
END_MESSAGE_MAP()

// CToolListBoxEx 메시지 처리기입니다.

BOOL CToolListBoxEx::PreCreateWindow(CREATESTRUCT& cs)
{
	cs.style |= LBS_OWNERDRAWFIXED | LBS_NOINTEGRALHEIGHT | LBS_HASSTRINGS | LBS_NOTIFY;

	return CListBox::PreCreateWindow(cs);
}

void CToolListBoxEx::MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct)
{
	lpMeasureItemStruct->itemHeight = nItemHeight_; 
}

int CToolListBoxEx::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CListBox::OnCreate(lpCreateStruct) == -1)
		return -1;

	// Font 
	hFont_.CreateFont( 
		szFont_.cy, szFont_.cx, 
		0, 0, FW_BOLD, //FW_NORMAL, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Courier New") ); //_T("MS Sans Serif") );
	SetFont( &hFont_, TRUE );

	// Background's brush 
	brhBkgnd_.CreateSolidBrush( clrBkgnd_ );

	//
	CRect rc;
	GetClientRect( &rc );
	nItemWidth_[0] = rc.Width() / 4;
	nItemWidth_[1] = rc.Width() / 2;
	nItemWidth_[2] = rc.Width() / 4;

	return 0;
}

void CToolListBoxEx::OnDestroy()
{
	hFont_.DeleteObject();
	brhBkgnd_.DeleteObject();

	CListBox::OnDestroy();
}

HBRUSH CToolListBoxEx::CtlColor(CDC* /*pDC*/, UINT /*nCtlColor*/)
{
	return brhBkgnd_;
}

void CToolListBoxEx::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	int tool_num = pa::PUIToolPocketAutoTeaching->GetToolNum();

	CDC			hDC;
	CRect		rcItem = lpDrawItemStruct->rcItem;
	CRect		rcSubItem[pa::TOOL_ROW_NUM];
	BOOL		bErrorStatus[pa::MAX_TOOL_NUM + 1];
	BOOL		bIsSelected = FALSE;
	char**		pItemData = (char**)lpDrawItemStruct->itemData; 

	int nitemID = lpDrawItemStruct->itemID;

	if (nitemID >= tool_num)
	{
		SetTopIndex(tool_num - 9);
		SetCurSel(tool_num - 1);
		return;
	}

	int nTempLeft = 0;
	for( int i = 0; i<nNumItem_; i++ ) {
		rcSubItem[i] = rcItem;
		rcSubItem[i].left	= nTempLeft;
		rcSubItem[i].right	= rcSubItem[i].left + nItemWidth_[i];
		nTempLeft += nItemWidth_[i];
		rcSubItem[i].DeflateRect( 2, 2, 2, 2 );
	}

	hDC.Attach( lpDrawItemStruct->hDC );

	rcItem.right = rcSubItem[3].right + 2;
	hDC.FillSolidRect( &rcItem, clrBkgnd_ );

	//////////////////////////////////////////////////////////////////////////
	// 
	if( lpDrawItemStruct->itemState & ODS_SELECTED ) {
		// 선택 상태 
		bIsSelected = TRUE;
	}

	if( bIsSelected ) 
	{
		for( int i = 0; i<nNumItem_; i++ ) 
		{
			CRect rcTemp = rcSubItem[i];
			rcTemp.InflateRect( 2, 2, 2, 2 );
			hDC.Draw3dRect( rcTemp, RGB(190, 190, 190), RGB(64, 64, 64) );
			hDC.FillSolidRect( &rcSubItem[i], RGB( 128, 128, 220 ) );
		}
	} 

	else 
	{
		bErrorStatus[nitemID] = ((CSetupToolDlg*)GetParent())->GetToolErrStatus(nitemID);

		for( int i = 0; i<nNumItem_; i++ ) 
		{
			CRect rcTemp = rcSubItem[i];
			rcTemp.InflateRect( 2, 2, 2, 2 );
			hDC.Draw3dRect( rcTemp, RGB(190, 190, 190), RGB(64, 64, 64) );

			if (bErrorStatus[nitemID]==FALSE)
			{
				hDC.FillSolidRect( &rcSubItem[i], RGB( 250, 250, 250 ) );
			}

			else
			{
				hDC.FillSolidRect( &rcSubItem[i], RGB( 220, 128, 128 ) );
			}
		}
	}

	//////////////////////////////////////////////////////////////////////////
	// 
	CString strPos[3], strData;
	int		nPrevBkMode = hDC.SetBkMode( TRANSPARENT );

	strData.Format( _T("%s"), pItemData[pa::NUM] );
	hDC.DrawText( strData, &rcSubItem[0], DT_SINGLELINE | DT_CENTER|DT_VCENTER );

	strData.Format( _T("%s"), pItemData[pa::TIME] );
	hDC.DrawText( strData, &rcSubItem[1], DT_SINGLELINE | DT_CENTER|DT_VCENTER );

	strData.Format( _T("%s"), pItemData[pa::BACKUP] );
	hDC.DrawText( strData, &rcSubItem[2], DT_SINGLELINE | DT_CENTER|DT_VCENTER );

	//////////////////////////////////////////////////////////////////////////
	hDC.SetBkMode( nPrevBkMode );
	hDC.Detach();
}

void CToolListBoxEx::OnLButtonUp(UINT nFlags, CPoint point)
{
	int tool_num = pa::PUIToolPocketAutoTeaching->GetToolNum();
	int nCurSel = GetCurSel();
	int nCurSelSub = -1;
	int	i;

	if (nCurSel >= tool_num )
	{
		nCurSel = tool_num - 1;
	}

	if( nCurSel != -1 ) {

		if( nPrevCurSel_ != nCurSel ) 
		{
			nPrevCurSel_ = nCurSel;

			int  nLeft = nItemWidth_[0];
			int  nRight = nLeft + nItemWidth_[1];
			for( i = 1; i<9; i++ ) {
				if( point.x > nLeft && point.x < nRight ) {
					nPrevCurSelItem_ = i;
					break;
				}
				nLeft = nRight;
				nRight+= nItemWidth_[i+1];
			}

			((CSetupToolDlg*)GetParent())->RedrawToolDrawing();
		}
		else 
		{
			int  nLeft = nItemWidth_[0];
			int  nRight = nLeft + nItemWidth_[1];
			for( i = 1; i<9; i++ ) {
				if( point.x > nLeft && point.x < nRight ) {
					nCurSelSub = i;
					break;
				}
				nLeft = nRight;
				nRight+= nItemWidth_[i+1];
			}

			if( nCurSelSub != -1 ) 
			{
				if( nPrevCurSelItem_ != nCurSelSub ) 
				{
					nPrevCurSelItem_ = nCurSelSub;
				}
				else 
				{
					// nCurSel, i 번재 데이터를 입력 받는다 
					LPARAM	lparam = MAKELPARAM( nCurSel, nCurSelSub-1 );
					::SendMessage( GetParent()->GetSafeHwnd(), WM_NOTIFY_TOOL_LISTBOX, (WPARAM)nID_, (LPARAM)lparam );
				}
			}
		}
	}

	Invalidate( FALSE );

	CListBox::OnLButtonUp(nFlags, point);
}

void CToolListBoxEx::SetListCurSel(int nCurSel)
{
	SetCurSel(nCurSel);	
}
