#pragma once


// CSetupSystemChangeIPManualDlg 대화 상자입니다.

class CSetupSystemChangeIPManualDlg : public CDialog
{
	DECLARE_DYNAMIC(CSetupSystemChangeIPManualDlg)

	CFont fntStatic_;
	CFont fntButton_;
	CFont fntButton2_;

	void init_control();
	void get_num( UINT nButtonID, BOOL isIP );

public:
	CSetupSystemChangeIPManualDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSetupSystemChangeIPManualDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_SETUP_SYSTEM_CHAGE_IP_MANUAL };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();

	void SaveIPPreset(CString preset1, CString preset2, CString preset3);
	void ChangeIpPAIO(pa::EN_CHANGE_IP DeviceType);
	void ChangeIpPC();
	CString CreateIPString(CString ip1, CString ip2, CString ip3, CString ip4);

	afx_msg void OnBnClickedButtonClose();
	afx_msg void OnBnClickedButtonMc1();
	afx_msg void OnBnClickedButtonMc2();
	afx_msg void OnBnClickedButtonMc3();
	afx_msg void OnBnClickedButtonMc4();
	afx_msg void OnBnClickedButtonIo1();
	afx_msg void OnBnClickedButtonIo2();
	afx_msg void OnBnClickedButtonIo3();
	afx_msg void OnBnClickedButtonIo4();
	afx_msg void OnBnClickedButtonPc1();
	afx_msg void OnBnClickedButtonPc2();
	afx_msg void OnBnClickedButtonPc3();
	afx_msg void OnBnClickedButtonPc4();
	afx_msg void OnBnClickedButtonChangeIp();
};
