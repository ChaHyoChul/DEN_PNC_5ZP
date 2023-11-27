// SetupSystemChangeIPManualDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "SetupSystemChangeIPDlg.h"
#include "SetupSystemChangeIPManualDlg.h"
#include "NumericInputDlg.h"
#include "MsgDlg.h"
#include "MsgDlgThread.h"

// CSetupSystemChangeIPManualDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CSetupSystemChangeIPManualDlg, CDialog)

CSetupSystemChangeIPManualDlg::CSetupSystemChangeIPManualDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSetupSystemChangeIPManualDlg::IDD, pParent)
{

}

CSetupSystemChangeIPManualDlg::~CSetupSystemChangeIPManualDlg()
{
}

void CSetupSystemChangeIPManualDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

//////////////////////////////////////////////////////////////////////////

BEGIN_MESSAGE_MAP(CSetupSystemChangeIPManualDlg, CDialog)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BUTTON_CLOSE, &CSetupSystemChangeIPManualDlg::OnBnClickedButtonClose)
	ON_BN_CLICKED(IDC_BUTTON_MC_1, &CSetupSystemChangeIPManualDlg::OnBnClickedButtonMc1)
	ON_BN_CLICKED(IDC_BUTTON_MC_2, &CSetupSystemChangeIPManualDlg::OnBnClickedButtonMc2)
	ON_BN_CLICKED(IDC_BUTTON_MC_3, &CSetupSystemChangeIPManualDlg::OnBnClickedButtonMc3)
	ON_BN_CLICKED(IDC_BUTTON_MC_4, &CSetupSystemChangeIPManualDlg::OnBnClickedButtonMc4)
	ON_BN_CLICKED(IDC_BUTTON_IO_1, &CSetupSystemChangeIPManualDlg::OnBnClickedButtonIo1)
	ON_BN_CLICKED(IDC_BUTTON_IO_2, &CSetupSystemChangeIPManualDlg::OnBnClickedButtonIo2)
	ON_BN_CLICKED(IDC_BUTTON_IO_3, &CSetupSystemChangeIPManualDlg::OnBnClickedButtonIo3)
	ON_BN_CLICKED(IDC_BUTTON_IO_4, &CSetupSystemChangeIPManualDlg::OnBnClickedButtonIo4)
	ON_BN_CLICKED(IDC_BUTTON_PC_1, &CSetupSystemChangeIPManualDlg::OnBnClickedButtonPc1)
	ON_BN_CLICKED(IDC_BUTTON_PC_2, &CSetupSystemChangeIPManualDlg::OnBnClickedButtonPc2)
	ON_BN_CLICKED(IDC_BUTTON_PC_3, &CSetupSystemChangeIPManualDlg::OnBnClickedButtonPc3)
	ON_BN_CLICKED(IDC_BUTTON_PC_4, &CSetupSystemChangeIPManualDlg::OnBnClickedButtonPc4)
	ON_BN_CLICKED(IDC_BUTTON_CHANGE_IP, &CSetupSystemChangeIPManualDlg::OnBnClickedButtonChangeIp)
END_MESSAGE_MAP()

//////////////////////////////////////////////////////////////////////////
// CSetupSystemChangeIPManualDlg 메시지 처리기입니다.
//////////////////////////////////////////////////////////////////////////

BOOL CSetupSystemChangeIPManualDlg::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE))
		return TRUE;

	return CDialog::PreTranslateMessage(pMsg);
}

BOOL CSetupSystemChangeIPManualDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	fntStatic_.CreateFont( 
		15, 0, 
		0, 0, FW_BOLD, //FW_NORMAL, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") ); 

	fntButton_.CreateFont( 
		17, 0, 
		0, 0, FW_BOLD, //FW_NORMAL, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") ); 

	fntButton2_.CreateFont( 
		17, 0, 
		0, 0, FW_BOLD, //FW_NORMAL, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") );

	SetFont( &fntStatic_, TRUE );

	((CStatic*)GetDlgItem(IDC_STATIC_MC_IP))->SetFont( &fntStatic_, TRUE );
	((CStatic*)GetDlgItem(IDC_STATIC_IO_IP))->SetFont( &fntStatic_, TRUE );

	((CButton*)GetDlgItem(IDC_BUTTON_MC_1))->SetFont( &fntButton_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_MC_2))->SetFont( &fntButton_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_MC_3))->SetFont( &fntButton_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_MC_4))->SetFont( &fntButton_, TRUE );

	((CButton*)GetDlgItem(IDC_BUTTON_IO_1))->SetFont( &fntButton_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_IO_2))->SetFont( &fntButton_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_IO_3))->SetFont( &fntButton_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_IO_4))->SetFont( &fntButton_, TRUE );

	((CButton*)GetDlgItem(IDC_BUTTON_PC_1))->SetFont( &fntButton_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_PC_2))->SetFont( &fntButton_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_PC_3))->SetFont( &fntButton_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_PC_4))->SetFont( &fntButton_, TRUE );

	((CButton*)GetDlgItem(IDC_BUTTON_CLOSE))->SetFont( &fntButton2_, TRUE );

	init_control();

	//////////////////////////////////////////////////////////////////////////
	// Center Window 
	CRect rcWnd;
	GetWindowRect( &rcWnd );
	int xpos = 1024/2 - rcWnd.Width()/2;
	int ypos = 768/2 - rcWnd.Height()/2;
	SetWindowPos( &wndTopMost, xpos, ypos, 0, 0, SWP_NOSIZE|SWP_SHOWWINDOW );

	CenterWindow();

	//////////////////////////////////////////////////////////////////////////
	
	return TRUE;	// return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CSetupSystemChangeIPManualDlg::OnDestroy()
{
	fntStatic_.DeleteObject();
	fntButton_.DeleteObject();
	fntButton2_.DeleteObject();

	CDialog::OnDestroy();
}

void CSetupSystemChangeIPManualDlg::OnBnClickedButtonClose()
{
	CDialog::OnOK();
}

void CSetupSystemChangeIPManualDlg::init_control()
{
	CString strPA_IP;
	CString strIO_IP;
	CString strPC_IP;

	CString strPA[4];
	CString strIO[4];
	CString strPC[4];

	int i;

	strPA_IP.Format( _T("%s"), pa::PPAStatus->GetThreadState()->szPA_IP_ARRD );
	for( i = 0; i<3; i++ ) {
		strPA[i] = strPA_IP.Left( strPA_IP.Find( _T(".") ) );
		strPA_IP = strPA_IP.Right( strPA_IP.GetLength() - strPA_IP.Find( _T(".") ) - 1 );
	}
	strPA[i] = strPA_IP;

	strIO_IP.Format( _T("%s"), pa::PPAStatus->GetThreadState()->szCANTOPS_IP_ADDR );
	for( i = 0; i<3; i++ ) {
		strIO[i] = strIO_IP.Left( strIO_IP.Find( _T(".") ) );
		strIO_IP = strIO_IP.Right( strIO_IP.GetLength() - strIO_IP.Find( _T(".") ) - 1 );
	}
	strIO[i] = strIO_IP;

	strPC_IP.Format(_T("%s"), CSetupSystemChangeIPDlg::GetPCIpAddress());
	for( i = 0; i<3; i++ ) {
		strPC[i] = strPC_IP.Left( strPC_IP.Find( _T(".") ) );
		strPC_IP = strPC_IP.Right( strPC_IP.GetLength() - strPC_IP.Find( _T(".") ) - 1 );
	}
	strPC[i] = strPC_IP;

	strPA_IP.Format( _T("%s"), pa::PPAStatus->GetThreadState()->szPA_IP_ARRD );
	strIO_IP.Format( _T("%s"), pa::PPAStatus->GetThreadState()->szCANTOPS_IP_ADDR );
	strPC_IP.Format(_T("%s"), CSetupSystemChangeIPDlg::GetPCIpAddress());

	((CStatic*)GetDlgItem(IDC_STATIC_MC_IP))->SetWindowText( strPA_IP );
	((CStatic*)GetDlgItem(IDC_STATIC_IO_IP))->SetWindowText( strIO_IP );
	((CStatic*)GetDlgItem(IDC_STATIC_PC_IP))->SetWindowText( strPC_IP );

	((CButton*)GetDlgItem(IDC_BUTTON_MC_1))->SetWindowText( strPA[0] );
	((CButton*)GetDlgItem(IDC_BUTTON_MC_2))->SetWindowText( strPA[1] );
	((CButton*)GetDlgItem(IDC_BUTTON_MC_3))->SetWindowText( strPA[2] );
	((CButton*)GetDlgItem(IDC_BUTTON_MC_4))->SetWindowText( strPA[3] );

	((CButton*)GetDlgItem(IDC_BUTTON_IO_1))->SetWindowText( strIO[0] );
	((CButton*)GetDlgItem(IDC_BUTTON_IO_2))->SetWindowText( strIO[1] );
	((CButton*)GetDlgItem(IDC_BUTTON_IO_3))->SetWindowText( strIO[2] );
	((CButton*)GetDlgItem(IDC_BUTTON_IO_4))->SetWindowText( strIO[3] );

	((CButton*)GetDlgItem(IDC_BUTTON_PC_1))->SetWindowText( strPC[0] );
	((CButton*)GetDlgItem(IDC_BUTTON_PC_2))->SetWindowText( strPC[1] );
	((CButton*)GetDlgItem(IDC_BUTTON_PC_3))->SetWindowText( strPC[2] );
	((CButton*)GetDlgItem(IDC_BUTTON_PC_4))->SetWindowText( strPC[3] );
}

