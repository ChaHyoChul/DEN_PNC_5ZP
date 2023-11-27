// SetupSystemChangeIPDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "SetupSystemChangeIPDlg.h"
#include <afxsock.h>
#include "SetupSystemChangeIPManualDlg.h"

#pragma comment(lib, "WS2_32.lib")
#define DESIRED_WINSOCK_VERSION        0x0101
#define MINIMUM_WINSOCK_VERSION        0x0001

//////////////////////////////////////////////////////////////////////////
// CSetupSystemChangeIPDlg 대화 상자입니다.
//////////////////////////////////////////////////////////////////////////

IMPLEMENT_DYNAMIC(CSetupSystemChangeIPDlg, CDialog)

CSetupSystemChangeIPDlg::CSetupSystemChangeIPDlg(CWnd* pParent /*=NULL*/)
: CDialog(CSetupSystemChangeIPDlg::IDD, pParent)
{

}

CSetupSystemChangeIPDlg::~CSetupSystemChangeIPDlg()
{
}

void CSetupSystemChangeIPDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_PRESET, m_ComboPreset);
}

//////////////////////////////////////////////////////////////////////////

BEGIN_MESSAGE_MAP(CSetupSystemChangeIPDlg, CDialog)
	ON_BN_CLICKED(IDC_BUTTON_CLOSE, &CSetupSystemChangeIPDlg::OnBnClickedButtonClose)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BUTTON_MAXXLINK_LISTEN_PORT_NO, &CSetupSystemChangeIPDlg::OnBnClickedButtonMaxxlinkListenPortNo)
	ON_BN_CLICKED(IDC_BUTTON_MAXXLINK_FILERECEVIER_PORT_NO, &CSetupSystemChangeIPDlg::OnBnClickedButtonMaxxlinkFilerecevierPortNo)
	ON_BN_CLICKED(IDC_BUTTON_REMOTEPNC_LISTEN_PORT_NO, &CSetupSystemChangeIPDlg::OnBnClickedButtonRemotepncListenPortNo)
	ON_BN_CLICKED(IDC_BUTTON_REMOTEPNC_FILERECEIVER_PORT_NO, &CSetupSystemChangeIPDlg::OnBnClickedButtonRemotepncFilereceiverPortNo)
	ON_BN_CLICKED(IDC_BUTTON_CHANGE_IP, &CSetupSystemChangeIPDlg::OnBnClickedButtonChangeIp)
	ON_BN_CLICKED(IDC_BUTTON_CHANGE_PORT_NO, &CSetupSystemChangeIPDlg::OnBnClickedButtonChangePortNo)
	ON_BN_CLICKED(IDC_BUTTON_CHANGE_IP_MANUAL, &CSetupSystemChangeIPDlg::OnBnClickedButtonChangeIpManual)
END_MESSAGE_MAP()

//////////////////////////////////////////////////////////////////////////
// CSetupSystemChangeIPDlg 메시지 처리기입니다.
//////////////////////////////////////////////////////////////////////////

BOOL CSetupSystemChangeIPDlg::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE))
		return TRUE;

	return CDialog::PreTranslateMessage(pMsg);
}

BOOL CSetupSystemChangeIPDlg::OnInitDialog()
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

	((CStatic*)GetDlgItem(IDC_STATIC_PRESET))->SetFont( &fntStatic_, TRUE );
	((CStatic*)GetDlgItem(IDC_STATIC_MC_IP))->SetFont( &fntStatic_, TRUE );
	((CStatic*)GetDlgItem(IDC_STATIC_IO_IP))->SetFont( &fntStatic_, TRUE );
	((CStatic*)GetDlgItem(IDC_STATIC_PC_IP))->SetFont( &fntStatic_, TRUE );

	((CComboBox*)GetDlgItem(IDC_COMBO_PRESET))->SetFont( &fntStatic_, TRUE );

	((CButton*)GetDlgItem(IDC_BUTTON_CLOSE))->SetFont( &fntButton2_, TRUE );

	((CButton*)GetDlgItem(IDC_BUTTON_MAXXLINK_LISTEN_PORT_NO))->SetFont( &fntButton_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_MAXXLINK_FILERECEVIER_PORT_NO))->SetFont( &fntButton_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_REMOTEPNC_LISTEN_PORT_NO))->SetFont( &fntButton_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_REMOTEPNC_FILERECEIVER_PORT_NO))->SetFont( &fntButton_, TRUE );

	// 	((CButton*)GetDlgItem(IDC_BUTTON_CHANGE_PORT_NO))->SetFont( &fntButton_, TRUE );
	// 	((CButton*)GetDlgItem(IDC_BUTTON_CHANGE_PC_IP))->SetFont( &fntButton_, TRUE );

	init_control_ip();
	init_control_port();

	//////////////////////////////////////////////////////////////////////////
	// Center Window 
	CRect rcWnd;
	GetWindowRect( &rcWnd );
	int xpos = 1024/2 - rcWnd.Width()/2;
	int ypos = 768/2 - rcWnd.Height()/2;
	SetWindowPos( &wndTopMost, xpos, ypos, 0, 0, SWP_NOSIZE|SWP_SHOWWINDOW );

	CenterWindow();

	//////////////////////////////////////////////////////////////////////////

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CSetupSystemChangeIPDlg::OnDestroy()
{
	fntStatic_.DeleteObject();
	fntButton_.DeleteObject();
	fntButton2_.DeleteObject();

	CDialog::OnDestroy();
}

