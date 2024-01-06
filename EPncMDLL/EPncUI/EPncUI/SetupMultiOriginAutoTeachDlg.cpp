// SetupMultiOriginAutoTeachDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "SetupMultiOriginAutoTeachDlg.h"
#include "NumericInputDlg.h"
#include "SetupMultiOriginDlg.h"
#include "MsgDlg.h"
#include "MsgDlgThread.h"

// CSetupMultiOriginAutoTeachDlg 대화 상자입니다.
#define WM_MULTIORG_COMPLETE	(WM_USER+210)

IMPLEMENT_DYNCREATE(CSetupMultiOriginAutoTeachDlg, CDialogListPage)

CSetupMultiOriginAutoTeachDlg::CSetupMultiOriginAutoTeachDlg(CWnd* pParent /*=NULL*/)
	: CDialogListPage(CSetupMultiOriginAutoTeachDlg::IDD, pParent)
{
	pParent_ = NULL;
	nIsPressStopButton_ = -1;
	pHolderWnd_ = NULL;
	nCoordIndex_ = 0;
}

CSetupMultiOriginAutoTeachDlg::~CSetupMultiOriginAutoTeachDlg()
{
}

void CSetupMultiOriginAutoTeachDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogListPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_SEL_COORD, cboSelCoord_);
	DDX_Control(pDX, IDC_CHECK_TOUCH_SIGNAL2, chkTouchSignal_);
	DDX_Control(pDX, IDC_CHECK_USE_AUTOLOADER, chkNotUsedAL_);
}

void CSetupMultiOriginAutoTeachDlg::StartPageWork()
{
	update_init_control();

	pa::SAutoTeachMultiOrgParam* p = pa::PPAStatus->GetAutoTeachMultiOrgParam();
	memcpy( (void*)&hTempAutoTeachMultiOrgParam_, (void*)p, sizeof(pa::SAutoTeachMultiOrgParam) );

	// Autoloader를 사용할 경우, default로 Use A/L을 선택 한다 
	BOOL using_autoloader = (BOOL)(pa::PAutoLoader && pa::PAutoLoader->IsUsingAutoLoader());
	if (using_autoloader == FALSE || 
		pa::MODEL_INFO.GetAutoLoaderType() == pa::SModelInfo2::AL_TYPE_NONE) 
	{
		chkNotUsedAL_.ShowWindow(SW_HIDE); 
	}
	else 
	{
		chkNotUsedAL_.ShowWindow(SW_SHOW);
	}

	chkNotUsedAL_.SetCheck(FALSE);
	chkNotUsedAL_.SetWindowText(_T("Use A/L"));

	SetTimer( 1, 500, NULL );
	SetTimer( 2, 100, NULL );
}

void CSetupMultiOriginAutoTeachDlg::StopPageWork()
{
	KillTimer( 1 );
	KillTimer( 2 );
}

void CSetupMultiOriginAutoTeachDlg::UpdatePage()
{

}

