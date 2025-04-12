#pragma once
#include "afxwin.h"
#include "SensorStateWnd.h"
#include "TitleBarWnd.h"

// CSetupAutoLoaderManualPage1Dlg 대화 상자입니다.

class CSetupAutoLoaderManualPage1Dlg : public CDialogListPage
{
	DECLARE_DYNCREATE(CSetupAutoLoaderManualPage1Dlg)

	enum {
		SS_ALR_DOOR_OPEN, SS_ALR_DOOR_CLOSE, 
		SS_ALR_GRIPPER_GRIP, SS_ALR_GRIPPER_UNGRIP,
		SS_ALR_HAND_BACKWARD, SS_ALR_HAND_FORWARD, 
		SS_ALR_ROTATE_CASSETTE, SS_ALR_ROTATE_XYSTAGE,

		SS_XYS_GRIPPER_GRIP, SS_XYS_GRIPPER_UNGRIP, 
		SS_XYS_GRIPPER_UP, SS_XYS_GRIPPER_DOWN,
		SS_XYS_GRIPPER_TO_CASSETTE, SS_XYS_GRIPPER_TO_WORKSPACE, 

		SS_ALR_GRIP_EXIST_BLOCK,

		SS_ALR_ARM_FORWORD, SS_ALR_ARM_BACKWARD, 

		SS_NUM
	};

	CTitleBarWnd*	pTitleBar_ALRManual_;
	CTitleBarWnd*	pTitleBar_XYRManual_;	
	int nSS_ID[SS_NUM];
	CSensorStateWnd	*pSensorStateWnd_[SS_NUM];

	CRect	CUIrectSALM; 
	CBrush	brhBkgnd_;
	CFont	fntOperButton_; 
	CFont	fntEdit_;
	int		nPREV_BARCODE_;

	void init_titlebar_wnd();
	void init_sensor_state_wnd();
	void init_repos_control();
	void init_font_control();
	void reset_block_select_combobox();

	void update_sensor_state();
	void update_button_state();
	void update_barcode_state();

	int get_selected_index();

	void writeLog(LPCTSTR log_msg);

public:
	CSetupAutoLoaderManualPage1Dlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSetupAutoLoaderManualPage1Dlg();

	virtual void StartPageWork();
	virtual void StopPageWork();
	virtual void UpdatePage();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_SETUP_AUTOLOADER_MANUAL_PAGE1 };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	CComboBox cboSelBlockNo_;
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnBnClickedButtonAlrSlotPosition();
	afx_msg void OnBnClickedButtonAlrExchangePosition();
	afx_msg void OnBnClickedButtonAlrBlockSensingPosition();
	afx_msg void OnBnClickedButtonBarcodeSensingPosition();
	afx_msg void OnBnClickedButtonAlrDoorOpen();
	afx_msg void OnBnClickedButtonAlrDoorClose();
	afx_msg void OnBnClickedButtonAlrGripperGrip();
	afx_msg void OnBnClickedButtonAlrGripperUngrip();
	afx_msg void OnBnClickedButtonAlrHandForward();
	afx_msg void OnBnClickedButtonAlrHandBackward();
	afx_msg void OnBnClickedButtonAlrRotateCassette();
	afx_msg void OnBnClickedButtonAlrRotateXystate();
	afx_msg void OnBnClickedButtonAlBarcode();
	afx_msg void OnBnClickedButtonXysMoveExchangingPos();
	afx_msg void OnBnClickedButtonXysMoveMachiningPos();
	afx_msg void OnBnClickedButtonXysGripperGrip();
	afx_msg void OnBnClickedButtonXysGripperUngrip();
	afx_msg void OnBnClickedButtonXysGripperUp();
	afx_msg void OnBnClickedButtonXysGripperDown();
	afx_msg void OnBnClickedButtonXysGripperToCassette();
	afx_msg void OnBnClickedButtonXysGripperToWorkspace();
	afx_msg void OnBnClickedButtonWorkSpaceBlockClamp();
	afx_msg void OnBnClickedButtonWorkSpaceBlockUnclamp();
	afx_msg void OnBnClickedButtonAlrArmForward();
	afx_msg void OnBnClickedButtonAlrArmBackward2();
	afx_msg void OnBnClickedButtonAlrExchangePositionHolderReturn();
	afx_msg void OnBnClickedButtonAlrFirstSlotPosition();
	afx_msg void OnBnClickedButtonAlrAutokoaderInitPosition();
};
