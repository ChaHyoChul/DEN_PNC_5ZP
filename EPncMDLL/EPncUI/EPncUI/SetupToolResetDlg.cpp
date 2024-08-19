// SetupToolResetDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "SetupToolResetDlg.h"

//////////////////////////////////////////////////////////////////////////
// CSetupToolResetDlg 대화 상자입니다.
//////////////////////////////////////////////////////////////////////////

IMPLEMENT_DYNAMIC(CSetupToolResetDlg, CDialog)

CSetupToolResetDlg::CSetupToolResetDlg(CWnd* pParent /*=NULL*/)
: CDialog(CSetupToolResetDlg::IDD, pParent)
{
	nToolNo_		= 0;
	dwMaximumTime_	= 0;
	dwBackupTool_ = 0;
}

CSetupToolResetDlg::~CSetupToolResetDlg()
{
}

void CSetupToolResetDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BUTTON_H_UP, btnHourUp_);
	DDX_Control(pDX, IDC_BUTTON_H_DN, btnHourDown_);
	DDX_Control(pDX, IDC_BUTTON_M_UP, btnMinuteUp_);
	DDX_Control(pDX, IDC_BUTTON_M_DN, btnMinuteDown_);
	DDX_Control(pDX, IDC_BUTTON_S_UP, btnSecondUp_);
	DDX_Control(pDX, IDC_BUTTON_S_DN, btnSecondDown_);
	DDX_Control(pDX, IDC_BUTTON_B_UP, btnBackupToolUp_);
	DDX_Control(pDX, IDC_BUTTON_B_DN, btnBackupToolDown_);
	DDX_Control(pDX, IDC_LIST_BACKUP_TOOL, m_BackupTool);
}

void CSetupToolResetDlg::SetToolNo( int toolNo )
{
	if( toolNo <= 0 ) {
		return ;
	}

	nToolNo_ = toolNo;
}

DWORD CSetupToolResetDlg::GetMaximunTime()
{
	return dwMaximumTime_;
}

CString CSetupToolResetDlg::GetBackupTool()
{
	return strAddString;
}

//////////////////////////////////////////////////////////////////////////

BEGIN_MESSAGE_MAP(CSetupToolResetDlg, CDialog)
	ON_MESSAGE(WM_NOTIFY_BUTTON, &CSetupToolResetDlg::OnNotifyButton)
	ON_WM_TIMER()
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BUTTON_B_REGISTER, &CSetupToolResetDlg::OnBnClickedButtonBRegister)
	ON_BN_CLICKED(IDC_BUTTON_B_DELETE, &CSetupToolResetDlg::OnBnClickedButtonBDelete)
	ON_BN_CLICKED(IDC_BUTTON_RESET2, &CSetupToolResetDlg::OnBnClickedButtonReset2)
	ON_BN_CLICKED(IDC_BUTTON_CANCEL, &CSetupToolResetDlg::OnBnClickedButtonCancel)
END_MESSAGE_MAP()

//////////////////////////////////////////////////////////////////////////
// CSetupToolResetDlg 메시지 처리기입니다.
//////////////////////////////////////////////////////////////////////////

BOOL CSetupToolResetDlg::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE))
		return TRUE;

	return CDialog::PreTranslateMessage(pMsg);
}