// combo 컨트롤을 업데이트 한다 
void CSetupMultiOriginAutoTeachDlg::update_init_control()
{
	for (int i = 0; i<10; i++) { nIndexToCoordNo_[i] = 0; }

	int nNumCoord = pa::PPAStatus->GetMultiOriginData()->nNumGCode;
	CString strData;
	bIsExistDType_ = FALSE;
	bIsExistRType_ = FALSE;

	((CButton*)GetDlgItem(IDC_BUTTON_SELECT_DTYPE))->SetWindowText(_T(""));
	((CButton*)GetDlgItem(IDC_BUTTON_SELECT_RTYPE))->SetWindowText(_T(""));
	((CButton*)GetDlgItem(IDC_BUTTON_SELECT_DTYPE))->EnableWindow(FALSE);
	((CButton*)GetDlgItem(IDC_BUTTON_SELECT_RTYPE))->EnableWindow(FALSE);

	for (int i = 0; i<nNumCoord; i++)
	{
		int coordno = pa::PPAStatus->GetMultiOriginData()->hMultiOrigin[i].nGcode;
		switch (coordno)
		{
		case 57: 
			strData.Format(_T("[H]DType [G57]")); 
			nIndexToCoordNo_[i] = 57; 
			bIsExistDType_ = TRUE;
			((CButton*)GetDlgItem(IDC_BUTTON_SELECT_DTYPE))->EnableWindow(TRUE);
			((CButton*)GetDlgItem(IDC_BUTTON_SELECT_DTYPE))->SetWindowText(strData);
			break;
		case 56: 
			strData.Format(_T("[H]RType [G56]")); 
			nIndexToCoordNo_[i] = 56; 
			bIsExistRType_ = TRUE;
			((CButton*)GetDlgItem(IDC_BUTTON_SELECT_RTYPE))->EnableWindow(TRUE);
			((CButton*)GetDlgItem(IDC_BUTTON_SELECT_RTYPE))->SetWindowText(strData);
			break;

		case 59: 
			strData.Format(_T("[V]DType [G59]")); 
			nIndexToCoordNo_[i] = 59; 
			bIsExistDType_ = TRUE;
			((CButton*)GetDlgItem(IDC_BUTTON_SELECT_DTYPE))->EnableWindow(TRUE);
			((CButton*)GetDlgItem(IDC_BUTTON_SELECT_DTYPE))->SetWindowText(strData);
			break;
		case 58: 
			strData.Format(_T("[V]RType [G58]")); 
			nIndexToCoordNo_[i] = 58; 
			bIsExistRType_ = TRUE;
			((CButton*)GetDlgItem(IDC_BUTTON_SELECT_RTYPE))->EnableWindow(TRUE);
			((CButton*)GetDlgItem(IDC_BUTTON_SELECT_RTYPE))->SetWindowText(strData);
			break;
	
			// Axsys C-Clamp 
		case 61:
			strData.Format(_T("[H]DType [G61]"));
			nIndexToCoordNo_[i] = 61;
			bIsExistDType_ = TRUE;
			((CButton*)GetDlgItem(IDC_BUTTON_SELECT_DTYPE))->EnableWindow(TRUE);
			((CButton*)GetDlgItem(IDC_BUTTON_SELECT_DTYPE))->SetWindowText(strData);
			break; 
		case 60:
			strData.Format(_T("[V]RType [G60]"));
			nIndexToCoordNo_[i] = 60;
			bIsExistRType_ = TRUE;
			((CButton*)GetDlgItem(IDC_BUTTON_SELECT_RTYPE))->EnableWindow(TRUE);
			((CButton*)GetDlgItem(IDC_BUTTON_SELECT_RTYPE))->SetWindowText(strData);
			break; 
		} 
	}

	if (bIsExistDType_) {
		OnBnClickedButtonSelectDtype();
	}
	else {
		if (bIsExistRType_) {
			OnBnClickedButtonSelectRtype();
		}
	}

	nCoordIndex_ = 0;	// ComboBox 대신 사용하는 Index를 0으로 초기화 한다 
}

//////////////////////////////////////////////////////////////////////////

BEGIN_MESSAGE_MAP(CSetupMultiOriginAutoTeachDlg, CDialogListPage)
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
	ON_WM_TIMER()
	ON_MESSAGE(WM_NOTIFY_OPTIONDATA_LISTBOX, &CSetupMultiOriginAutoTeachDlg::OnNotifyPointDataListBox)
	ON_BN_CLICKED(IDC_BUTTON_START_STOP, &CSetupMultiOriginAutoTeachDlg::OnBnClickedButtonStartStop)
	ON_CBN_SELCHANGE(IDC_COMBO_SEL_COORD, &CSetupMultiOriginAutoTeachDlg::OnCbnSelchangeComboSelCoord)
    ON_MESSAGE(WM_NOTIFY_WINDOW_MOVE,&CSetupMultiOriginAutoTeachDlg::OnWindowMove )
	ON_STN_CLICKED(IDC_STATIC_MSG_1, &CSetupMultiOriginAutoTeachDlg::OnStnClickedStaticMsg1)
	ON_BN_CLICKED(IDC_BUTTON_SELECT_ALL, &CSetupMultiOriginAutoTeachDlg::OnBnClickedButtonSelectAll)
	ON_BN_CLICKED(IDC_BUTTON_CLEAR_ALL, &CSetupMultiOriginAutoTeachDlg::OnBnClickedButtonClearAll)
	ON_BN_CLICKED(IDC_BUTTON_SELECT_DTYPE, &CSetupMultiOriginAutoTeachDlg::OnBnClickedButtonSelectDtype)
	ON_BN_CLICKED(IDC_BUTTON_SELECT_RTYPE, &CSetupMultiOriginAutoTeachDlg::OnBnClickedButtonSelectRtype)
	ON_BN_CLICKED(IDC_CHECK_USE_AUTOLOADER, &CSetupMultiOriginAutoTeachDlg::OnBnClickedCheckUseAutoloader)
END_MESSAGE_MAP()

