#pragma once


// CSetupUserModeAutoTeachDlg 대화 상자입니다.

class CSetupUserModeAutoTeachDlg : public CDialogListPage
{
	DECLARE_DYNCREATE(CSetupUserModeAutoTeachDlg)

	static int NUM_PAGE;

	CWnd* pWndParent_;
	hcutil::CCanvasCE* pCanvasCE_;

	CFont	fntButton_;
	CFont	fntButtonOper_;
	CFont	fntStepNum_;

	CBrush	brhBackground_;
	CBrush	brhMoveButton_;
	CBrush	brhClosButton_;
	CBrush	brhColletButton_;
	CBrush	brhStartButton_;

	CRect	rcWorkStep_;
	int		nPrevWorkStepNo_;	// 
	int		nWorkStepNo_;		// 
	int		nIsPressStopButton_;


	void selectStepPage(void);
	void updateStepPage(void);
	void updateWorkStepNo(void);

	void update_button_state(void);
	void update_tool_touch_state(void);

	void update_collet_button_state(void);

	void update_progress(void);

	//void reposbutton(CButton* Cbuttn);
	void repos_wnd(CWnd* pWnd);

public:
	CSetupUserModeAutoTeachDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSetupUserModeAutoTeachDlg();

	void SetParentWnd(CWnd* pParent) { pWndParent_ = pParent; }

	virtual void StartPageWork();
	virtual void StopPageWork();
	virtual void UpdatePage();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_SETUP_USERMODE_AUTOTEACH };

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
	afx_msg void OnBnClickedButtonCollet();
	afx_msg void OnBnClickedButtonStart();
	afx_msg void OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct);
};
