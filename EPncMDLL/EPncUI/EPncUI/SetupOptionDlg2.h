#pragma once
#include "afxwin.h"


// CSetupOptionDlg2 대화 상자입니다.

class CSetupOptionDlg2 : public CDialogListPage
{
	DECLARE_DYNCREATE(CSetupOptionDlg2)

	CWnd*		pParentWnd_;
	CDialogMap	hDlgMap_;

	TCHAR*				pResourcePath_;
	hcutil::CCanvasCE*	pCanvasCE_;

	BOOL	bEnableDownloadButton_;
	CFont	fntMenuButton_;
	CRect	CUIrectSO;

	void writeLog(LPCTSTR msg);
	void upload_to_pc();
	void updateControlState();

	BOOL downloadPage1Parameter(CString& strErrMsg);
	BOOL downloadPage2Parameter(CString& strErrMsg);

public:
	CSetupOptionDlg2(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSetupOptionDlg2();

	void SetParentWnd( CWnd* pParent ) { pParentWnd_ = pParent; }

	virtual void StartPageWork();
	virtual void StopPageWork();
	virtual void UpdatePage();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_SETUP_OPTION2 };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:
	virtual BOOL OnInitDialog();
protected:
	virtual void PreInitDialog();
public:
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	CButton btnPage1_;
	CButton btnPage2_;
	afx_msg void OnBnClickedButtonClose();
	afx_msg void OnBnClickedButtonSave();
	afx_msg void OnBnClickedButtonLoadFromFile();
	afx_msg void OnBnClickedButtonPage1();
	afx_msg void OnBnClickedButtonPage2();
};