//////////////////////////////////////////////////////////////////////////
// CSetupMultiOriginAutoTeachDlg 메시지 처리기입니다.
//////////////////////////////////////////////////////////////////////////

BOOL CSetupMultiOriginAutoTeachDlg::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE))
		return TRUE;

	return CDialogListPage::PreTranslateMessage(pMsg);
}

void CSetupMultiOriginAutoTeachDlg::PreInitDialog()
{

	CDialogListPage::PreInitDialog();
}

BOOL CSetupMultiOriginAutoTeachDlg::OnInitDialog()
{
	CDialogListPage::OnInitDialog();

	//////////////////////////////////////////////////////////////////////////
	// 윈도우를 상위로 고정 시킨다 
	SetWindowPos( &wndTop, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE );
	//////////////////////////////////////////////////////////////////////////

	brhBkgnd_.CreateSolidBrush( RGB(128, 196, 128) );

	fntBtn_.CreateFont(
		28, 0,
		0, 0, FW_BOLD, //FW_NORMAL, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") ); //_T("Courier New") ); //_T("MS Sans Serif") );

	fntComBo_.CreateFont(
		17, 0,
		0, 0, FW_BOLD, //FW_NORMAL, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") ); //_T("Courier New") ); //_T("MS Sans Serif") );

	fntState_.CreateFont(
		15, 0,
		0, 0, FW_BOLD, //FW_NORMAL, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") ); //_T("Courier New") ); //_T("MS Sans Serif") );

	((CButton *)GetDlgItem(IDC_BUTTON_START_STOP))->SetFont( &fntBtn_, TRUE );

	cboSelCoord_.SetFont( &fntComBo_, TRUE );

	//////////////////////////////////////////////////////////////////////////
	//
	CRect rcTemp;

	GetClientRect( &CUIrectSTMOA );
	MoveWindow(0,0,808,500);
	GetClientRect( &rcTemp );

	int		nNumRow = 2;
	CString strRowName[] = { _T("NAME"), _T("VALUE") };
	int		nRowWidth[] = { 260, 140, 90, 90, 90, 90, 90 };		// 420 = 280 + 140

	hcutil::GetControlPos2( IDC_STATIC_TITLE, this, &rcTemp, &CUIrectSTMOA, TRUE );
	pTitleBarWnd_ = new CTitleBarWnd();
	ASSERT( pTitleBarWnd_ );
	pTitleBarWnd_->InitResource( CString(_T("Multi Origin Auto Teaching")), pa::CLR_SETUP_TEACHING, RGB(32, 32, 32), RGB(32, 32, 32), CSize(0, 14) );
	pTitleBarWnd_->InitResourceEx( nNumRow, strRowName, nRowWidth, 24 );
	pTitleBarWnd_->Create( this, rcTemp, IDC_STATIC_TITLE ); //IDC_STATIC_TEACHING_OTION_TITLE_AREA );
	pTitleBarWnd_->SetWindowPos( &wndTop, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE );

	//////////////////////////////////////////////////////////////////////////
	//
	hcutil::GetControlPos2( IDC_STATIC_LIST_AREA, this, &rcTemp, &CUIrectSTMOA, TRUE );

	pParamListBox_ = new COptionDataListBox();
	pParamListBox_->SetBackgroundColor( RGB(180, 180, 180) );
	pParamListBox_->SetFontSize( 0, 15 );
	pParamListBox_->SetItemHeight( 30 );
	pParamListBox_->SetItemWidth( nNumRow, nRowWidth );
	pParamListBox_->SetID( IDC_STATIC_LIST_AREA );
	pParamListBox_->Create( WS_CHILD|WS_VISIBLE, rcTemp, this, IDC_STATIC_LIST_AREA );

	for( int i = 0; i<(int)pa::SAutoTeachMultiOrgParam::PARAM_NUM; i++ )
	{
		int index = pParamListBox_->AddString( pa::SAutoTeachMultiOrgParam::STR_PARAM_NAME[i] );
		void *p = &(hTempAutoTeachMultiOrgParam_.fParam[i]);
		pParamListBox_->SetItemDataPtr( i, p );
	}

	CRect recbutton;
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_START_STOP), this, &recbutton, &CUIrectSTMOA);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_CHECK_TOUCH_SIGNAL2), this, &recbutton, &CUIrectSTMOA);
	hcutil::reposstatic( (CStatic*)GetDlgItem(IDC_STATIC_MSG_1), this, &recbutton, &CUIrectSTMOA);
	hcutil::reposstatic( (CStatic*)GetDlgItem(IDC_STATIC_G), this, &recbutton, &CUIrectSTMOA);
	hcutil::reposcombo( (CComboBox*)GetDlgItem(IDC_COMBO_SEL_COORD), this, &recbutton, &CUIrectSTMOA);

	hcutil::reposbutton((CButton*)GetDlgItem(IDC_BUTTON_SELECT_ALL), this, &recbutton, &CUIrectSTMOA);
	hcutil::reposbutton((CButton*)GetDlgItem(IDC_BUTTON_CLEAR_ALL), this, &recbutton, &CUIrectSTMOA);

	hcutil::reposbutton((CButton*)GetDlgItem(IDC_BUTTON_SELECT_DTYPE), this, &recbutton, &CUIrectSTMOA);
	hcutil::reposbutton((CButton*)GetDlgItem(IDC_BUTTON_SELECT_RTYPE), this, &recbutton, &CUIrectSTMOA);

	hcutil::reposbutton((CButton*)GetDlgItem(IDC_CHECK_USE_AUTOLOADER), this, &recbutton, &CUIrectSTMOA);

	init_holder_wnd();
	init_holder_info_wnd();

	chkTouchSignal_.ModifyStyle(0, BS_OWNERDRAW);
	chkTouchSignal_.SetColor(RGB(128, 196, 128), RGB(255, 0, 0), RGB(250, 250, 250));

	return TRUE;
}

