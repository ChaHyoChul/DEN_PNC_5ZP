#pragma once


// CPositionMiniWnd

class CPositionMiniWnd : public CWnd
{
	DECLARE_DYNAMIC(CPositionMiniWnd)

	// Attribute
private:
//	SpCanvas		spCanvas_;
	hcutil::CCanvasCE*	pCECanvas_;
	int				nAxisNo_;				// 축 번호 (입력해 줘야함)
	CRect			rcName_;				// 축 이름 
	CRect			rcPosition_;			// 위치 
	CRect			rcSensorP_;				// 센서 상태 
	CRect			rcSensorM_;				// 센서 상태 
	CFont			*pFont_;				// 

	// Implement
private:
	void calcLayout();
	void drawBackground();

public:
	CPositionMiniWnd();
	virtual ~CPositionMiniWnd();

public:
	BOOL Create( CWnd *pParent, CRect& rcWnd, int nAxisNo );
	void Update();

protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
};


