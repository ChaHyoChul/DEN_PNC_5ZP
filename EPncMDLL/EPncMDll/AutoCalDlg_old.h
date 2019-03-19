#pragma once


// CAutoCalDlg 대화 상자입니다.

class CAutoCalDlg : public CDialog
{
	DECLARE_DYNAMIC(CAutoCalDlg)

public:
	CAutoCalDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CAutoCalDlg();

// 대화 상자 데이터입니다.
	enum { IDD = 103 }; //IDD_DIALOG_AUTOCAL };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
};