void CSetupMultiOriginAutoTeachDlg::OnDestroy()
{
	brhBkgnd_.DeleteObject();
	fntBtn_.DeleteObject();
	fntComBo_.DeleteObject();
	fntState_.DeleteObject();

	if( pTitleBarWnd_ ) {
		pTitleBarWnd_->DestroyWindow();
		delete pTitleBarWnd_;
		pTitleBarWnd_ = NULL;
	}

	if( pParamListBox_ ) {
		pParamListBox_->DestroyWindow();
		delete pParamListBox_;
		pParamListBox_ = NULL;
	}

	destroy_holder_wnd();
	destroy_holder_info_wnd();

	CDialogListPage::OnDestroy();
}

void CSetupMultiOriginAutoTeachDlg::init_holder_wnd()
{
	CRect rcTemp;

	hcutil::reposstatic( (CStatic*)GetDlgItem(IDC_STATIC_HOLDER_WND), this, &rcTemp, &CUIrectSTMOA);

	// IDC_STATIC_HOLDER_WND 
	hcutil::GetControlPos(IDC_STATIC_HOLDER_WND, this, &rcTemp, TRUE);
	
	pHolderWnd_ = new CSetupMultiOriginHolderWnd();
	pHolderWnd_->Create(this, rcTemp);
}
 
void CSetupMultiOriginAutoTeachDlg::destroy_holder_wnd()
{
	if (pHolderWnd_)
	{
		pHolderWnd_->DestroyWindow();
		delete pHolderWnd_;
		pHolderWnd_ = NULL;
	}
}

void CSetupMultiOriginAutoTeachDlg::init_holder_info_wnd()
{
	CRect rcTemp;

	hcutil::reposstatic( (CStatic*)GetDlgItem(IDC_STATIC_HOLDER_INFO_WND), this, &rcTemp, &CUIrectSTMOA);

	// IDC_STATIC_HOLDER_WND 
	hcutil::GetControlPos(IDC_STATIC_HOLDER_INFO_WND, this, &rcTemp, TRUE);

	pHolderInfoWnd_ = new CSetupMultiOriginHolderInfoWnd();
	pHolderInfoWnd_->Create(this, rcTemp, _T("multiorigin_status_explain.bmp"));
}

void CSetupMultiOriginAutoTeachDlg::destroy_holder_info_wnd()
{
	if (pHolderInfoWnd_)
	{
		pHolderInfoWnd_->DestroyWindow();
		delete pHolderInfoWnd_;
		pHolderInfoWnd_ = NULL;
	}
}


void CSetupMultiOriginAutoTeachDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
}

HBRUSH CSetupMultiOriginAutoTeachDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogListPage::OnCtlColor(pDC, pWnd, nCtlColor);

	if( nCtlColor == 4 ) {
		hbr = (HBRUSH)brhBkgnd_;
	}
	else {
		UINT nCtrlID = pWnd->GetDlgCtrlID();
		switch( nCtrlID )
		{
		case IDC_STATIC_MSG_1:				// IDC_STATIC_MSG_1
			pDC->SetBkMode( TRANSPARENT );
		case IDC_CHECK_TOUCH_SIGNAL:
		case IDC_STATIC_G:            
//		case IDC_CHECK_TOUCH_SIGNAL2:
			hbr = (HBRUSH)brhBkgnd_;
			break;
		}
	} 

	return hbr;
}