void CSetupSystemChangeIPDlg::OnBnClickedButtonClose()
{
	CDialog::OnOK();
}

void CSetupSystemChangeIPDlg::init_control_ip()
{
	CString strPreset;
	CString strPA_IP;
	CString strIO_IP;
	CString strPC_IP;

	strPA_IP = pa::PPAStatus->GetThreadState()->szPA_IP_ARRD;
	strIO_IP = pa::PPAStatus->GetThreadState()->szCANTOPS_IP_ADDR;
	strPC_IP = GetPCIpAddress();
	AfxExtractSubString(strPreset, strPA_IP, 3, '.');	//strPA_IP의 마지막 숫자를 strPreset으로 설정

	((CStatic*)GetDlgItem(IDC_STATIC_MC_IP))->SetWindowText( strPA_IP );
	((CStatic*)GetDlgItem(IDC_STATIC_IO_IP))->SetWindowText( strIO_IP );
	((CStatic*)GetDlgItem(IDC_STATIC_PC_IP))->SetWindowText( strPC_IP );
	((CStatic*)GetDlgItem(IDC_STATIC_PRESET))->SetWindowText( strPreset );

	CString strComboPreset;
	for (int i = 1; i <= 50; i++)
	{
		strPreset.Format(_T("%d"), i);
		m_ComboPreset.InsertString(-1, strPreset);
	}

	(CStatic*)GetDlgItemText(IDC_STATIC_PRESET, strPreset);
	int m_Preset = _ttoi(strPreset);
	m_ComboPreset.SetCurSel(m_Preset - 1);
}

void CSetupSystemChangeIPDlg::init_control_port()
{
	// maxxlink_config.ini 파일에서 값을 읽어서 컨트롤을 초기화 한다 
	TCHAR*	pFilePath = INI_MAXXLINK_CONFIG_PATH;
	CCEIniFile hIniFile;
	int		nMaxxLink_ListenPortNo;
	int		nMaxxLink_FileReceiver_PortNo;
	int		nRemotePNC_ListenPortNo;
	int		nRemotePNC_FileReceiver_PortNo;

	hIniFile.Open( pFilePath );
	hIniFile.GetValue( _T("EPNC_MAXX_LISTEN"), _T("PNo"), (int*)&nMaxxLink_ListenPortNo );
	hIniFile.GetValue( _T("EPNC_FILE_RECEIVER"), _T("PNo"), (int*)&nMaxxLink_FileReceiver_PortNo );
	hIniFile.GetValue( _T("EPNC_REMOTE_PNC"), _T("ListenPNo"), (int*)&nRemotePNC_ListenPortNo );
	hIniFile.GetValue( _T("EPNC_REMOTE_PNC"), _T("FileReceiverPNo"), (int*)&nRemotePNC_FileReceiver_PortNo );
	hIniFile.Close();

	CString strTemp;
	strTemp.Format( _T("%d"), nMaxxLink_ListenPortNo );
	((CButton*)GetDlgItem(IDC_BUTTON_MAXXLINK_LISTEN_PORT_NO))->SetWindowText( strTemp );
	strTemp.Format( _T("%d"), nMaxxLink_FileReceiver_PortNo );
	((CButton*)GetDlgItem(IDC_BUTTON_MAXXLINK_FILERECEVIER_PORT_NO))->SetWindowText( strTemp );
	strTemp.Format( _T("%d"), nRemotePNC_ListenPortNo );
	((CButton*)GetDlgItem(IDC_BUTTON_REMOTEPNC_LISTEN_PORT_NO))->SetWindowText( strTemp );
	strTemp.Format( _T("%d"), nRemotePNC_FileReceiver_PortNo );
	((CButton*)GetDlgItem(IDC_BUTTON_REMOTEPNC_FILERECEIVER_PORT_NO))->SetWindowText( strTemp );
}

