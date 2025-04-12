#pragma once
#include "afxwin.h"
#include "TitleBarWnd.h"

// CSetupOptionPage1 대화 상자입니다.

class CSetupOptionPage1 : public CDialogListPage
{
	DECLARE_DYNCREATE(CSetupOptionPage1)
	
	CWnd* pParentWnd_;

	BOOL	bEnableDownloadButton_;

	CBrush	brhBkgnd_;
	CFont	fntCheckBox_;
	CFont	fntButton_;

	CRect CUIrectSO;

	void initControl();
	void upload_to_pc();
	void updateState();
	void writeLog(LPCTSTR log_msg);

	void updateControlState();

public:
	CSetupOptionPage1(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSetupOptionPage1();

	void SetParentWnd( CWnd* pParent ) { pParentWnd_ = pParent; }

	virtual void StartPageWork();
	virtual void StopPageWork();
	virtual void UpdatePage();

	void Save(LPCTSTR filename);
	void Load(LPCTSTR filename);

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_SETUP_OPTION_PAGE1 };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
protected:
	virtual void PreInitDialog();
public:
	afx_msg void OnPaint();
	CButton chkUsingAutoloader_;
	CButton chkUsingAutoloaderSensor_;
	CButton chkUsingAutoloaderAirBlow_;
	CButton chkUsingOpPanel_;
	CButton chkUsingAirPressureLimit_;
	CButton chkUsingSpindleAirPurge_;
	CButton btnPurgeAirHoldTime_;
	CButton btnAirPressureInterval_;
	CButton chkUsingDetectBlockSensor_;
	CButton btnBlockGripInterval_;
	CButton chkUsingFlowSensor_;
	CButton btnFlowSensorStartTimeout_;
	CButton btnFlowSensorTimeout_;
	CButton chkUsingLogging_;
	afx_msg void OnBnClickedButtonPurgeAirHoldTime();
	afx_msg void OnBnClickedButtonAirPressureInterval();
	afx_msg void OnBnClickedButtonBlockGripInterval();
	afx_msg void OnBnClickedButtonFlowSensorStartTimeout();
	afx_msg void OnBnClickedButtonFlowSensorTimeout();
	afx_msg void OnBnClickedCheckUsingBlockAutoloader();
	afx_msg void OnBnClickedCheckUsingSpindleAirPurge();
	afx_msg void OnBnClickedCheckUsingDetectBlockSensor();
	afx_msg void OnBnClickedCheckUsingFlowSensor();
	CButton chkUsingAutoloaderInit_;
};