void CSetupMultiOriginAutoTeachDlg::OnTimer(UINT_PTR nIDEvent)
{
	if( nIDEvent == 1 )
	{
		KillTimer( 1 );

		update_control_state();

		if( pa::PPAStatus->GetRunMode() == pa::RUNMODE_RUN )
		{
			// Run 모드일 경우에만, CheckBox 상태를 변경한다 
			updateAbutmemtState();
		}

		if( IsWindowVisible() ) 
		{
			SetTimer( 1, 250, NULL );
		}
	}
	else if( nIDEvent == 2 )
	{
		KillTimer( 2 );

		if( IsWindowVisible() )
		{
			SetTimer( 2, 1000, NULL );
		}
	}

	CDialogListPage::OnTimer(nIDEvent);
}

// AutoTeach MultiOrigin은 56000 에서 60000까지 step 번호 사용 
void CSetupMultiOriginAutoTeachDlg::update_control_state()
{
	static int PREV_IS_STOP_MODE = -1;
	int is_stop_mode = (pa::PPAStatus->GetRunMode() == pa::RUNMODE_STOP) ? 1 : 0;
	int nCtrlID[] = { 
		IDC_COMBO_SEL_COORD
	};

	//////////////////////////////////////////////////////////////////////////
	//
	if( PREV_IS_STOP_MODE != is_stop_mode )
	{
		PREV_IS_STOP_MODE = is_stop_mode;
		for( int i = 0; i<1; i++ ) {
			((CButton *)GetDlgItem(nCtrlID[i]))->EnableWindow( PREV_IS_STOP_MODE );
		}
	}

	//////////////////////////////////////////////////////////////////////////
	// touch signal 
	int prev_touch_signal = chkTouchSignal_.GetCheck();
	int curr_touch_signal = pa::PPAStatus->GetPAStatus()->bInput[pa::IN10002_AutoCalibration];

	if( prev_touch_signal != curr_touch_signal ) 
	{
		chkTouchSignal_.SetCheck(curr_touch_signal);
		chkTouchSignal_.Invalidate();
	}

	//////////////////////////////////////////////////////////////////////////
	// 
	//////////////////////////////////////////////////////////////////////////
	// run button state 
	// step 번호 56000~ 60000이면 auto teaching for coordinate offset 
	//	- start		: stop 모드일 때,  
	//	- stop		: run 모드이고, 50000 ~ 52000 일 때,
	//	- disable	: 

	static int PREV_BTN_MODE	= -1;	// 0:stop, 1:start
	static int PREV_BTN_ENABLE	= -1;	// 0:disable, 1:enable
	int curr_btn_mode	= 0;
	int curr_btn_enable	= 0;
	pa::EN_RUNMODE hRunMode = pa::PPAStatus->GetRunMode();
	int run_step = pa::PPAStatus->GetThreadState()->nRunMode_StepNo;	// >= 50000
	int axis_num = pa::MODEL_INFO.GetNumAxis();

	if( axis_num == 4 || axis_num == 5 ) {
		if( hRunMode == pa::RUNMODE_STOP ) {
			// start 버튼 
			curr_btn_mode = 1;
			curr_btn_enable = 1;
		}
		else if( hRunMode == pa::RUNMODE_RUN ) {
			if( run_step >= 56000 && run_step < 60000 ) {
				// stop 버튼 
				curr_btn_mode = 0;
				curr_btn_enable = 1;
			} else {
				// disable 
				curr_btn_mode = 0;
				curr_btn_enable = 0;
			}
		}
		else {
			// disable 
			curr_btn_mode = 0;
			curr_btn_enable = 0;
		}
	}
	else {
		// disable 
		curr_btn_mode = 0;
		curr_btn_enable = 0;
	}

	if( PREV_BTN_MODE != curr_btn_mode ) 
	{
		PREV_BTN_MODE = curr_btn_mode;
		if( PREV_BTN_MODE == 0 ) 
		{
			((CButton*)GetDlgItem(IDC_BUTTON_START_STOP))->SetWindowText( _T("Stop") );
		}
		else
		{
			((CButton*)GetDlgItem(IDC_BUTTON_START_STOP))->SetWindowText( _T("Start") );

			if( nIsPressStopButton_ == 0 )
			{
				measure_stop_proc();

				// 완료 메시지 박스
				TRACE( _T("Auto Teaching Complete !!!\n") );
				CString strMsg;
				strMsg.Format( _T("Auto Teaching Complete !!!") );
				CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_INFO, strMsg );
				CMsgDlgThread::GetInstance()->Wait();	

				if( pParent_ != NULL ) 
				{
					pParent_->SendMessage( WM_MULTIORG_COMPLETE, 0, 0 );
				}
			}
		}
	} 

	{
		PREV_BTN_ENABLE = curr_btn_enable;
		((CButton*)GetDlgItem(IDC_BUTTON_START_STOP))->EnableWindow( PREV_BTN_ENABLE );
		((CButton*)GetDlgItem(IDC_BUTTON_SELECT_ALL))->EnableWindow( PREV_BTN_ENABLE );
		((CButton*)GetDlgItem(IDC_BUTTON_CLEAR_ALL))->EnableWindow( PREV_BTN_ENABLE );

		((CButton*)GetDlgItem(IDC_BUTTON_SELECT_DTYPE))->EnableWindow((bIsExistDType_ == TRUE) ? PREV_BTN_ENABLE : FALSE);
		((CButton*)GetDlgItem(IDC_BUTTON_SELECT_RTYPE))->EnableWindow((bIsExistRType_ == TRUE) ? PREV_BTN_ENABLE : FALSE);

		((CButton*)GetDlgItem(IDC_CHECK_USE_AUTOLOADER))->EnableWindow(PREV_BTN_ENABLE);
	}
}

