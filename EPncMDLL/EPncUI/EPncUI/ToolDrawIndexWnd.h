#pragma once


// CToolDrawIndexWnd
#include "CanvasCE.h"

class CToolDrawIndexWnd : public CWnd
{
	DECLARE_DYNAMIC(CToolDrawIndexWnd)

	CString strFilepath_;
	hcutil::CCanvasCE	*pCanvas_;
	int nObj_Pos[2];

	void draw_object();
	void draw_Layout();

public:
	CToolDrawIndexWnd();
	virtual ~CToolDrawIndexWnd();

	CFont fntText_;
	CRect rcObj[3];
	CRect rcObjSel;
	CRect rcText[3];

	CPen hPen;
	CBrush hBrh;
	CBrush hBrhSel;
	CBrush hBrhErr;

	BOOL Create( CWnd* pParent, CRect rcWnd );

protected:
	DECLARE_MESSAGE_MAP()

public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
};


