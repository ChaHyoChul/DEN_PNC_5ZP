#pragma once

#include "OptionDataListBox.h"
#include "TitleBarWnd.h"
#include "afxwin.h"

// CSetupTeachingAutoCalCoordOffsetDlg 대화 상자입니다.

class CSetupTeachingAutoCalCoordOffsetDlg : public CDialogListPage
{
	DECLARE_DYNCREATE(CSetupTeachingAutoCalCoordOffsetDlg)

	CWnd*				pParent_;
	CTitleBarWnd*		pTitleBarWnd_;
	COptionDataListBox*	pParamListBox_;

	CBrush	brhBkgnd_;		// 배경색 
	CFont	fntBtn_;		// Run 버튼
	CFont	fntText_;
	CFont	fntBtn2_;
	CRect	CUIrectSTAO; 
	
	int 	nIsPressStopButton_;

	void updateButtonState();
	void updateCheckBoxState();

public:
	CSetupTeachingAutoCalCoordOffsetDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSetupTeachingAutoCalCoordOffsetDlg();

	virtual void StartPageWork();
	virtual void StopPageWork();
	virtual void UpdatePage();

	void SetParentWnd( CWnd* pParent ) { pParent_ = pParent; }

	void UpdateOptionListBox();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_SETUP_TEACHING_AUTOCAL_COORD_OFFSET };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	virtual void PreInitDialog();
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	LRESULT OnNotifyPointDataListBox(WPARAM wparam, LPARAM lparam);
	afx_msg void OnTimer(UINT_PTR nIDEvent);

	CButton chkBtnDummy_;
	CButton chkBtnAAxisHoriz_;
	CButton chkBtnXAxisCenter_;
	CButton chkBtnBAxisHoriz_;
	CButton chkBtnYAxisCenter_;
	CButton chkBtnZAxisOrgOffset_;
	afx_msg void OnBnClickedButtonStartStop();
	afx_msg void OnBnClickedCheckDummy();
	afx_msg void OnBnClickedCheckAaxisHoriz();
	afx_msg void OnBnClickedCheckBaxisHoriz();
	afx_msg void OnBnClickedCheckXaxisCenter();
	afx_msg void OnBnClickedCheckYaxisCenter();
	afx_msg void OnBnClickedCheckZaxisOrgOffset();
	CTouchSignalCheckBox chkTouchSignal_;
	afx_msg void OnBnClickedButtonSelectAll();
	afx_msg void OnBnClickedButtonClearAll();
};