LRESULT CSetupMultiOriginAutoTeachDlg::OnNotifyPointDataListBox(WPARAM wparam, LPARAM lparam)
{
	CNumericInputDlg dlg;
	int		nCurSel		= LOWORD( lparam );		// low  word
	int		nCurSelItem = HIWORD( lparam );		// high word

	//////////////////////////////////////////////////////////////////////////
	// 2020.02.26 
	if (pa::GET_CURRENT_USERMODE() == pa::USER_MODE_USR)
	{
		return 0;
	}
	else if (pa::GET_CURRENT_USERMODE() == pa::USER_MODE_MGR)
	{
		switch (nCurSel)
		{
		case pa::SAutoTeachMultiOrgParam::PARAM_TOOL_NO:
		case pa::SAutoTeachMultiOrgParam::PARAM_TOOL_DIAMETER:
			break;
		default:
			return 0;
		}
	}

	dlg.SetIsFloatType( TRUE );
	dlg.SetPrevNumber( hTempAutoTeachMultiOrgParam_.fParam[nCurSel] );
	dlg.SetProperty( 0 );

	if( dlg.DoModal() == IDOK ) 
	{
		double fVal = hcutil::ToDouble( (TCHAR*)(LPCTSTR)dlg.GetNumber(), FALSE );

		//////////////////////////////////////////////////////////////////////////
		// 2017.04.28 데이타 확인 
		{
			BOOL	bRet = TRUE;
			CString strErrMsg;
			switch( nCurSel )
			{
			case pa::SAutoTeachMultiOrgParam::PARAM_TOOL_NO:
				// 툴 번호를 사용할 수 있는지 확인 
				// Auto Teaching의 경우, 0번 툴도 지원한다 
				bRet = pa::PPAStatus->GetMeasureParamEtc()->CheckToolNo( (int)fVal, strErrMsg );
				break;
			case pa::SAutoTeachMultiOrgParam::PARAM_TOOL_DIAMETER:
				// 툴 두께 확인
				bRet = pa::PPAStatus->GetMeasureParamEtc()->CheckToolDiameter( fVal, strErrMsg );
				break;
			}

			if( bRet == FALSE )
			{
				// 데이터 에러 
				CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_ERROR, strErrMsg );
				CMsgDlgThread::GetInstance()->Wait();

				return 0;
			}
		}
		//////////////////////////////////////////////////////////////////////////

		if( nCurSel >= pa::SAutoTeachMultiOrgParam::PARAM_MOVESPEED_FOR_MEAS_POS )
		{
			if( fVal < 1.0 )
			{
				fVal = 1.0;
			}
			else if( fVal > 100.0 ) 
			{
				fVal = 100.0;
			}
		}

		hTempAutoTeachMultiOrgParam_.fParam[nCurSel] = fVal;

		// Modify 변수 상태 변경 
		((CSetupMultiOriginDlg*)GetParent())->SetModifyAutoTeach( TRUE );
	}

	return 0;
}

