#pragma once
#include "afxwin.h"


// CSetupOptionPage2 대화 상자입니다.

class CSetupOptionPage2 : public CDialogListPage
{
	DECLARE_DYNCREATE(CSetupOptionPage2)

	CWnd* pParentWnd_;

	BOOL	bEnableDownloadButton_;

	CBrush	brhBkgnd_;
	CFont	fntCheckBox_;
	CFont	fntButton_;

	CRect CUIrectSO;

	void initControl();
	void upload_to_pc();
	void updateState();
	void initM28Option();
	void updateControlState();

public:
	CSetupOptionPage2(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSetupOptionPage2();

	void SetParentWnd( CWnd* pParent ) { pParentWnd_ = pParent; }

	virtual void StartPageWork();
	virtual void StopPageWork();
	virtual void UpdatePage();

	void Save(LPCTSTR filename);
	void Load(LPCTSTR filename);

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_SETUP_OPTION_PAGE2 };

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
	CButton chkDemoMode_;
	int nSelectOperationM28_;
	int nToolErrOccureHandingCode_;
	CButton chkInvalidNcCode_;
	CButton chkNcFileTag_;
	CButton chkMachineID_;
	CButton chkTransformCoord_;
	CButton chkUseMoreReadyPos_;
	CButton chkConfirmBeforeMoving_;
	afx_msg void OnBnClickedCheckDemoMode();
	CButton chkAutoSelectM28Type_;
};