BOOL CSetupToolResetDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	//
	fntUpDownBtn_.CreateFont( 
		16, 0, 
		0, 0, FW_BOLD, //FW_NORMAL, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Courier New") ); //_T("MS Sans Serif") );

	fntOkCancelBtn_.CreateFont( 
		32, 0, 
		0, 0, FW_BOLD, //FW_NORMAL, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Courier New") ); //_T("MS Sans Serif") );

	fntTime_.CreateFont( 
		32, 0, 
		0, 0, FW_BOLD, //FW_NORMAL, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Courier New") ); //_T("MS Sans Serif") );

	//
	((CButton*)GetDlgItem(IDC_BUTTON_H_UP))->SetFont( &fntUpDownBtn_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_H_DN))->SetFont( &fntUpDownBtn_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_M_UP))->SetFont( &fntUpDownBtn_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_M_DN))->SetFont( &fntUpDownBtn_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_S_UP))->SetFont( &fntUpDownBtn_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_S_DN))->SetFont( &fntUpDownBtn_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_B_UP))->SetFont( &fntUpDownBtn_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_B_DN))->SetFont( &fntUpDownBtn_, TRUE );

	((CButton*)GetDlgItem(IDC_BUTTON_B_REGISTER))->SetFont( &fntUpDownBtn_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_B_DELETE))->SetFont( &fntUpDownBtn_, TRUE );

	//
	((CStatic*)GetDlgItem(IDC_STATIC_MAXIMUM_TOOL_TIME))->SetFont( &fntUpDownBtn_, TRUE );
	((CStatic*)GetDlgItem(IDC_STATIC_BACKUP_TOOL))->SetFont( &fntUpDownBtn_, TRUE );
	((CStatic*)GetDlgItem(IDC_STATIC_COLON))->SetFont( &fntTime_, TRUE );
	((CStatic*)GetDlgItem(IDC_STATIC_COLON2))->SetFont( &fntTime_, TRUE );

	((CStatic*)GetDlgItem(IDC_STATIC_H))->SetFont( &fntTime_, TRUE );
	((CStatic*)GetDlgItem(IDC_STATIC_M))->SetFont( &fntTime_, TRUE );
	((CStatic*)GetDlgItem(IDC_STATIC_S))->SetFont( &fntTime_, TRUE );
	((CStatic*)GetDlgItem(IDC_STATIC_B))->SetFont( &fntTime_, TRUE );

	//
	((CButton*)GetDlgItem(IDC_BUTTON_RESET2))->SetFont( &fntUpDownBtn_, TRUE );
	((CButton*)GetDlgItem(IDC_BUTTON_CANCEL))->SetFont( &fntUpDownBtn_, TRUE );

	((CListBox*)GetDlgItem(IDC_LIST_BACKUP_TOOL))->SetFont( &fntUpDownBtn_, TRUE);

	btnHourUp_.SetID( 1 );
	btnHourDown_.SetID( 2 );
	btnMinuteUp_.SetID( 3 );
	btnMinuteDown_.SetID( 4 );
	btnSecondUp_.SetID( 5 );
	btnSecondDown_.SetID( 6 );
	btnBackupToolUp_.SetID( 7 );
	btnBackupToolDown_.SetID( 8 );

	//////////////////////////////////////////////////////////////////////////
	//
	CRect rcWnd;
	GetWindowRect( &rcWnd );

	CenterWindow();
	//////////////////////////////////////////////////////////////////////////

	//
	if (nToolNo_ != 1)
	{
		dwBackupTool_ = 1;

	}
	else
	{
		dwBackupTool_ = 2;
	}

	dwMaximumTime_ = pa::PTool->GetToolData(nToolNo_)->dwMaximumTime;

	ResetListString();
	ReadBackupTool();
	updateMaximumTime();
	updateBackupTool();

	//
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CSetupToolResetDlg::OnDestroy()
{
	fntUpDownBtn_.DeleteObject();
	fntOkCancelBtn_.DeleteObject();
	fntTime_.DeleteObject();

	CDialog::OnDestroy();
}

void CSetupToolResetDlg::updateMaximumTime()
{
	CTimeSpan tms( dwMaximumTime_ );
	CString strHour;
	CString strMinute;
	CString strSecond;

	strHour.Format( _T("%d"), tms.GetTotalHours() );
	strMinute.Format( _T("%d"), tms.GetMinutes() );
	strSecond.Format( _T("%d"), tms.GetSeconds() );

	((CStatic*)GetDlgItem(IDC_STATIC_H))->SetWindowText( strHour );
	((CStatic*)GetDlgItem(IDC_STATIC_M))->SetWindowText( strMinute );
	((CStatic*)GetDlgItem(IDC_STATIC_S))->SetWindowText( strSecond );
}

