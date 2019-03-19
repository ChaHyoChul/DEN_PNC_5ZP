#pragma once


// CEPncMDlg 대화 상자입니다.

class CEPncMDlg : public CDialog
{
	DECLARE_DYNAMIC(CEPncMDlg)

public:
	CEPncMDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CEPncMDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_EPNCM };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
};