// original 을 temp로 저장 
void CSetupMultiOriginAutoTeachDlg::Copy_to_Temp()
{
	pa::SAutoTeachMultiOrgParam* p = pa::PPAStatus->GetAutoTeachMultiOrgParam();
	memcpy( (void*)&hTempAutoTeachMultiOrgParam_, (void*)p, sizeof(pa::SAutoTeachMultiOrgParam) );
	pParamListBox_->Invalidate();
}

// temp를 original로 저장 
void CSetupMultiOriginAutoTeachDlg::Copy_to_Original()
{
	pa::SAutoTeachMultiOrgParam* p = pa::PPAStatus->GetAutoTeachMultiOrgParam();
	memcpy( (void*)p, (void*)&hTempAutoTeachMultiOrgParam_, sizeof(pa::SAutoTeachMultiOrgParam) );
	pParamListBox_->Invalidate();
}

void CSetupMultiOriginAutoTeachDlg::writeLog( LPCTSTR log_msg )
{
	WriteLog( CLog::TYPE_OPER, 3, log_msg );
}

void CSetupMultiOriginAutoTeachDlg::OnBnClickedButtonStartStop()
{
	CString strBtn;
	CString strMsg;

	((CButton*)GetDlgItem(IDC_BUTTON_START_STOP))->GetWindowText( strBtn );

	if( strBtn == CString( _T("Start") ) ) 
	{
		strMsg.Format( _T("do you want to start auto teaching ?") );
		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_OKCANCEL, CMsgDlg::ICON_QUEST, strMsg );
		CMsgDlg::EN_RET ret = CMsgDlgThread::GetInstance()->Wait();

		if( ret == CMsgDlg::RET_OK )
		{
			nIsPressStopButton_ = 0;

			//int nCoordIndex = cboSelCoord_.GetCurSel();			// ComboBox에서 사용자가 선택한 좌표계 인데스		(0, 1, 2, 3, ...)
			int nCoordIndex = nCoordIndex_;
			int nCoordNo	= nIndexToCoordNo_[nCoordIndex];		// 좌표계 인덱스를 Coordinate 좌표계 번호로 바꾼 것 (G57, G56, G55, G59, G54 ...)
			int nNumAbutment = pa::PPAStatus->GetMultiOriginData()->nNumAbutment; 

			pa::PPAStatus->GetThreadState()->nAutoTeach_MultiOrigin_CoordIndex		= nCoordIndex;
			pa::PPAStatus->GetThreadState()->nAutoTeach_MultiOrigin_CoordinateNo	= nCoordNo;
			pa::PPAStatus->GetThreadState()->nAutoTeach_MultiOrigin_NumRoundBar		= pa::PPAStatus->GetMultiOriginData()->nNumAbutment; 

			for( int i = 0; i<10; i++ ) 
			{
				pa::PPAStatus->GetThreadState()->nAutoTeach_MultiOrigin_Sel_RoundBar[i]	= 0;
			}
			for( int i = 0; i<nNumAbutment; i++ ) 
			{
				CSetupMultiOriginHolderWnd::EM_ABUTMENT_STATE state = pHolderWnd_->GetAbutmentState(i);
				pa::PPAStatus->GetThreadState()->nAutoTeach_MultiOrigin_Sel_RoundBar[i] = (state == CSetupMultiOriginHolderWnd::SELECTED) ? 1 : 0;
			}

			pHolderWnd_->SetEnable(FALSE);

			// Autoloader에서 Holder를 가져올지 여부를 저장 
			pa::PPAStatus->GetThreadState()->bNotUsedAutoloader_For_MultiOrg_ = (BOOL)chkNotUsedAL_.GetCheck();

			PPNC_IPC_CLIENT->Start_AutoTeach_MultiOrigin();
		}
	}
	else if( strBtn == CString( _T("Stop") ) )
	{
		strMsg.Format( _T("do you want to stop auto teaching ?") );
		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_OKCANCEL, CMsgDlg::ICON_QUEST, strMsg );
		CMsgDlg::EN_RET ret = CMsgDlgThread::GetInstance()->Wait();

		if( ret == CMsgDlg::RET_OK )
		{
			nIsPressStopButton_ = 1;
			
			measure_stop_proc();

			PPNC_IPC_CLIENT->Stop_AutoTeach_MultuOrigin();
		}
	}
}

void CSetupMultiOriginAutoTeachDlg::measure_stop_proc()
{
	pa::PPAStatus->GetThreadState()->nAutoTeach_MultiOrigin_CoordinateNo	= 0;
	pa::PPAStatus->GetThreadState()->nAutoTeach_MultiOrigin_NumRoundBar		= 0;

	pHolderWnd_->ClearAll();
	pHolderWnd_->SetEnable(TRUE);

	for (int i = 0; i<10; i++) 
	{
		pa::PPAStatus->GetThreadState()->nAutoTeach_MultiOrigin_Sel_RoundBar[i] = 0;
	}

}

