#pragma once


// CSetupAutoLoaderManualPage2Dlg 대화 상자입니다.

class CSetupAutoLoaderManualPage2Dlg : public CDialogListPage
{
	DECLARE_DYNCREATE(CSetupAutoLoaderManualPage2Dlg)

	CRect CUIrectSALM; 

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
};
