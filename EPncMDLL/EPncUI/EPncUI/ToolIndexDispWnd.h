#pragma once


// CToolIndexDispWnd

class CToolIndexDispWnd : public CWnd
{
	DECLARE_DYNAMIC(CToolIndexDispWnd)

	hcutil::CCanvasCE*	pCanvasCE_;

	CRect	rcToolNumber_;
	CRect	rcUsageTime_;
	CRect	rcBackupTool_;

	COLORREF	clrBackground;

	CFont	fntText_;

	void calcLayout();

	void drawBackground();
	void drawText();

public:
	CToolIndexDispWnd();
	virtual ~CToolIndexDispWnd();

protected:
	DECLARE_MESSAGE_MAP()
public:
	BOOL Create( CWnd* pWndParent, CRect& rcWnd, int nID );
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
};