void CSetupSystemChangeIPManualDlg::OnBnClickedButtonMc1() { get_num( IDC_BUTTON_MC_1, TRUE ); }
void CSetupSystemChangeIPManualDlg::OnBnClickedButtonMc2() { get_num( IDC_BUTTON_MC_2, TRUE ); }
void CSetupSystemChangeIPManualDlg::OnBnClickedButtonMc3() { get_num( IDC_BUTTON_MC_3, TRUE ); }
void CSetupSystemChangeIPManualDlg::OnBnClickedButtonMc4() { get_num( IDC_BUTTON_MC_4, TRUE ); }

void CSetupSystemChangeIPManualDlg::OnBnClickedButtonIo1() { get_num( IDC_BUTTON_IO_1, TRUE ); }
void CSetupSystemChangeIPManualDlg::OnBnClickedButtonIo2()	{ get_num( IDC_BUTTON_IO_2, TRUE ); }
void CSetupSystemChangeIPManualDlg::OnBnClickedButtonIo3()	{ get_num( IDC_BUTTON_IO_3, TRUE ); }
void CSetupSystemChangeIPManualDlg::OnBnClickedButtonIo4()	{ get_num( IDC_BUTTON_IO_4, TRUE ); }

void CSetupSystemChangeIPManualDlg::OnBnClickedButtonPc1() { get_num( IDC_BUTTON_PC_1, TRUE ); }
void CSetupSystemChangeIPManualDlg::OnBnClickedButtonPc2() { get_num( IDC_BUTTON_PC_2, TRUE ); }
void CSetupSystemChangeIPManualDlg::OnBnClickedButtonPc3() { get_num( IDC_BUTTON_PC_3, TRUE ); }
void CSetupSystemChangeIPManualDlg::OnBnClickedButtonPc4() { get_num( IDC_BUTTON_PC_4, TRUE ); }

