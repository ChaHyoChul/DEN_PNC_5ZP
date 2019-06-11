#pragma once
#include "afxwin.h"


// CSetupSystemChangeIPDlg 대화 상자입니다.

class CSetupSystemChangeIPDlg : public CDialog
{
	DECLARE_DYNAMIC(CSetupSystemChangeIPDlg)

	CFont fntStatic_;
	CFont fntButton_;
	CFont fntButton2_;

	void init_control_ip();
	void init_control_port();
	void get_num( UINT nButtonID, BOOL isIP );

public:
	CSetupSystemChangeIPDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSetupSystemChangeIPDlg();

	// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_SETUP_SYSTEM_CHAGE_IP };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnBnClickedButtonClose();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();;
	afx_msg void OnBnClickedButtonChangeIp();
	afx_msg void OnBnClickedButtonMaxxlinkListenPortNo();
	afx_msg void OnBnClickedButtonMaxxlinkFilerecevierPortNo();
	afx_msg void OnBnClickedButtonRemotepncListenPortNo();
	afx_msg void OnBnClickedButtonRemotepncFilereceiverPortNo();
	afx_msg void OnBnClickedButtonChangePortNo();
	void LoadIPPreset();
	void ChangeIpPAIO(pa::EN_CHANGE_IP DeviceType);
	void ChangeIpPC();
	afx_msg void OnBnClickedButtonChangePcIp();
	CComboBox m_ComboPreset;
	CString strPresetIP;
	afx_msg void OnBnClickedButtonChangeIpManual();
	static CString GetPCIpAddress();
};
