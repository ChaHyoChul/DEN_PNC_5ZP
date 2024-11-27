// AutoloaderLongRunTestDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "AutoloaderLongRunTestDlg.h"


// CAutoloaderLongRunTestDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CAutoloaderLongRunTestDlg, CDialog)

CAutoloaderLongRunTestDlg::CAutoloaderLongRunTestDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CAutoloaderLongRunTestDlg::IDD, pParent)
	, bSelectSlot08_(FALSE)
	, bSelectSlot07_(FALSE)
	, bSelectSlot06_(FALSE)
	, bSelectSlot05_(FALSE)
	, bSelectSlot04_(FALSE)
	, bSelectSlot03_(FALSE)
	, bSelectSlot02_(FALSE)
	, bSelectSlot01_(FALSE)
{

}

CAutoloaderLongRunTestDlg::~CAutoloaderLongRunTestDlg()
{
}

void CAutoloaderLongRunTestDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Check(pDX, IDC_CHECK_SLOT_8, bSelectSlot08_);
	DDX_Check(pDX, IDC_CHECK_SLOT_7, bSelectSlot07_);
	DDX_Check(pDX, IDC_CHECK_SLOT_6, bSelectSlot06_);
	DDX_Check(pDX, IDC_CHECK_SLOT_5, bSelectSlot05_);
	DDX_Check(pDX, IDC_CHECK_SLOT_4, bSelectSlot04_);
	DDX_Check(pDX, IDC_CHECK_SLOT_3, bSelectSlot03_);
	DDX_Check(pDX, IDC_CHECK_SLOT_2, bSelectSlot02_);
	DDX_Check(pDX, IDC_CHECK_SLOT_1, bSelectSlot01_);
}


BEGIN_MESSAGE_MAP(CAutoloaderLongRunTestDlg, CDialog)
	ON_BN_CLICKED(IDC_BUTTON_START, &CAutoloaderLongRunTestDlg::OnBnClickedButtonStart)
	ON_BN_CLICKED(IDC_BUTTON_STOP, &CAutoloaderLongRunTestDlg::OnBnClickedButtonStop)
	ON_BN_CLICKED(IDC_BUTTON_CLOSE, &CAutoloaderLongRunTestDlg::OnBnClickedButtonClose)
	ON_WM_TIMER()
END_MESSAGE_MAP()

// CAutoloaderLongRunTestDlg 메시지 처리기입니다.

BOOL CAutoloaderLongRunTestDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	SetTimer(1, 1000, FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CAutoloaderLongRunTestDlg::OnBnClickedButtonStart()
{
	UpdateData(TRUE);

	pa::PPAStatus->GetThreadState()->b5ZP_Autoloader_LongRun_Select_Slot_[0] = bSelectSlot01_;
	pa::PPAStatus->GetThreadState()->b5ZP_Autoloader_LongRun_Select_Slot_[1] = bSelectSlot02_;
	pa::PPAStatus->GetThreadState()->b5ZP_Autoloader_LongRun_Select_Slot_[2] = bSelectSlot03_;
	pa::PPAStatus->GetThreadState()->b5ZP_Autoloader_LongRun_Select_Slot_[3] = bSelectSlot04_;
	pa::PPAStatus->GetThreadState()->b5ZP_Autoloader_LongRun_Select_Slot_[4] = bSelectSlot05_;
	pa::PPAStatus->GetThreadState()->b5ZP_Autoloader_LongRun_Select_Slot_[5] = bSelectSlot06_;
	pa::PPAStatus->GetThreadState()->b5ZP_Autoloader_LongRun_Select_Slot_[6] = bSelectSlot07_;
	pa::PPAStatus->GetThreadState()->b5ZP_Autoloader_LongRun_Select_Slot_[7] = bSelectSlot08_;

	PPNC_IPC_CLIENT->Start_Autoloader_LongRun_Test();
}

void CAutoloaderLongRunTestDlg::OnBnClickedButtonStop()
{
	((CButton*)GetDlgItem(IDC_BUTTON_STOP))->EnableWindow(FALSE);
	PPNC_IPC_CLIENT->Stop_Autoloader_LongRun_Test();
}

void CAutoloaderLongRunTestDlg::OnBnClickedButtonClose()
{
	KillTimer(1);
	CDialog::OnOK();
}


void CAutoloaderLongRunTestDlg::OnTimer(UINT_PTR nIDEvent)
{
	// 버튼의 상태를 제어 한다 
	pa::EN_RUNMODE prevRunMode = pa::EN_RUNMODE::RUNMODE_NUM;
	pa::EN_RUNMODE currRunMode = pa::PPAStatus->GetThreadState()->hRunMode;

	KillTimer(1);

	if (currRunMode != prevRunMode)
	{
		prevRunMode = currRunMode;

		if (currRunMode == pa::RUNMODE_STOP)
		{
			((CButton*)GetDlgItem(IDC_CHECK_SLOT_1))->EnableWindow(TRUE);
			((CButton*)GetDlgItem(IDC_CHECK_SLOT_2))->EnableWindow(TRUE);
			((CButton*)GetDlgItem(IDC_CHECK_SLOT_3))->EnableWindow(TRUE);
			((CButton*)GetDlgItem(IDC_CHECK_SLOT_4))->EnableWindow(TRUE);
			((CButton*)GetDlgItem(IDC_CHECK_SLOT_5))->EnableWindow(TRUE);
			((CButton*)GetDlgItem(IDC_CHECK_SLOT_6))->EnableWindow(TRUE);
			((CButton*)GetDlgItem(IDC_CHECK_SLOT_7))->EnableWindow(TRUE);
			((CButton*)GetDlgItem(IDC_CHECK_SLOT_8))->EnableWindow(TRUE);
			((CButton*)GetDlgItem(IDC_BUTTON_START))->EnableWindow(TRUE);
			((CButton*)GetDlgItem(IDC_BUTTON_STOP))->EnableWindow(FALSE);
			((CButton*)GetDlgItem(IDC_BUTTON_CLOSE))->EnableWindow(TRUE);
		}
		else if (currRunMode == pa::RUNMODE_ERROR)
		{
			((CButton*)GetDlgItem(IDC_CHECK_SLOT_1))->EnableWindow(FALSE);
			((CButton*)GetDlgItem(IDC_CHECK_SLOT_2))->EnableWindow(FALSE);
			((CButton*)GetDlgItem(IDC_CHECK_SLOT_3))->EnableWindow(FALSE);
			((CButton*)GetDlgItem(IDC_CHECK_SLOT_4))->EnableWindow(FALSE);
			((CButton*)GetDlgItem(IDC_CHECK_SLOT_5))->EnableWindow(FALSE);
			((CButton*)GetDlgItem(IDC_CHECK_SLOT_6))->EnableWindow(FALSE);
			((CButton*)GetDlgItem(IDC_CHECK_SLOT_7))->EnableWindow(FALSE);
			((CButton*)GetDlgItem(IDC_CHECK_SLOT_8))->EnableWindow(FALSE);
			((CButton*)GetDlgItem(IDC_BUTTON_START))->EnableWindow(FALSE);
			((CButton*)GetDlgItem(IDC_BUTTON_STOP))->EnableWindow(FALSE);
			((CButton*)GetDlgItem(IDC_BUTTON_CLOSE))->EnableWindow(TRUE);
		}
		else 
		{
			((CButton*)GetDlgItem(IDC_CHECK_SLOT_1))->EnableWindow(FALSE);
			((CButton*)GetDlgItem(IDC_CHECK_SLOT_2))->EnableWindow(FALSE);
			((CButton*)GetDlgItem(IDC_CHECK_SLOT_3))->EnableWindow(FALSE);
			((CButton*)GetDlgItem(IDC_CHECK_SLOT_4))->EnableWindow(FALSE);
			((CButton*)GetDlgItem(IDC_CHECK_SLOT_5))->EnableWindow(FALSE);
			((CButton*)GetDlgItem(IDC_CHECK_SLOT_6))->EnableWindow(FALSE);
			((CButton*)GetDlgItem(IDC_CHECK_SLOT_7))->EnableWindow(FALSE);
			((CButton*)GetDlgItem(IDC_CHECK_SLOT_8))->EnableWindow(FALSE);
			((CButton*)GetDlgItem(IDC_BUTTON_START))->EnableWindow(FALSE);
			((CButton*)GetDlgItem(IDC_BUTTON_STOP))->EnableWindow(TRUE);
			((CButton*)GetDlgItem(IDC_BUTTON_CLOSE))->EnableWindow(FALSE);
		}
	}

	if (IsWindowVisible() == TRUE)
	{
		SetTimer(1, 1000, NULL);
	}

	CDialog::OnTimer(nIDEvent);
}

