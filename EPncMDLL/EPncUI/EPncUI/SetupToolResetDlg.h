#pragma once
#include "afxwin.h"

// CSetupToolResetDlg 대화 상자입니다.

class CSetupToolResetDlg : public CDialog
{
	DECLARE_DYNAMIC(CSetupToolResetDlg)

	int		nToolNo_;
	int		nListCount;

	CString	strListString[pa::MAX_TOOL_NUM];

	DWORD	dwMaximumTime_;
	DWORD	dwBackupTool_;

	// DWORD	dwBackupToolMatrix_[pa::TOOL_NUM][pa::TOOL_NUM];

	CString strAddString;

	CFont	fntUpDownBtn_;
	CFont	fntOkCancelBtn_;
	CFont	fntTime_;

	BOOL	bIsPressButton_;
	int		nInc_;

	void incHour();
	void decHour();
	void incMinute();
	void decMinute();
	void incSecond();
	void decSecond();
	void incBackupTool();
	void decBackupTool();
	void updateMaximumTime();
	void updateBackupTool();
	void RegisterBackupTool();
	void ResetListString();

public:
	CSetupToolResetDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSetupToolResetDlg();

	void SetToolNo( int toolNo );

	DWORD GetMaximunTime(); 
	CString GetBackupTool();
	void ReadBackupTool();

	// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_SETUP_TOOL_RESET };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedButtonReset2();
	afx_msg void OnBnClickedButtonCancel();
	CNotifyButton btnHourUp_;
	CNotifyButton btnHourDown_;
	CNotifyButton btnMinuteUp_;
	CNotifyButton btnMinuteDown_;
	CNotifyButton btnSecondUp_;
	CNotifyButton btnSecondDown_;
	CNotifyButton btnBackupToolUp_;
	CNotifyButton btnBackupToolDown_;
	afx_msg LRESULT OnNotifyButton(WPARAM wparam, LPARAM lparam);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnBnClickedButtonBRegister();
	CListBox m_BackupTool;
	afx_msg void OnBnClickedButtonBDelete();
	afx_msg void OnDestroy();
};
