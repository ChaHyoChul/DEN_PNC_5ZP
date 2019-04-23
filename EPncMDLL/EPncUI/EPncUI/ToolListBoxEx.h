#pragma once

// CToolListBoxEx

#define WM_NOTIFY_TOOL_LISTBOX		(WM_USER + 240)

class CToolListBoxEx : public CListBox
{
	DECLARE_DYNAMIC(CToolListBoxEx)

	COLORREF	clrBkgnd_;		// 배경 색 
	CBrush		brhBkgnd_;		// 배경 블러쉬
	CFont		hFont_;			// 문자 폰트 

	CSize		szFont_;			// 폰트 크기
	int			nItemHeight_;		// list item의 높이 
	int			nItemWidth_[3];	// list item의 넓이
	int			nNumItem_;

	int			nPrevCurSel_;
	int			nPrevCurSelItem_;

	int			nID_;

public:
	CToolListBoxEx();
	virtual ~CToolListBoxEx();

	void SetID( int nID ) { nID_ = nID; }
	void SetBackgroundColor( COLORREF clrBkgnd );
	void SetFontSize( int nCX, int nCY );
	void SetItemHeight( int nItemHeight );
	void SetItemWidth( int nNumItem, int nItemWidth[] );
	void SetListCurSel(int nCurSel);

protected:
	DECLARE_MESSAGE_MAP()
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
public:
	virtual void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg HBRUSH CtlColor(CDC* /*pDC*/, UINT /*nCtlColor*/);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
};


