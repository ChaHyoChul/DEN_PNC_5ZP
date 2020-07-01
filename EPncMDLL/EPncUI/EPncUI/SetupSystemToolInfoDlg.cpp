// SetupSystemToolInfoDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "SetupSystemToolInfoDlg.h"
#include "MsgDlg.h"
#include "MsgDlgThread.h"

// CSetupSystemToolInfoDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CSetupSystemToolInfoDlg, CDialog)

CSetupSystemToolInfoDlg::CSetupSystemToolInfoDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSetupSystemToolInfoDlg::IDD, pParent)
{

}

CSetupSystemToolInfoDlg::~CSetupSystemToolInfoDlg()
{
}

void CSetupSystemToolInfoDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_BUTTON_HOUR, btnHour_);
	DDX_Control(pDX, IDC_BUTTON_MIN, btnMin_);
	DDX_Control(pDX, IDC_BUTTON_SEC, btnSec_);
}

//////////////////////////////////////////////////////////////////////////

BEGIN_MESSAGE_MAP(CSetupSystemToolInfoDlg, CDialog)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BUTTON_CLOSE, &CSetupSystemToolInfoDlg::OnBnClickedButtonClose)
	ON_BN_CLICKED(IDC_BUTTON_HOUR, &CSetupSystemToolInfoDlg::OnBnClickedButtonHour)
	ON_BN_CLICKED(IDC_BUTTON_MIN, &CSetupSystemToolInfoDlg::OnBnClickedButtonMin)
	ON_BN_CLICKED(IDC_BUTTON_SEC, &CSetupSystemToolInfoDlg::OnBnClickedButtonSec)
	ON_BN_CLICKED(IDC_BUTTON_RESET, &CSetupSystemToolInfoDlg::OnBnClickedButtonReset)
	ON_BN_CLICKED(IDC_BUTTON_SET, &CSetupSystemToolInfoDlg::OnBnClickedButtonSet)
END_MESSAGE_MAP()

//////////////////////////////////////////////////////////////////////////
// CSetupSystemToolInfoDlg 메시지 처리기입니다.
//////////////////////////////////////////////////////////////////////////

BOOL CSetupSystemToolInfoDlg::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE))
		return TRUE;

	return CDialog::PreTranslateMessage(pMsg);
}

BOOL CSetupSystemToolInfoDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	//////////////////////////////////////////////////////////////////////////
	if (pa::GET_CURRENT_USERMODE() == pa::USER_MODE_USR || pa::GET_CURRENT_USERMODE() == pa::USER_MODE_MGR)
	{
		((CButton*)GetDlgItem(IDC_BUTTON_HOUR))->EnableWindow(FALSE);
		((CButton*)GetDlgItem(IDC_BUTTON_MIN))->EnableWindow(FALSE);
		((CButton*)GetDlgItem(IDC_BUTTON_SEC))->EnableWindow(FALSE);
		((CButton*)GetDlgItem(IDC_BUTTON_SET))->ShowWindow(SW_HIDE);
		((CButton*)GetDlgItem(IDC_BUTTON_RESET))->ShowWindow(SW_HIDE);
	}

	//////////////////////////////////////////////////////////////////////////

	fntEdit_.CreateFont(
		20, 0, 
		0, 0, FW_BOLD, //FW_NORMAL, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") ); //_T("Courier New") ); //_T("MS Sans Serif") );

	btnHour_.SetFont( &fntEdit_, FALSE );
	btnMin_.SetFont( &fntEdit_, FALSE );
	btnSec_.SetFont( &fntEdit_, FALSE );

	//////////////////////////////////////////////////////////////////////////

	fntButton_.CreateFont(
		17, 0,
		0, 0, FW_BOLD, //FW_NORMAL, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") ); //_T("Courier New") ); //_T("MS Sans Serif") );

	((CStatic*)GetDlgItem(IDC_STATIC_LBL_TOTAL_TIME2))->SetFont( &fntButton_, FALSE );
	((CButton*)GetDlgItem(IDC_BUTTON_SET))->SetFont( &fntButton_, FALSE );
	((CButton*)GetDlgItem(IDC_BUTTON_RESET))->SetFont( &fntButton_, FALSE );
	((CButton*)GetDlgItem(IDC_BUTTON_CLOSE))->SetFont( &fntButton_, FALSE );

	//////////////////////////////////////////////////////////////////////////
	// Center Window 
	CenterWindow();
	//////////////////////////////////////////////////////////////////////////

	displayToolInfo();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CSetupSystemToolInfoDlg::OnDestroy()
{
	fntEdit_.DeleteObject();
	fntButton_.DeleteObject();

	CDialog::OnDestroy();
}

void CSetupSystemToolInfoDlg::OnBnClickedButtonClose()
{
	CDialog::OnOK();
}

void CSetupSystemToolInfoDlg::displayToolInfo()
{
	DWORD dwTemp = pa::PPAStatus->GetThreadState()->dwTOTAL_SPINDLE_RUN_TIME;
	CTimeSpan	tms(dwTemp);
	CString		strHour, strMin, strSec;

	strHour.Format( _T("%d"), tms.GetTotalHours() );
	strMin.Format( _T("%d"), tms.GetMinutes() );
	strSec.Format( _T("%d"), tms.GetSeconds() );

	btnHour_.SetWindowText( strHour );
	btnMin_.SetWindowText( strMin );
	btnSec_.SetWindowText( strSec );

}

#include "NumericInputDlg.h"

void CSetupSystemToolInfoDlg::OnBnClickedButtonHour()
{
	CNumericInputDlg dlg;
	CString strTemp;
	btnHour_.GetWindowText( strTemp );
	int prev_num = _ttoi(strTemp);

	dlg.SetIsFloatType( FALSE );
	dlg.SetPrevNumber( prev_num );
	dlg.SetProperty( 0 );

	if( dlg.DoModal() == IDOK ) {
		strTemp = dlg.GetNumber();
		int nMin = _ttoi( strTemp );
		if( nMin >= 0 ) {
			btnHour_.SetWindowText( dlg.GetNumber() );
		}
	}

}

void CSetupSystemToolInfoDlg::OnBnClickedButtonMin()
{
	CNumericInputDlg dlg;
	CString strTemp;
	btnMin_.GetWindowText( strTemp );
	int prev_num = _ttoi(strTemp);

	dlg.SetIsFloatType( FALSE );
	dlg.SetPrevNumber( prev_num );
	dlg.SetProperty( 0 );

	if( dlg.DoModal() == IDOK ) {
		strTemp = dlg.GetNumber();
		int nMin = _ttoi( strTemp );
		if( nMin >= 0 && nMin <= 59 ) {
			btnMin_.SetWindowText( dlg.GetNumber() );
		}
	}

}

void CSetupSystemToolInfoDlg::OnBnClickedButtonSec()
{
	CNumericInputDlg dlg;
	CString strTemp;
	btnSec_.GetWindowText( strTemp );
	int prev_num = _ttoi(strTemp);

	dlg.SetIsFloatType( FALSE );
	dlg.SetPrevNumber( prev_num );
	dlg.SetProperty( 0 );

	if( dlg.DoModal() == IDOK ) {
		strTemp = dlg.GetNumber();
		int nMin = _ttoi( strTemp );
		if( nMin >= 0 && nMin <= 59 ) {
			btnSec_.SetWindowText( dlg.GetNumber() );
		}
	}

}

// 시간을 초기화 한다 
void CSetupSystemToolInfoDlg::OnBnClickedButtonReset()
{
	CString strMsg;

	strMsg.Format( _T("Do you want to reset total time ?") );

	CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_OKCANCEL, CMsgDlg::ICON_QUEST, strMsg );
	CMsgDlg::EN_RET hRet = CMsgDlgThread::GetInstance()->Wait();

	if( hRet == CMsgDlg::RET_OK ) 
	{
		pa::PPAStatus->GetThreadState()->dwTOTAL_SPINDLE_RUN_TIME = 0;

		PPNC_IPC_CLIENT->SaveToolTotalTime();
	}

	displayToolInfo();
}

// 시간을 변경한다 
void CSetupSystemToolInfoDlg::OnBnClickedButtonSet()
{
	CString strMsg;
	CString strHour, strMin, strSec;
	int		nHour, nMin, nSec;

	strMsg.Format( _T("Do you want to change total time ?") );

	CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_OKCANCEL, CMsgDlg::ICON_QUEST, strMsg );
	CMsgDlg::EN_RET hRet = CMsgDlgThread::GetInstance()->Wait();

	if( hRet == CMsgDlg::RET_OK ) 
	{
		btnHour_.GetWindowText( strHour );
		btnMin_.GetWindowText( strMin );
		btnSec_.GetWindowText( strSec );

		nHour	= _ttoi( strHour );
		nMin	= _ttoi( strMin );
		nSec	= _ttoi( strSec );

		DWORD dwTotal = (nHour*60*60) + (nMin*60) + nSec;
		pa::PPAStatus->GetThreadState()->dwTOTAL_SPINDLE_RUN_TIME = dwTotal;

		PPNC_IPC_CLIENT->SaveToolTotalTime();
	}

	displayToolInfo();
}