void CSetupSystemChangeIPManualDlg::get_num( UINT nButtonID, BOOL isIP )
{
	CNumericInputDlg dlg;
	CString strTemp;
	
	((CButton*)GetDlgItem(nButtonID))->GetWindowText( strTemp );

	dlg.SetIsFloatType( FALSE );
	dlg.SetPrevNumber( (int)_ttoi((LPCTSTR)strTemp) );
	
	if( dlg.DoModal() == IDOK )
	{
		int nVal = (int)_ttoi( (LPCTSTR)dlg.GetNumber() );

		if( (nVal >= 0 && nVal <= 255) || (isIP == FALSE) ) 
		{
			strTemp.Format( _T("%d"), nVal );
			((CButton*)GetDlgItem(nButtonID))->SetWindowText( strTemp );
		}
		else 
		{
			// 데이터 범위 에러 
			strTemp.Format( _T("enter data in the range of 0 to 255") );
			CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strTemp );
			CMsgDlgThread::GetInstance()->Wait();
		}
	}
}

void CSetupSystemChangeIPManualDlg::SaveIPPreset(CString preset1, CString preset2, CString preset3)
{
	CCEIniFile	hIniFile;
	hIniFile.Open( IP_PRESET_FILEPATH );

	hIniFile.SetValue( _T("IPPreset"), _T("IPPreset1"), preset1 );
	hIniFile.SetValue( _T("IPPreset"), _T("IPPreset2"), preset2 );
	hIniFile.SetValue( _T("IPPreset"), _T("IPPreset3"), preset3 );

	hIniFile.Close();
}

void CSetupSystemChangeIPManualDlg::ChangeIpPAIO(pa::EN_CHANGE_IP DeviceType)
{
	CString strMsg;
	CString strPAIO[4];
	CString strNEW_PAIO;

	switch (DeviceType)
	{
	case pa::PA_IP:
		{
			((CButton*)GetDlgItem(IDC_BUTTON_MC_1))->GetWindowText( strPAIO[0] );
			((CButton*)GetDlgItem(IDC_BUTTON_MC_2))->GetWindowText( strPAIO[1] );
			((CButton*)GetDlgItem(IDC_BUTTON_MC_3))->GetWindowText( strPAIO[2] );
			((CButton*)GetDlgItem(IDC_BUTTON_MC_4))->GetWindowText( strPAIO[3] );

			strNEW_PAIO = CreateIPString(strPAIO[0], strPAIO[1], strPAIO[2], strPAIO[3]);
			SaveIPPreset(strPAIO[0], strPAIO[1], strPAIO[2]);		// 앞에 세자리를 .ini파일에 저장
			hcutil::UNICODE_TO_ASCII( (wchar_t*)(LPCTSTR)strNEW_PAIO, pa::PPAStatus->GetThreadState()->szNEW_PA_IP_ADDR, 32);
			break;
		}

	case pa::IO_IP:
		{
			((CButton*)GetDlgItem(IDC_BUTTON_IO_1))->GetWindowText( strPAIO[0] );
			((CButton*)GetDlgItem(IDC_BUTTON_IO_2))->GetWindowText( strPAIO[1] );
			((CButton*)GetDlgItem(IDC_BUTTON_IO_3))->GetWindowText( strPAIO[2] );
			((CButton*)GetDlgItem(IDC_BUTTON_IO_4))->GetWindowText( strPAIO[3] );

			strNEW_PAIO = CreateIPString(strPAIO[0], strPAIO[1], strPAIO[2], strPAIO[3]);
			SaveIPPreset(strPAIO[0], strPAIO[1], strPAIO[2]);		// 앞에 세자리를 .ini파일에 저장
			hcutil::UNICODE_TO_ASCII( (wchar_t*)(LPCTSTR)strNEW_PAIO, pa::PPAStatus->GetThreadState()->szNEW_CANTOPS_IP_ADDR, 32);
			break;
		}
	}

	pa::PPAStatus->SetIpcCommandComplete( FALSE );
	PPNC_IPC_CLIENT->ChangeIPAddress(DeviceType);
	Sleep(1000);
	DWORD dwTime = GetTickCount();
	while( pa::PPAStatus->GetThreadState()->bIpcCmdComplete_ == FALSE ) {
		if( ( GetTickCount() - dwTime ) > 60*1000 ) {
			// 에러 
			strMsg.Format( _T("Timeout error") );
			CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_WAIT, CMsgDlg::ICON_ERROR, strMsg );
			CMsgDlgThread::GetInstance()->Wait();
			return ;
		}
		Sleep( 100 );
	}
}

