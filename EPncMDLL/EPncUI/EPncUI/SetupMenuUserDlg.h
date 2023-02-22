#pragma once


// CSetupMenuUserDlg 대화 상자입니다.

class CSetupMenuUserDlg : public CDialogListPage
{
	DECLARE_DYNCREATE(CSetupMenuUserDlg)

	CWnd* pWndParent_;
	hcutil::CCanvasCE*	pCanvasCE_;

	CFont fntButton_;
	CBrush brhSetupMainUser_;
	CBrush brhAutoTeachingButton_;
	CBrush brhAutoCalibrationButton_;
	CBrush brhToolButton_;
	CBrush brhOptionButton_;
	CBrush brhBackButton_;

	void reposbutton(CButton* Cbuttn);

public:
	CSetupMenuUserDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSetupMenuUserDlg();

	void SetParentWnd( CWnd* pParent ) { pWndParent_ = pParent; }

	virtual void StartPageWork();
	virtual void StopPageWork();
	virtual void UpdatePage();


// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_SETUP_MENU_USER };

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
	afx_msg void OnBnClickedButtonSuClose();
	afx_msg void OnBnClickedButtonSuAutoTeaching();
	afx_msg void OnBnClickedButtonSuAutoCalibration();
	afx_msg void OnBnClickedButtonSuTool();
	afx_msg void OnBnClickedButtonSuOption();
	afx_msg void OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct);
};