void CSetupMultiOriginAutoTeachDlg::updateAbutmemtState()
{
	static int PREV_STATE[10] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
	int nNumRoundBar = pa::PPAStatus->GetMultiOriginData()->nNumAbutment;

	for (int i = 0; i<nNumRoundBar; i++)
	{
		CSetupMultiOriginHolderWnd::EM_ABUTMENT_STATE abutment_state = pHolderWnd_->GetAbutmentState(i);
		int state = pa::PPAStatus->GetThreadState()->nAutoTeach_MultiOrigin_Sel_RoundBar[i];	// 0:NotSelect, 1:Select, 2:Measure, 3:Complete 

		if (abutment_state != state)
		{
			pHolderWnd_->SetAbutmentState(i, (CSetupMultiOriginHolderWnd::EM_ABUTMENT_STATE)state);
		}
	}
}

void CSetupMultiOriginAutoTeachDlg::OnCbnSelchangeComboSelCoord()
{
	int sel = cboSelCoord_.GetCurSel();

	if (pHolderWnd_)
	{
		pa::SMultiOriginData* pMOD = pa::PPAStatus->GetMultiOriginData();
		//int gcode_no = pMOD->hMultiOrigin[sel].nGcode;

		//pHolderWnd_->InitState(pa::PPAStatus->GetMultiOriginData(), );
		pHolderWnd_->InitState(pMOD, sel);
	}
}

// D-Type을 선택한다 
void CSetupMultiOriginAutoTeachDlg::OnBnClickedButtonSelectDtype()
{
	if (pHolderWnd_)
	{
		nCoordIndex_ = 0;
		pa::SMultiOriginData* pMOD = pa::PPAStatus->GetMultiOriginData();
		pHolderWnd_->InitState(pMOD, nCoordIndex_);

// 		pa::SMultiOriginData* pMOD = pa::PPAStatus->GetMultiOriginData();
// 		pHolderWnd_->InitState(pMOD, 0);
// 
// 		// DType이 우선이기 때문에, 버튼이 Enable일 경우, nCoordIndex_를 0으로 설정한다 
// 		if (bIsExistDType_)
// 		{
// 			nCoordIndex_ = 0;
// 		}
	}
}

// R-Type을 선택한다 
void CSetupMultiOriginAutoTeachDlg::OnBnClickedButtonSelectRtype()
{
	if (pHolderWnd_)
	{
		nCoordIndex_ = 1;
		if (bIsExistDType_ == FALSE) {
			nCoordIndex_ = 0;
		}

		pa::SMultiOriginData* pMOD = pa::PPAStatus->GetMultiOriginData();
		pHolderWnd_->InitState(pMOD, nCoordIndex_);

// 		pa::SMultiOriginData* pMOD = pa::PPAStatus->GetMultiOriginData();
// 		pHolderWnd_->InitState(pMOD, 1);
// 
// 		// RType은 1이지만, DType이 없을 경우, 0으로 설정한다 
// 		nCoordIndex_ = 1; 
// 		if (bIsExistDType_ == FALSE) {
// 			nCoordIndex_ = 0;
// 		}
	}
}

LRESULT CSetupMultiOriginAutoTeachDlg::OnWindowMove(WPARAM wparam, LPARAM lparam)
{
    LPPOINT ChangedPos=(LPPOINT)lparam;
    MoveWindow(ChangedPos->x+10,ChangedPos->y+149+10+7, 808,492);   

    return 0;
}

void CSetupMultiOriginAutoTeachDlg::OnStnClickedStaticMsg1()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

// Abutment 전체 선택 
void CSetupMultiOriginAutoTeachDlg::OnBnClickedButtonSelectAll()
{
	pHolderWnd_->SelectAll();
}

// Abutment 전체 해제 
void CSetupMultiOriginAutoTeachDlg::OnBnClickedButtonClearAll()
{
	pHolderWnd_->ClearAll();
}

void CSetupMultiOriginAutoTeachDlg::OnBnClickedCheckUseAutoloader()
{
	BOOL b = chkNotUsedAL_.GetCheck();

	if (b == TRUE) {
		chkNotUsedAL_.SetWindowText(_T("Not used A/L"));
	} else {
		chkNotUsedAL_.SetWindowText(_T("Use A/L"));
	}
}
