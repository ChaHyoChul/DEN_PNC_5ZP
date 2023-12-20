#pragma once

// CSetupMultiOriginHolderWnd

class CSetupMultiOriginHolderWnd : public CWnd
{
public:
	enum EM_ABUTMENT_STATE
	{
		NOTSELECTED	= 0, 
		SELECTED	= 1, 
		WORKING		= 2, 
		COMPLETE	= 3, 
		NUM
	};

public:
	DECLARE_DYNAMIC(CSetupMultiOriginHolderWnd)

	pa::SMultiOriginData* pMOD_;
	int gcode_index_;

	hcutil::CCanvasCE* pCanvasCE_;
	
	CFont fntIndex_;

	CRect rcAbutment_[20];
	BOOL  isEnabledAbutment_[20];

	BOOL bIsEnable_;

	CSetupMultiOriginHolderWnd::EM_ABUTMENT_STATE hAbutmentState_[20];
	COLORREF clrAbutmentState_[NUM];

	void create_canvas();
	void delete_canvas();
	void create_font();
	void delete_font();

	void set_select_abument(int index, BOOL is_selected);

public:
	CSetupMultiOriginHolderWnd();
	virtual ~CSetupMultiOriginHolderWnd();

	BOOL Create(CWnd* pParent, CRect rcWnd);

	void InitState(pa::SMultiOriginData* pMOD, int gcode_index);	// abutment holder가 변경되었을 때, 다시 초기화 

	void UpdateState(int index); // abutment holder의 상태를 업데이트 한다 
	void UpdateState();	

	void SetEnable(BOOL is_enable);	// 윈도우 상태를 Enable/Disable 상태로 전환 

	EM_ABUTMENT_STATE GetAbutmentState(int index); // abutment 상태를 읽는다 
	void SetAbutmentState(int index, EM_ABUTMENT_STATE state); // abutment 상태를 설정한다 

	void SelectAll(void);	// 모든 Abutment 상태를 SELECT로 변경한다 
	void ClearAll(void);	// 모든 Abutment 상태를 NOTSELECT로 변경한다 

protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
};

