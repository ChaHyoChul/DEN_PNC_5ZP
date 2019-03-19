#pragma once


// CUserConfirmDlg 대화 상자입니다.

class CUserConfirmDlg : public CDialog
{
	DECLARE_DYNAMIC(CUserConfirmDlg)

public:
	CUserConfirmDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CUserConfirmDlg();

// 대화 상자 데이터입니다.
	enum { IDD = 105 }; //IDD_DIALOG_USER_CONFIRM };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
};
