// UserConfirmDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncMDll.h"
#include "UserConfirmDlg.h"


// CUserConfirmDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CUserConfirmDlg, CDialog)

CUserConfirmDlg::CUserConfirmDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CUserConfirmDlg::IDD, pParent)
{

}

CUserConfirmDlg::~CUserConfirmDlg()
{
}

void CUserConfirmDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CUserConfirmDlg, CDialog)
END_MESSAGE_MAP()


// CUserConfirmDlg 메시지 처리기입니다.