void CSetupSystemChangeIPDlg::OnBnClickedButtonMaxxlinkListenPortNo() { get_num( IDC_BUTTON_MAXXLINK_LISTEN_PORT_NO, FALSE ); }
void CSetupSystemChangeIPDlg::OnBnClickedButtonMaxxlinkFilerecevierPortNo() { get_num( IDC_BUTTON_MAXXLINK_FILERECEVIER_PORT_NO, FALSE ); }
void CSetupSystemChangeIPDlg::OnBnClickedButtonRemotepncListenPortNo() { get_num( IDC_BUTTON_REMOTEPNC_LISTEN_PORT_NO, FALSE ); }
void CSetupSystemChangeIPDlg::OnBnClickedButtonRemotepncFilereceiverPortNo() { get_num( IDC_BUTTON_REMOTEPNC_FILERECEIVER_PORT_NO, FALSE ); }

#include "NumericInputDlg.h"
#include "MsgDlg.h"
#include "MsgDlgThread.h"
void CSetupSystemChangeIPDlg::get_num( UINT nButtonID, BOOL isIP )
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

void CSetupSystemChangeIPDlg::LoadIPPreset()
{
	CCEIniFile	hIniFile;
	int		preset1 = 0;
	int		preset2 = 0;
	int		preset3 = 0;

	hIniFile.Open( IP_PRESET_FILEPATH );

	hIniFile.GetValue( _T("IPPreset"), _T("IPPreset1"), (int*)&preset1 );
	hIniFile.GetValue( _T("IPPreset"), _T("IPPreset2"), (int*)&preset2 );
	hIniFile.GetValue( _T("IPPreset"), _T("IPPreset3"), (int*)&preset3 );

	strPresetIP.Format(_T("%d.%d.%d."), preset1, preset2, preset3);

	hIniFile.Close();
}

