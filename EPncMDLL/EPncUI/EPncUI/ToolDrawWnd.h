#pragma once


// CToolDrawWnd
#include "CanvasCE.h"

class CToolDrawWnd : public CWnd
{
	DECLARE_DYNAMIC(CToolDrawWnd)

#ifdef _TOOL_POCKET_8_
	enum EN_ROW
	{
		ROW1 = 0,
		ROW2,
		ROW3,
		ROW4,

		ROW_NUM
	};

	enum EN_COLUMN
	{
		COL1 = 0,
		COL2,

		COL_NUM
	};
#endif

#ifdef _TOOL_POCKET_12_
	enum EN_ROW
	{
		ROW1 = 0,
		ROW2,
		ROW3,
		ROW4,
		ROW5,
		ROW6,

		ROW_NUM
	};

	enum EN_COLUMN
	{
		COL1 = 0,
		COL2,

		COL_NUM
	};
#endif

	hcutil::CCanvasCE	*pCanvas_;
	int nObj_Pos[2];	// [x : 0, y : 1]

	void draw_object();
	void draw_Layout();
	void updateToolErrMsg();

	CRect rcObj[ROW_NUM][COL_NUM];
	CRect rcObjSel[ROW_NUM][COL_NUM];
	CRect rcText[ROW_NUM][COL_NUM];
	CRect rcText2[ROW_NUM][COL_NUM];

	int rowNum;
	int colNum;
	int clickWidth;
	int clickHeight;

public:
	CToolDrawWnd();
	virtual ~CToolDrawWnd();

	CFont fntText_;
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
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
};


