#pragma once
#include "afxwin.h"


// CSetupSystemToolInfoDlg 대화 상자입니다.

class CSetupSystemToolInfoDlg : public CDialog
{
	DECLARE_DYNAMIC(CSetupSystemToolInfoDlg)

	CFont fntEdit_;
	CFont fntButton_;

	void displayToolInfo();

public:
	CSetupSystemToolInfoDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSetupSystemToolInfoDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_SETUP_SYSTEM_TOOL };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg void OnBnClickedButtonClose();

	CButton btnHour_;
	CButton btnMin_;
	CButton btnSec_;
	afx_msg void OnBnClickedButtonHour();
	afx_msg void OnBnClickedButtonMin();
	afx_msg void OnBnClickedButtonSec();
	afx_msg void OnBnClickedButtonReset();
	afx_msg void OnBnClickedButtonSet();
};