void CSetupToolResetDlg::updateBackupTool()
{
	CString strBackupTool;
	strBackupTool.Format( _T("%d"), dwBackupTool_ );

	((CStatic*)GetDlgItem(IDC_STATIC_B))->SetWindowText( strBackupTool );
}

//////////////////////////////////////////////////////////////////////////
// Hour Up/Down
//////////////////////////////////////////////////////////////////////////

void CSetupToolResetDlg::incHour()
{
	DWORD dwHour = 3600; //60*60;		// 60 second * 60 minute
	dwMaximumTime_ += dwHour;	
}

void CSetupToolResetDlg::decHour()
{
	DWORD dwHour = 3600; //60*60;		// 60 second * 60 minute
	if( dwMaximumTime_ >= dwHour ) {
		dwMaximumTime_ -= dwHour;
	}
}

void CSetupToolResetDlg::incMinute()
{
	DWORD	dwMinute = 60;
	dwMaximumTime_ += dwMinute;
}

void CSetupToolResetDlg::decMinute()
{
	DWORD	dwMinute = 60;
	if( dwMaximumTime_ >= dwMinute ) {
		dwMaximumTime_ -= dwMinute;
	}
}

void CSetupToolResetDlg::incSecond()
{
	DWORD	dwSecond = 1;
	dwMaximumTime_ += dwSecond;
}

void CSetupToolResetDlg::decSecond()
{
	DWORD	dwSecond = 1;
	if( dwMaximumTime_ >= dwSecond ) {
		dwMaximumTime_ -= dwSecond;
	}
}

void CSetupToolResetDlg::incBackupTool()
{
	int tool_num = pa::PUIToolPocketAutoTeaching->GetToolNum();

	if (dwBackupTool_ < tool_num)
	{
// 		if (nToolNo_ - 1 == dwBackupTool_ )
// 		{
// 			if (dwBackupTool_ != 7 )
// 				dwBackupTool_ += 2;
// 		}

		if (nToolNo_ - 1 == dwBackupTool_ )
		{
			if (dwBackupTool_+2 <= tool_num)
			{
				dwBackupTool_ += 2; 
			}
		}
		else
		{
			dwBackupTool_ += 1;
		}
	}
}

void CSetupToolResetDlg::decBackupTool()
{
	if (dwBackupTool_ > 1)
	{
		if (nToolNo_ + 1 == dwBackupTool_)
		{
			if (dwBackupTool_ != 2)
				dwBackupTool_ -= 2;
		}

		else
		{
			dwBackupTool_ -= 1;
		}
	}
}

//////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////

LRESULT CSetupToolResetDlg::OnNotifyButton(WPARAM wparam, LPARAM lparam)
{
	int nButtonID = (int)wparam;
	int nUpDown = (int)lparam;

	if( nUpDown != 0 ) {
		bIsPressButton_ = TRUE;
		// 하나 증가 시킨 후,
		switch( nButtonID )
		{
		case 1: incHour(); break;
		case 2: decHour(); break;
		case 3: incMinute(); break;
		case 4: decMinute(); break;
		case 5: incSecond(); break;
		case 6: decSecond(); break;
		case 7: incBackupTool(); break;
		case 8: decBackupTool(); break;
		}
		updateMaximumTime();
		updateBackupTool();
		// Timer를 시작 한다 
		SetTimer( nButtonID, 1000, NULL );
	}
	else {
		// Up
		bIsPressButton_ = FALSE;
		KillTimer( nButtonID );
	}

	return 0;
}

//////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////

void CSetupToolResetDlg::OnBnClickedButtonReset2()
{
	RegisterBackupTool();

	CDialog::OnOK();
}

void CSetupToolResetDlg::OnBnClickedButtonCancel()
{
	CDialog::OnCancel();
}

//////////////////////////////////////////////////////////////////////////