void CSetupSystemChangeIPManualDlg::ChangeIpPC()
{
	LPCTSTR				pNewIP;
	STARTUPINFO			si;
	PROCESS_INFORMATION	pi;
	DWORD	dwRet = 0;

	memset( (void*)&si, 0, sizeof(STARTUPINFO) );
	memset( (void*)&pi, 0, sizeof(PROCESS_INFORMATION) );

	si.cb = sizeof(si);

	CString strPC[4];

	((CButton*)GetDlgItem(IDC_BUTTON_PC_1))->GetWindowText( strPC[0] );
	((CButton*)GetDlgItem(IDC_BUTTON_PC_2))->GetWindowText( strPC[1] );
	((CButton*)GetDlgItem(IDC_BUTTON_PC_3))->GetWindowText( strPC[2] );
	((CButton*)GetDlgItem(IDC_BUTTON_PC_4))->GetWindowText( strPC[3] );

	CString strNEW_PC;
	strNEW_PC = CreateIPString(strPC[0], strPC[1], strPC[2], strPC[3]);

	pNewIP = strNEW_PC;

	TCHAR szCmd[512];
	memset((void*)szCmd, 0, sizeof(TCHAR)*512);
	_stprintf( szCmd, _T("netsh interface ip set address \"DS200\" static %s 255.255.255.0 "), strNEW_PC );

	if( CreateProcess( NULL, szCmd, NULL, NULL, NULL, NULL, NULL, NULL, &si, &pi ) )
	{
		// 에러
		dwRet = GetLastError();
	}
	else 
	{
		ResumeThread( pi.hThread );
		Sleep( 10 );

		CloseHandle( pi.hProcess );
		CloseHandle( pi.hThread );
	}
}

CString CSetupSystemChangeIPManualDlg::CreateIPString(CString ip1, CString ip2, CString ip3, CString ip4)
{
	return ip1 + CString(_T(".")) + ip2 + CString(_T(".")) + ip3 + CString(_T(".")) + ip4;
}

void CSetupSystemChangeIPManualDlg::OnBnClickedButtonChangeIp()
{
	CString strMsg;
	CMsgDlg::EN_RET ret;

	strMsg.Format( _T("Do you want to change the IP address ?") );
	CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_OKCANCEL, CMsgDlg::ICON_QUEST, strMsg );
	ret = CMsgDlgThread::GetInstance()->Wait();

	if( ret == CMsgDlg::RET_OK )
	{
		strMsg.Format( _T("wait... changing ip...") );
		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_WAIT, CMsgDlg::ICON_INFO, strMsg );

		ChangeIpPAIO(pa::PA_IP);
		ChangeIpPAIO(pa::IO_IP);
		ChangeIpPC();

		// 2023.10.31 
		pa::PPAStatus->SetIpcCommandComplete(FALSE);
		PPNC_IPC_CLIENT->SendSaveFlash();
		Sleep(100);
		DWORD dwTime = GetTickCount();
		while (pa::PPAStatus->GetThreadState()->bIpcCmdComplete_ == FALSE)
		{
			if ((GetTickCount() - dwTime) > 10000)
			{
				strMsg.Format( _T("Timeout error: send save flash data") );
				CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strMsg );
				CMsgDlgThread::GetInstance()->Wait();
				return ;
			}
			Sleep(500);
		}
		// 

		if (pa::PPAStatus->GetThreadState()->isPAIPChanged || pa::PPAStatus->GetThreadState()->isIOIPChanged)
		{
			strMsg.Format( _T("ip change complete !\nPlease restart the machine.") );
		}
		else
		{
			strMsg.Format( _T("ip change fail... \nPlease restart the machine.") );
		}
			
		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_WAIT, CMsgDlg::ICON_INFO, strMsg );
		CMsgDlgThread::GetInstance()->Wait();
	}
}