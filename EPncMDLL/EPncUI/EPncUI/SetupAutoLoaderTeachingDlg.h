#pragma once

#include "OptionDataListBox.h"
#include "TitleBarWnd.h"

// CSetupAutoLoaderTechingDlg 대화 상자입니다.

class CSetupAutoLoaderTeachingDlg : public CDialogListPage
{
	DECLARE_DYNCREATE(CSetupAutoLoaderTeachingDlg)

	CTitleBarWnd*		pTitleBar_ALTeaching_;
	COptionDataListBox*	pTeachingDataListBox_;

	CRect	CUIrectSAT; 

	void update_TeachingDataListBox();

public:
	CSetupAutoLoaderTeachingDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSetupAutoLoaderTeachingDlg();

	virtual void StartPageWork();
	virtual void StopPageWork();
	virtual void UpdatePage();

	void UpdateTeachingDataListBox();


// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_SETUP_AUTOLOADER_TEACHING };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	LRESULT OnNotifyPointDataListBox(WPARAM wparam, LPARAM lparam);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};