void CSetupSystemChangeIPDlg::ChangeIpPAIO(pa::EN_CHANGE_IP DeviceType)
{
	CString strMsg;
	CString strPreset;
	CString strPA;
	CString strNEW_PA;
	CString strNEW_IO;

	switch (DeviceType)
	{
	case pa::PA_IP:
		{
			m_ComboPreset.GetLBText(m_ComboPreset.GetCurSel(), strPA);		// 선택된 Preset의 수를 PA의 IP의 마지막 숫자로 지정
			strNEW_PA = strPresetIP + strPA; 
			hcutil::UNICODE_TO_ASCII( (wchar_t*)(LPCTSTR)strNEW_PA, pa::PPAStatus->GetThreadState()->szNEW_PA_IP_ADDR, 32);
			break;
		}

	case pa::IO_IP:
		{
			m_ComboPreset.GetLBText(m_ComboPreset.GetCurSel(), strPreset);
			int m_Preset = _ttoi(strPreset);
			int m_IO = m_Preset + 50;		// 선택된 Preset에 50을 더한 수를 IO의 IP의 마지막 숫자로 지정
			CString strIO;
			strIO.Format(_T("%d"), m_IO);
			strNEW_IO = strPresetIP + strIO;
			hcutil::UNICODE_TO_ASCII( (wchar_t*)(LPCTSTR)strNEW_IO, pa::PPAStatus->GetThreadState()->szNEW_CANTOPS_IP_ADDR, 32);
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

void CSetupSystemChangeIPDlg::ChangeIpPC()
{
	LPCTSTR				pNewIP;
	STARTUPINFO			si;
	PROCESS_INFORMATION	pi;
	DWORD	dwRet = 0;

	memset( (void*)&si, 0, sizeof(STARTUPINFO) );
	memset( (void*)&pi, 0, sizeof(PROCESS_INFORMATION) );

	si.cb = sizeof(si);

	CString strPreset;
	m_ComboPreset.GetLBText(m_ComboPreset.GetCurSel(), strPreset);
	int m_Preset = _ttoi(strPreset);
	int m_PC = m_Preset + 100;		// 선택된 Preset에 100을 더한 수를 PC의 IP의 마지막 숫자로 지정
	CString strPC;
	strPC.Format(_T("%d"), m_PC);

	CString strNEW_PC = strPresetIP + strPC;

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

void CSetupSystemChangeIPDlg::OnBnClickedButtonChangeIp()
{
	CString strMsg;
	CMsgDlg::EN_RET ret;

	strMsg.Format( _T("Do you want to change the IP address ?") );
	CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_OKCANCEL, CMsgDlg::ICON_QUEST, strMsg );
	ret = CMsgDlgThread::GetInstance()->Wait();
	LoadIPPreset();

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

// maxxlini_config.ini 파일에 저장 
void CSetupSystemChangeIPDlg::OnBnClickedButtonChangePortNo()
{
	//////////////////////////////////////////////////////////////////////////
	// port number 
	//////////////////////////////////////////////////////////////////////////
	// maxxlink_config.ini 파일에서 값을 읽어서 컨트롤을 초기화 한다 
	CCEIniFile hIniFile;
	int		nMaxxLink_ListenPortNo;
	int		nMaxxLink_FileReceiver_PortNo;
	int		nRemotePNC_ListenPortNo;
	int		nRemotePNC_FileReceiver_PortNo;
	CString strTemp;

	((CButton*)GetDlgItem(IDC_BUTTON_MAXXLINK_LISTEN_PORT_NO))->GetWindowText( strTemp );
	nMaxxLink_ListenPortNo = _ttoi( (LPCTSTR)strTemp );
	((CButton*)GetDlgItem(IDC_BUTTON_MAXXLINK_FILERECEVIER_PORT_NO))->GetWindowText( strTemp );
	nMaxxLink_FileReceiver_PortNo = _ttoi( (LPCTSTR)strTemp );
	((CButton*)GetDlgItem(IDC_BUTTON_REMOTEPNC_LISTEN_PORT_NO))->GetWindowText( strTemp );
	nRemotePNC_ListenPortNo = _ttoi( (LPCTSTR)strTemp );
	((CButton*)GetDlgItem(IDC_BUTTON_REMOTEPNC_FILERECEIVER_PORT_NO))->GetWindowText( strTemp );
	nRemotePNC_FileReceiver_PortNo = _ttoi( (LPCTSTR)strTemp );

	hIniFile.Open( INI_MAXXLINK_CONFIG_PATH );
	hIniFile.SetValue( _T("EPNC_MAXX_LISTEN"), _T("PNo"), (int)nMaxxLink_ListenPortNo );
	hIniFile.SetValue( _T("EPNC_FILE_RECEIVER"), _T("PNo"), (int)nMaxxLink_FileReceiver_PortNo );
	hIniFile.SetValue( _T("EPNC_REMOTE_PNC"), _T("ListenPNo"), (int)nRemotePNC_ListenPortNo );
	hIniFile.SetValue( _T("EPNC_REMOTE_PNC"), _T("FileReceiverPNo"), (int)nRemotePNC_FileReceiver_PortNo );
	hIniFile.Close();
}

CString CSetupSystemChangeIPDlg::GetPCIpAddress()
{
	WSADATA wsadata;
	CString strIP; // 이 변수에 IP주소가 저장된다.
	strIP = "";

	if( !WSAStartup( DESIRED_WINSOCK_VERSION, &wsadata ) )
	{
		if( wsadata.wVersion >= MINIMUM_WINSOCK_VERSION )
		{
			HOSTENT *p_host_info;
			IN_ADDR in;
			char host_name[128]={0, };

			gethostname(host_name, 128);
			p_host_info = gethostbyname( host_name );

			if( p_host_info != NULL )
			{
				for( int i = 0; p_host_info->h_addr_list[i]; i++ )
				{
					memcpy( &in, p_host_info->h_addr_list[i], 4 );
					strIP = inet_ntoa( in );
				}
			}
		}
		WSACleanup();
	}
	return strIP;
}

void CSetupSystemChangeIPDlg::OnBnClickedButtonChangeIpManual()
{
	CSetupSystemChangeIPManualDlg dlg;
	dlg.DoModal();
}
