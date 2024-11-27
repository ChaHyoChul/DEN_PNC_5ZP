#pragma once
#include "afxwin.h"


// CSetupAutoLoaderManualPage2Dlg 대화 상자입니다.

class CSetupAutoLoaderManualPage2Dlg : public CDialogListPage
{
	DECLARE_DYNCREATE(CSetupAutoLoaderManualPage2Dlg)

	enum MANUAL_STEP {
		MANUAL_STEP_01,
		MANUAL_STEP_02,
		MANUAL_STEP_03,
		MANUAL_STEP_04,
		MANUAL_STEP_05,
		MANUAL_STEP_06,
		MANUAL_STEP_07,
		MANUAL_STEP_08,
		MANUAL_STEP_09,
		MANUAL_STEP_10
	};

	enum MANUAL_STEP_ERR {
		// AutoLoader Hand
		AL_HAND_FACE_CASSETTE,
		AL_HAND_FACE_WORKSPACE,
		AL_HAND_FORWARD,
		AL_HAND_BACKWARD,
		AL_HAND_SENSING_ITEM,
		AL_HAND_NOT_SENSING_ITEM,

		// XY Gripper
		XY_GRIPPER_SENSING_ITEM,
		XY_GRIPPER_NOT_SENSING_ITEM,
		XY_GRIPPER_UP,
		XY_GRIPPER_DOWN,
		XY_GRIPPER_GRIP,
		XY_GRIPPER_UNGRIP,
		XY_GRIPPER_NOT_IN_EXCHANGE_POSITION,

		// Work Space
		WS_SENSING_ITEM,
		WS_NOT_SENSING_ITEM,
	};

	CRect CUIrectSALM; 
	CBrush	brhBkgnd_;
	CBrush	brhRecentRun_;
	CFont	fntEdit_; 
	CFont	fntOperButton_; 
	int		nRecentRun_ManualButton_;

	void reset_block_select_combobox();
	void init_repos_control();
	void init_font_control();
	int get_selected_index();
	void writeLog(LPCTSTR log_msg);

	BOOL checkIfValidState(MANUAL_STEP manualStep);
	CString getManualErrorMessage(MANUAL_STEP_ERR manualStepErr);

	void updateManualButton();
	void update_button_state();

public:
	CSetupAutoLoaderManualPage2Dlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSetupAutoLoaderManualPage2Dlg();

	virtual void StartPageWork();
	virtual void StopPageWork();
	virtual void UpdatePage();

	

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_SETUP_AUTOLOADER_MANUAL_PAGE2 };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	CComboBox cboSelBlockNo_;
	afx_msg void OnBnClickedButtonStep01();
	afx_msg void OnBnClickedButtonStep02();
	afx_msg void OnBnClickedButtonStep03();
	afx_msg void OnBnClickedButtonStep04();
	afx_msg void OnBnClickedButtonStep05();
	afx_msg void OnBnClickedButtonStep06();
	afx_msg void OnBnClickedButtonStep07();
	afx_msg void OnBnClickedButtonStep08();
	afx_msg void OnBnClickedButtonStep09();
	afx_msg void OnBnClickedButtonStep10();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnBnClickedButtonAlTest();
};
