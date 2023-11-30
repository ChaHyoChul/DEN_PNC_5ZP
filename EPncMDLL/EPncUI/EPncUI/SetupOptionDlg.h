#pragma once
#include "afxwin.h"
#include "TitleBarWnd.h"

// CSetupOptionDlg 대화 상자입니다.

class CSetupOptionDlg : public CDialogListPage
{
	DECLARE_DYNCREATE(CSetupOptionDlg)

	CWnd* pParentWnd_;

	TCHAR*				pResourcePath_;
	hcutil::CCanvasCE*	pCanvasCE_;

	BOOL	bEnableDownloadButton_;

	CBrush	brhBkgnd_;
	CBrush	brhBackButton_;

	CFont	fntMenuButton_;
	CFont	fntCheckBox_;
	CFont	fntEditBox_;

	CRect CUIrectSO;

	void init_m28_option();
	void updateState();
	void updateControlState();
	void updateState_MenuButton();

	void upload_to_pc();
	BOOL save_sw_config_data( CString& strErrMsg );
	BOOL load_sw_config_data( CString& strErrMsg );

	void writeLog( LPCTSTR log_msg );

public:
	CSetupOptionDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSetupOptionDlg();

	void SetParentWnd( CWnd* pParent ) { pParentWnd_ = pParent; }

	virtual void StartPageWork();
	virtual void StopPageWork();
	virtual void UpdatePage();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_SETUP_OPTION };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	CButton chkUsingBlockAutoLoader_;
	CButton chkUsingDetectBlockSensor_;
	CButton chkUsingAirPressureLimit_;
	CButton chkDemoMode_;
	CButton btnBlockGripInterval_;
	CButton btnAirPressureInterval_;
	afx_msg void OnBnClickedCheckDemoMode();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	CButton chkUsingOpPanel_;
	int nSelectOperationM28_;
	afx_msg void OnBnClickedRadioSelectOperM28_WET();
	afx_msg void OnBnClickedRadioSelectOperM28_DRY();
	afx_msg void OnBnClickedRadioSelectOperM28_ZWET();
	int nToolErrOccureHandingCode_;
	afx_msg void OnBnClickedCheckUsingBlockAutoloader();
	afx_msg void OnBnClickedCheckUsingDetectBlockSensor();
	CButton chkUsingFlowSensor_;
	CButton btnFlowSensorTimeout_;
	afx_msg void OnBnClickedCheckUsingFlowSensor();
	CButton chkInvalidNcCode_;
	CButton chkNcFileTag_;
	CButton chkTransformCoord_;
	afx_msg void OnBnClickedCheckInvalidNcCode();
	afx_msg void OnBnClickedCheckNcFileTag();
	afx_msg void OnBnClickedCheckTransformCoordinate();
	CButton chkUsingSpindleAirPurge_;
	afx_msg void OnBnClickedCheckUsingSpindleAirPurge();
protected:
	virtual void PreInitDialog();
public:
	afx_msg void OnPaint();
	CButton chkUsingLogging_;
	afx_msg void OnBnClickedCheckUsingOpPanel();
	afx_msg void OnBnClickedCheckUsingAirPressureLimit();
	afx_msg void OnBnClickedCheckUsingLogging();
	afx_msg void OnBnClickedRadioToolErrOccuredStop();
	afx_msg void OnBnClickedRadioToolErrRestartFromToolChangeLine();
	afx_msg void OnBnClickedRadioToolErrOccuredRestartFromBegin();
	afx_msg void OnBnClickedRadioToolErrOccuredStartNextNcFile();
	afx_msg void OnBnClickedRadioToolErrOccuredUserConfirm();
	CButton btnPurgeAirHoldTime_;
	afx_msg void OnBnClickedButtonPurgeAirHoldTime();
	afx_msg void OnBnClickedButtonClose();
	afx_msg void OnBnClickedButtonSave();
	afx_msg void OnBnClickedButtonBlockGripInterval();
	afx_msg void OnBnClickedButtonAirPressureInterval();
	afx_msg void OnBnClickedButtonFlowSensorTimeout();
	afx_msg void OnBnClickedButtonDownloadToColtrollor();
	afx_msg void OnBnClickedButtonLoadFromFile();
	CButton chkUsingAutoloaderSensor_;
	CButton chkUsingAutoloaderAirBlow_;
	afx_msg void OnBnClickedButtonFlowSensorStartTimeout();
	CButton btnFlowSensorStartTimeout_;
	CButton chkUseMoreReadyPos_;
	CButton chkConfirmBeforeMoving_;
	afx_msg void OnBnClickedCheckUseMultipleReadyPos();
	afx_msg void OnBnClickedCheckUseConfirmationBeforeMoving();
	CButton chkMachineID_;
	afx_msg void OnBnClickedCheckMachineId();
};
