#pragma once


// CToolDrawWnd
#include "CanvasCE.h"

class CToolDrawWnd : public CWnd
{
	DECLARE_DYNAMIC(CToolDrawWnd)

	hcutil::CCanvasCE	*pCanvas_;
	CFont	fntText_;
	CFont	fntErrMsg_;
	CPen	hPen;
	CBrush	hBrh;
	CBrush	hBrhSel;
	CBrush	hBrhErr;

	void draw_object();
	void draw_Layout();

public:
	CToolDrawWnd();
	virtual ~CToolDrawWnd();

	BOOL Create( CWnd* pParent, CRect rcWnd );

protected:
	DECLARE_MESSAGE_MAP()

public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
};


