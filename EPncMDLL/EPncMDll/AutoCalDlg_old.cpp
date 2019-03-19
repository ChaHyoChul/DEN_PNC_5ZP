// AutoCalDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncMDll.h"
#include "AutoCalDlg.h"


// CAutoCalDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CAutoCalDlg, CDialog)

CAutoCalDlg::CAutoCalDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CAutoCalDlg::IDD, pParent)
{

}

CAutoCalDlg::~CAutoCalDlg()
{
}

void CAutoCalDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CAutoCalDlg, CDialog)
END_MESSAGE_MAP()


// CAutoCalDlg 메시지 처리기입니다.
