#pragma once


// CSetupAutoLoaderManualPage1Dlg 대화 상자입니다.

class CSetupAutoLoaderManualPage1Dlg : public CDialogListPage
{
	DECLARE_DYNCREATE(CSetupAutoLoaderManualPage1Dlg)

	CRect CUIrectSALM; 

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
};
