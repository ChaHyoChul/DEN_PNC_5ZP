#pragma once


// CAutoloaderLongRunTestDlg 대화 상자입니다.

class CAutoloaderLongRunTestDlg : public CDialog
{
	DECLARE_DYNAMIC(CAutoloaderLongRunTestDlg)

public:
	CAutoloaderLongRunTestDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CAutoloaderLongRunTestDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_AL_LONGRUN_TEST };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButtonStart();
	afx_msg void OnBnClickedButtonStop();
	BOOL bSelectSlot08_;
	BOOL bSelectSlot07_;
	BOOL bSelectSlot06_;
	BOOL bSelectSlot05_;
	BOOL bSelectSlot04_;
	BOOL bSelectSlot03_;
	BOOL bSelectSlot02_;
	BOOL bSelectSlot01_;
	afx_msg void OnBnClickedButtonClose();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	virtual BOOL OnInitDialog();
};
