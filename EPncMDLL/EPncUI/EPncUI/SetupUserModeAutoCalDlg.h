#pragma once


// CSetupUserModeAutoCalDlg 대화 상자입니다.

class CSetupUserModeAutoCalDlg : public CDialogListPage
{
	DECLARE_DYNCREATE(CSetupUserModeAutoCalDlg)

	static int NUM_PAGE; 

	CWnd*	pWndParent_;
	hcutil::CCanvasCE* pCanvasCE_;
	int		nNumAxis_;

	CFont	fntMoveButton_;
	CFont	fntOperButton_;
	CFont	fntStepNum_;
	CFont	fntToolNo_;

	CBrush	brhBackgound_;
	CBrush	brhMoveButton_;
	CBrush	brhCloseButton_;
	CBrush	brhColletButton_;
	CBrush	brhStartButton_;

	CRect	rcWorkStep_;
	CRect	rcToolNo_;
	int		nPrevWorkStepNo_;
	int		nWorkStepNo_;
	int		nIsPressStopButton_;

	void selectStepPage(void);
	void updateStepPage(void);
	void updateWorkStepNo(void);

	void update_button_state(void);
	void update_tool_touch_state(void);
	void update_tool_number(void);

	CRect rcWorkState_[6];
	void init_work_state_rect(void);
	void update_work_state_for_4axis(void);
	void update_work_state_for_5axis(void);
	void update_work_state_for(int selected_items[]);

	void reposbutton(CButton* Cbuttn);

	void initialize_blockclamp_button();
	void update_blockclamp_button();

public:
	CSetupUserModeAutoCalDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSetupUserModeAutoCalDlg();

	void SetParentWnd(CWnd* pParent) { pWndParent_ = pParent; }

	virtual void StartPageWork();
	virtual void StopPageWork();
	virtual void UpdatePage();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_SETUP_USERMODE_AUTOCAL };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	virtual void PreInitDialog();
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnBnClickedButtonClose();
	afx_msg void OnBnClickedButtonPrevious();
	afx_msg void OnBnClickedButtonNext();
	afx_msg void OnBnClickedButtonGetTool();
	afx_msg void OnBnClickedButtonStart();
	afx_msg void OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct);
	afx_msg void OnBnClickedButtonBlockClamp();
};