void CSetupToolResetDlg::OnTimer(UINT_PTR nIDEvent)
{
	KillTimer( nIDEvent );

	switch( nIDEvent )
	{
	case 1:	incHour(); break;
	case 2: decHour(); break;
	case 3: incMinute(); break;
	case 4: decMinute(); break;
	case 5: incSecond(); break;
	case 6: decSecond(); break;
	case 7: incBackupTool(); break;
	case 8: decBackupTool(); break;
	}
	updateMaximumTime();
	updateBackupTool();

	if( bIsPressButton_ == TRUE ) {
		SetTimer( nIDEvent, 100, NULL );
	}

	CDialog::OnTimer(nIDEvent);
}

//////////////////////////////////////////////////////////////////////////

void CSetupToolResetDlg::RegisterBackupTool()
{
	int tool_num = pa::MAX_TOOL_NUM; //pa::PUIToolPocketAutoTeaching->GetToolNum();

	for (int i = 0; i < tool_num; i++)
	{
		pa::PPAStatus->GetThreadState()->dwBackupToolMatrix_[nToolNo_ - 1][i] = 0;
		pa::PPAStatus->GetThreadState()->dwBackupToolMatrix_[i][nToolNo_ - 1] = 0;
	}

	int nToolNum[100] = {0};
	nToolNum[0] = nToolNo_;
	int k = 0;

	if (nListCount > 0 && nListCount <= tool_num)
	{
		for (int i = 0; i < nListCount; i++)
		{
			CString strToolNum;

			AfxExtractSubString(strToolNum, strListString[i], 1, '#');

			nToolNum[i+1] = _ttoi(strToolNum);

			for (int j = 0; j < tool_num; j++)
			{
				if (pa::PPAStatus->GetThreadState()->dwBackupToolMatrix_[nToolNum[i+1] - 1][j] == 1)
				{
					k++;
					nToolNum[nListCount + k] = j+1;
				}
			}
		}

		int a = nListCount + k + 1;

		for (int i = 0; i < a; i++)
		{
			for (int j = 0; j < a; j++)
			{
				if (i != j)
				{
					pa::PPAStatus->GetThreadState()->dwBackupToolMatrix_[nToolNum[i]-1][nToolNum[j]-1] = 1;
				}
			}
		}
	}
}

void CSetupToolResetDlg::ReadBackupTool()
{
	int tool_num = pa::MAX_TOOL_NUM; //pa::PUIToolPocketAutoTeaching->GetToolNum();
	CString strBackupTool;

	for (int i = 0; i < tool_num; i++)
	{
		if (pa::PPAStatus->GetThreadState()->dwBackupToolMatrix_[nToolNo_ - 1][i] == 1)
		{
			strBackupTool.Format(_T("Tool #%d"), i+1);
			m_BackupTool.AddString(strBackupTool);
		}
	}

	ResetListString();
}

void CSetupToolResetDlg::OnBnClickedButtonBRegister()
{
	CString strBackupTool;

	strBackupTool.Format(_T("Tool #%d"), dwBackupTool_);

	if (m_BackupTool.FindString(-1, strBackupTool) == -1)
	{
		m_BackupTool.AddString(strBackupTool);
	}

	ResetListString();
}

void CSetupToolResetDlg::OnBnClickedButtonBDelete()
{
	int nCursel = m_BackupTool.GetCurSel();
	m_BackupTool.DeleteString(nCursel);

	ResetListString();
}

void CSetupToolResetDlg::ResetListString()
{
	int tool_num = pa::MAX_TOOL_NUM;// pa::PUIToolPocketAutoTeaching->GetToolNum();
	nListCount = m_BackupTool.GetCount();

	for (int i = 0; i < tool_num; i++)
	{
		strListString[i].Format(_T(""));
	}

	if (nListCount != 0)
	{
		for (int i = nListCount; i > 0; i--)
		{
			m_BackupTool.GetText(i-1, strListString[i-1]);
		}
	}
}
