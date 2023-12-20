#pragma once

#include "OptionDataListBox.h"
#include "TitleBarWnd.h"
#include "afxwin.h"

// CSetupMultiOriginAutoTeachDlg 대화 상자입니다.

class CSetupMultiOriginAutoTeachDlg : public CDialogListPage
{
	DECLARE_DYNCREATE(CSetupMultiOriginAutoTeachDlg)

	CWnd*	pParent_;
	CTitleBarWnd*		pTitleBarWnd_;
	COptionDataListBox*	pParamListBox_;
	CSetupMultiOriginHolderWnd* pHolderWnd_;
	CSetupMultiOriginHolderInfoWnd* pHolderInfoWnd_;

	pa::SAutoTeachMultiOrgParam	hTempAutoTeachMultiOrgParam_;	// 데이터 백업용...

	CBrush	brhBkgnd_;		// 배경색 
	CFont	fntComBo_;		// 
	CFont	fntBtn_;		// Run 버튼  
	CFont	fntState_;		// State 문자 
	int		nIsPressStopButton_;	// 

	CRect	CUIrectSTMOA; 

	BOOL	bIsExistDType_;	// DType 유무 
	BOOL	bIsExistRType_;	// RType 유무 
	int		nCoordIndex_;	// ComboBox에서 사용. 선택된 Abutment 타입 인덱스 

	void updateButtonState();
	void updateAbutmemtState();

	void update_init_control();

	void writeLog( LPCTSTR log_msg );

	void update_control_state();

	int nIndexToCoordNo_[10];

	void init_holder_wnd();
	void destroy_holder_wnd();

	void init_holder_info_wnd();
	void destroy_holder_info_wnd();

	void measure_stop_proc();

public:
	CSetupMultiOriginAutoTeachDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSetupMultiOriginAutoTeachDlg();

	virtual void StartPageWork();
	virtual void StopPageWork();
	virtual void UpdatePage();

	void SetParentWnd( CWnd* pParent ) { pParent_ = pParent; }

	void UploadToPC() { }

	void Copy_to_Temp();		// copy_to_temp
	void Copy_to_Original();	// copy_to_original


// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_MULTIORG_AUTO_TEACH };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CComboBox cboSelCoord_;
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	virtual void PreInitDialog();
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	LRESULT OnNotifyPointDataListBox(WPARAM wparam, LPARAM lparam);
	afx_msg void OnBnClickedButtonStartStop();
	afx_msg void OnCbnSelchangeComboSelCoord();
	afx_msg LRESULT OnWindowMove(WPARAM wparam, LPARAM lparam);
	afx_msg void OnStnClickedStaticMsg1();
	afx_msg void OnBnClickedButtonSelectAll();
	afx_msg void OnBnClickedButtonClearAll();
//	CButton chkTouchSignal_;
	CTouchSignalCheckBox chkTouchSignal_;
	afx_msg void OnBnClickedButtonSelectDtype();
	afx_msg void OnBnClickedButtonSelectRtype();
	CButton chkNotUsedAL_;
	afx_msg void OnBnClickedCheckUseAutoloader();
};
