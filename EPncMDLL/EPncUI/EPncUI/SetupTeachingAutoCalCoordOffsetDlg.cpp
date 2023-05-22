// SetupTeachingAutoCalCoordOffsetDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "SetupTeachingAutoCalCoordOffsetDlg.h"
#include "SetupTeachingDlg.h"
#include "NumericInputDlg.h"
#include "MsgDlg.h"
#include "MsgDlgThread.h"

//////////////////////////////////////////////////////////////////////////
// CSetupTeachingAutoCalCoordOffsetDlg 대화 상자입니다.
//////////////////////////////////////////////////////////////////////////

IMPLEMENT_DYNCREATE(CSetupTeachingAutoCalCoordOffsetDlg, CDialogListPage)

CSetupTeachingAutoCalCoordOffsetDlg::CSetupTeachingAutoCalCoordOffsetDlg(CWnd* pParent /*=NULL*/)
	: CDialogListPage(CSetupTeachingAutoCalCoordOffsetDlg::IDD, pParent)
{
	pParent_ = NULL;
	nIsPressStopButton_ = -1;
}

CSetupTeachingAutoCalCoordOffsetDlg::~CSetupTeachingAutoCalCoordOffsetDlg()
{
}

void CSetupTeachingAutoCalCoordOffsetDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogListPage::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_CHECK_DUMMY, chkBtnDummy_);
	DDX_Control(pDX, IDC_CHECK_AAXIS_HORIZ, chkBtnAAxisHoriz_);
	DDX_Control(pDX, IDC_CHECK_XAXIS_CENTER, chkBtnXAxisCenter_);
	DDX_Control(pDX, IDC_CHECK_BAXIS_HORIZ, chkBtnBAxisHoriz_);
	DDX_Control(pDX, IDC_CHECK_YAXIS_CENTER, chkBtnYAxisCenter_);
	DDX_Control(pDX, IDC_CHECK_ZAXIS_ORG_OFFSET, chkBtnZAxisOrgOffset_);
	DDX_Control(pDX, IDC_CHECK_TOUCH_SIGNAL, chkTouchSignal_);
}

void CSetupTeachingAutoCalCoordOffsetDlg::StartPageWork()
{
	if( pParent_ ) {
		((CSetupTeachingDlg*)pParent_)->HideModeSelectRadioButton();
	}

	SetTimer( 1, 500, NULL );
	SetTimer( 2, 100, NULL );

}

void CSetupTeachingAutoCalCoordOffsetDlg::StopPageWork()
{
	if( pParent_ ) {
		((CSetupTeachingDlg*)pParent_)->ShowModeSelectRadioButton();
	}
}

void CSetupTeachingAutoCalCoordOffsetDlg::UpdatePage()
{

}

//////////////////////////////////////////////////////////////////////////

BEGIN_MESSAGE_MAP(CSetupTeachingAutoCalCoordOffsetDlg, CDialogListPage)
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
	ON_MESSAGE(WM_NOTIFY_OPTIONDATA_LISTBOX, &CSetupTeachingAutoCalCoordOffsetDlg::OnNotifyPointDataListBox)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BUTTON_START_STOP, &CSetupTeachingAutoCalCoordOffsetDlg::OnBnClickedButtonStartStop)
	ON_BN_CLICKED(IDC_CHECK_DUMMY, &CSetupTeachingAutoCalCoordOffsetDlg::OnBnClickedCheckDummy)
	ON_BN_CLICKED(IDC_CHECK_AAXIS_HORIZ, &CSetupTeachingAutoCalCoordOffsetDlg::OnBnClickedCheckAaxisHoriz)
	ON_BN_CLICKED(IDC_CHECK_BAXIS_HORIZ, &CSetupTeachingAutoCalCoordOffsetDlg::OnBnClickedCheckBaxisHoriz)
	ON_BN_CLICKED(IDC_CHECK_XAXIS_CENTER, &CSetupTeachingAutoCalCoordOffsetDlg::OnBnClickedCheckXaxisCenter)
	ON_BN_CLICKED(IDC_CHECK_YAXIS_CENTER, &CSetupTeachingAutoCalCoordOffsetDlg::OnBnClickedCheckYaxisCenter)
	ON_BN_CLICKED(IDC_CHECK_ZAXIS_ORG_OFFSET, &CSetupTeachingAutoCalCoordOffsetDlg::OnBnClickedCheckZaxisOrgOffset)
	ON_BN_CLICKED(IDC_BUTTON_SELECT_ALL, &CSetupTeachingAutoCalCoordOffsetDlg::OnBnClickedButtonSelectAll)
	ON_BN_CLICKED(IDC_BUTTON_CLEAR_ALL, &CSetupTeachingAutoCalCoordOffsetDlg::OnBnClickedButtonClearAll)
END_MESSAGE_MAP()

//////////////////////////////////////////////////////////////////////////
// CSetupTeachingAutoCalCoordOffsetDlg 메시지 처리기입니다.
//////////////////////////////////////////////////////////////////////////

BOOL CSetupTeachingAutoCalCoordOffsetDlg::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE))
		return TRUE;

	return CDialogListPage::PreTranslateMessage(pMsg);
}

void CSetupTeachingAutoCalCoordOffsetDlg::PreInitDialog()
{
	CDialogListPage::PreInitDialog();
}

BOOL CSetupTeachingAutoCalCoordOffsetDlg::OnInitDialog()
{
	CDialogListPage::OnInitDialog();

	brhBkgnd_.CreateSolidBrush( pa::CLR_SETUP_TEACHING );

	fntBtn_.CreateFont(
		28, 0,
		0, 0, FW_BOLD, //FW_NORMAL, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") ); //_T("Courier New") ); //_T("MS Sans Serif") );

	fntBtn2_.CreateFont(
		16, 0,
		0, 0, FW_BOLD, //FW_NORMAL, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") ); //_T("Courier New") ); //_T("MS Sans Serif") );

	fntText_.CreateFont(
		20, 0,
		0, 0, FW_BOLD, //FW_NORMAL, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Arial") ); //_T("Courier New") ); //_T("MS Sans Serif") );

	((CButton *)GetDlgItem(IDC_BUTTON_START_STOP))->SetFont( &fntBtn_, TRUE );
	((CButton *)GetDlgItem(IDC_CHECK_DUMMY))->SetFont( &fntText_, TRUE );
	((CButton *)GetDlgItem(IDC_CHECK_AAXIS_HORIZ))->SetFont( &fntText_, TRUE );
	((CButton *)GetDlgItem(IDC_CHECK_BAXIS_HORIZ))->SetFont( &fntText_, TRUE );
	((CButton *)GetDlgItem(IDC_CHECK_XAXIS_CENTER))->SetFont( &fntText_, TRUE );
	((CButton *)GetDlgItem(IDC_CHECK_YAXIS_CENTER))->SetFont( &fntText_, TRUE );
	((CButton *)GetDlgItem(IDC_CHECK_ZAXIS_ORG_OFFSET))->SetFont( &fntText_, TRUE );
	((CButton *)GetDlgItem(IDC_CHECK_TOUCH_SIGNAL))->SetFont( &fntText_, TRUE );
	((CButton *)GetDlgItem(IDC_BUTTON_SELECT_ALL))->SetFont(&fntBtn2_, TRUE);
	((CButton *)GetDlgItem(IDC_BUTTON_CLEAR_ALL))->SetFont(&fntBtn2_, TRUE);

	//////////////////////////////////////////////////////////////////////////
	//
	CRect rcTemp;
	GetClientRect( &CUIrectSTAO );
	MoveWindow(0,0,808,540);
	GetClientRect( &rcTemp );

	CRect recbutton;
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_BUTTON_START_STOP), this, &recbutton, &CUIrectSTAO);
	hcutil::reposstatic( (CStatic*)GetDlgItem(IDC_STATIC_G), this, &recbutton, &CUIrectSTAO);

	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_CHECK_TOUCH_SIGNAL), this, &recbutton, &CUIrectSTAO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_CHECK_DUMMY), this, &recbutton, &CUIrectSTAO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_CHECK_AAXIS_HORIZ), this, &recbutton, &CUIrectSTAO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_CHECK_BAXIS_HORIZ), this, &recbutton, &CUIrectSTAO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_CHECK_XAXIS_CENTER), this, &recbutton, &CUIrectSTAO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_CHECK_YAXIS_CENTER), this, &recbutton, &CUIrectSTAO);
	hcutil::reposbutton( (CButton*)GetDlgItem(IDC_CHECK_ZAXIS_ORG_OFFSET), this, &recbutton, &CUIrectSTAO);


	int		nNumRow = 2;
	CString strRowName[] = { _T("NAME"), _T("VALUE") };
	int		nRowWidth[] = { 350, 140, 90, 90, 90, 90, 90 };		// 420 = 280 + 140

	hcutil::GetControlPos2( IDC_STATIC_TITLE, this, &rcTemp, &CUIrectSTAO, TRUE );
	pTitleBarWnd_ = new CTitleBarWnd();
	ASSERT( pTitleBarWnd_ );
	pTitleBarWnd_->InitResource( CString(_T("Parameter")), pa::CLR_SETUP_TEACHING, RGB(32, 32, 32), RGB(32, 32, 32), CSize(8, 16) ); //CSize(8, 16) );
	pTitleBarWnd_->InitResourceEx( nNumRow, strRowName, nRowWidth, 24 );
	pTitleBarWnd_->Create( this, rcTemp, IDC_STATIC_TITLE ); //IDC_STATIC_TEACHING_OTION_TITLE_AREA );
	pTitleBarWnd_->SetWindowPos( &wndTop, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE );

	//////////////////////////////////////////////////////////////////////////
	//
	hcutil::GetControlPos2( IDC_STATIC_LIST_AREA, this, &rcTemp, &CUIrectSTAO, TRUE );

	pParamListBox_ = new COptionDataListBox();
	pParamListBox_->SetBackgroundColor( RGB(180, 180, 180) );
	pParamListBox_->SetFontSize(10, 20);
	pParamListBox_->SetItemHeight(35); 
	pParamListBox_->SetItemWidth( nNumRow, nRowWidth );
	pParamListBox_->SetID( IDC_STATIC_LIST_AREA );
	rcTemp.DeflateRect(0, 0, 0, 10);
	pParamListBox_->Create( WS_CHILD|WS_VISIBLE, rcTemp, this, IDC_STATIC_LIST_AREA );

	for( int i = 0; i<(int)pa::SAutoCalCoordinateOffsetParam::PARAM_NUM; i++ ) 
	{
		int index = pParamListBox_->AddString( pa::SAutoCalCoordinateOffsetParam::STR_PARAM_NAME[i] );
		void *p = &(pa::PPAStatus->GetAutoCalCoordinateOffsetParam()->fParam[i] );
		pParamListBox_->SetItemDataPtr( i, p );
	}

	//
	hcutil::reposbutton((CButton*)GetDlgItem(IDC_BUTTON_SELECT_ALL), this, &recbutton, &CUIrectSTAO);
	hcutil::reposbutton((CButton*)GetDlgItem(IDC_BUTTON_CLEAR_ALL), this, &recbutton, &CUIrectSTAO);

	//
	chkTouchSignal_.ModifyStyle(0, BS_OWNERDRAW);
	chkTouchSignal_.SetColor(pa::CLR_SETUP_TEACHING, RGB(255, 0, 0), RGB(250, 250, 250));

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CSetupTeachingAutoCalCoordOffsetDlg::OnDestroy()
{
	brhBkgnd_.DeleteObject();

	fntBtn_.DeleteObject();
	fntBtn2_.DeleteObject();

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

	CDialogListPage::OnDestroy();
}

void CSetupTeachingAutoCalCoordOffsetDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
}

void CSetupTeachingAutoCalCoordOffsetDlg::UpdateOptionListBox()
{
	if( pParamListBox_ )
	{
		pParamListBox_->Invalidate( TRUE );
	}
}

HBRUSH CSetupTeachingAutoCalCoordOffsetDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogListPage::OnCtlColor(pDC, pWnd, nCtlColor);

	if( nCtlColor == 4 ) {
		hbr = (HBRUSH)brhBkgnd_;
	}
	else {
		UINT nCtrlID = pWnd->GetDlgCtrlID();
		switch( nCtrlID )
		{
		case IDC_CHECK_TOUCH_SIGNAL:
		case IDC_STATIC_G:
		case IDC_CHECK_DUMMY:
		case IDC_CHECK_AAXIS_HORIZ:
		case IDC_CHECK_BAXIS_HORIZ:
		case IDC_CHECK_XAXIS_CENTER:
		case IDC_CHECK_YAXIS_CENTER:
		case IDC_CHECK_ZAXIS_ORG_OFFSET:
		case IDC_CHECK_AB_DISTANCE:
			hbr = (HBRUSH)brhBkgnd_;
			break;
		}
	}

	return hbr;
}

LRESULT CSetupTeachingAutoCalCoordOffsetDlg::OnNotifyPointDataListBox(WPARAM wparam, LPARAM lparam)
{
	CNumericInputDlg dlg;
	int		nCurSel		= LOWORD( lparam );		// low  word
	int		nCurSelItem = HIWORD( lparam );		// high word

	//////////////////////////////////////////////////////////////////////////
	// 2017.04.28 
	// User 모드에 관계없이, Tool 번호와 Tool Diameter, Disk Thickness 이외 데이터를 수정할 수 없도록 한다 
	//////////////////////////////////////////////////////////////////////////
	// 2020.02.26 
	// User 모드일 경우, 이 함수에 들어올 수없다.
	// Manager 모드일 경우, 아래 if 문에서 변경할 수 있는 파라메타를 선택한다 
	// RND 모드일 경우, 아래 if문을 그대로 통과해서 모든 파라메타를 바꿀수 있게 한다 
	// 아래 "2016.04.28 데이터 확인" 은 각 파라메타에 입력될 수 있는 데이터값 인지를 확인 한다 
	/*
	PARAM_TOOL_NO,					// P6050
	PARAM_TOOL_DIAMETER,			// P6058 
	PARAM_MEASURE_COUNT,			// P6051
	PARAM_DISK_THICK,				// P6052
	*/
	if (pa::GET_CURRENT_USERMODE() == pa::USER_MODE_USR)
	{
		return 0;
	}
	else if (pa::GET_CURRENT_USERMODE() == pa::USER_MODE_MGR)
	{
		switch( nCurSel )
		{
		case pa::SAutoCalCoordinateOffsetParam::PARAM_TOOL_NO:
		case pa::SAutoCalCoordinateOffsetParam::PARAM_TOOL_DIAMETER:
		case pa::SAutoCalCoordinateOffsetParam::PARAM_DISK_THICK:
			break;
		default:
			return 0;
		}
	}

	//////////////////////////////////////////////////////////////////////////
	// 2020.02.26. 아래 주석 처리 
// 	if( pa::GET_CURRENT_USERMODE() < pa::USER_MODE_RND )
// 	{
// 		return 0;
// 	}

	dlg.SetIsFloatType( TRUE );
	dlg.SetPrevNumber( pa::PPAStatus->GetAutoCalCoordinateOffsetParam()->fParam[nCurSel] );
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
			case pa::SAutoCalCoordinateOffsetParam::PARAM_TOOL_NO:
				// 툴 번호를 사용할 수 있는지 확인 
				bRet = pa::PPAStatus->GetMeasureParamEtc()->CheckToolNo( (int)fVal, strErrMsg );
				break;
			case pa::SAutoCalCoordinateOffsetParam::PARAM_TOOL_DIAMETER:
				// 툴 두께 확인
				bRet = pa::PPAStatus->GetMeasureParamEtc()->CheckToolDiameter( fVal, strErrMsg );
				break;
			case pa::SAutoCalCoordinateOffsetParam::PARAM_DISK_THICK:
				// 디스크 두께 확인 
				bRet = pa::PPAStatus->GetMeasureParamEtc()->CheckDiskThickness( fVal, strErrMsg );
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

		pa::PPAStatus->GetAutoCalCoordinateOffsetParam()->fParam[nCurSel] = fVal;

		//////////////////////////////////////////////////////////////////////////
		// save to file 버튼의 상태를 변경 
		((CSetupTeachingDlg*)pParent_)->ResetSaveToFileButtonState( CSetupTeachingDlg::SUB_PAGE_AT_COORDINATE_OFFSET );
		//////////////////////////////////////////////////////////////////////////
	}

	// 	update_TeachingPointListBox();
	UpdateOptionListBox();

	return 0;
}

//////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////

void CSetupTeachingAutoCalCoordOffsetDlg::OnTimer(UINT_PTR nIDEvent)
{
	if( nIDEvent == 1 )
	{
		KillTimer( 1 );

		updateButtonState();

		if( pa::PPAStatus->GetRunMode() == pa::RUNMODE_RUN )
		{
			updateCheckBoxState();
		}

		if( IsWindowVisible() ) {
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

void CSetupTeachingAutoCalCoordOffsetDlg::updateButtonState()
{
	static int PREV_CHECK_STATE[7] = { -1, -1, -1, -1, -1, -1, -1 };
	int check_btn_id[] = { 
		IDC_CHECK_DUMMY, IDC_CHECK_AAXIS_HORIZ, IDC_CHECK_BAXIS_HORIZ,
		IDC_CHECK_XAXIS_CENTER, IDC_CHECK_YAXIS_CENTER, IDC_CHECK_ZAXIS_ORG_OFFSET,
		IDC_CHECK_AB_DISTANCE };
	int curr_check_state[7];
	int is_stop_mode = (pa::PPAStatus->GetRunMode() == pa::RUNMODE_STOP ) ? 1 : 0;

	//////////////////////////////////////////////////////////////////////////
	// check-box state
//	if( pa::PSWConfig->GetConfigData()->nNumAxis <= 3 ) {
	if( pa::MODEL_INFO.GetNumAxis() <= 3 ) {
		curr_check_state[0] = 0;
		curr_check_state[1] = 0;
		curr_check_state[2] = 0;
		curr_check_state[3] = 0;
		curr_check_state[4] = 0;
		curr_check_state[5] = 0;
		curr_check_state[6] = 0;
	}
//	else if( pa::PSWConfig->GetConfigData()->nNumAxis == 4 ) {
	else if( pa::MODEL_INFO.GetNumAxis() == 4 ) {
		curr_check_state[0] = 1;
		curr_check_state[1] = 1;
		curr_check_state[2] = 0;
		curr_check_state[3] = 1;
		curr_check_state[4] = 0;
		curr_check_state[5] = 1;
		curr_check_state[6] = 0;
	}
	else {
		curr_check_state[0] = 1;
		curr_check_state[1] = 1;
		curr_check_state[2] = 1;
		curr_check_state[3] = 1;
		curr_check_state[4] = 1;
		curr_check_state[5] = 1;
		curr_check_state[6] = 1;
	}

	for( int i = 0; i<7; i++ ) {
		curr_check_state[i] = is_stop_mode && curr_check_state[i];
		if( PREV_CHECK_STATE[i] != curr_check_state[i] ) {
			PREV_CHECK_STATE[i] = curr_check_state[i];
			((CButton*)GetDlgItem( check_btn_id[i]))->EnableWindow( PREV_CHECK_STATE[i] );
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
	// run button state 
	// step 번호 50000~ 52000이면 auto teaching for coordinate offset 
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
			if( run_step >= 50000 && run_step < 52000 ) {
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

	if( PREV_BTN_MODE != curr_btn_mode ) {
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
				// 완료 메시지 박스
				TRACE( _T("Auto Calibration Complete !!!\n") );
				CString strMsg;
				strMsg.Format( _T("Auto Calibration Complete !!!") );
				CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_CLOSE, CMsgDlg::ICON_INFO, strMsg );
				CMsgDlgThread::GetInstance()->Wait();		
			//	CMsgDlgThread::GetInstance()->Hide();
			}
		}
	} 
	if( PREV_BTN_ENABLE != curr_btn_enable ) {
		PREV_BTN_ENABLE = curr_btn_enable;
		((CButton*)GetDlgItem(IDC_BUTTON_START_STOP))->EnableWindow( PREV_BTN_ENABLE );
	}
}

void CSetupTeachingAutoCalCoordOffsetDlg::updateCheckBoxState()
{
	static int PREV_SELECT[7] = { -1, -1, -1, -1, -1, -1, -1 };
	int nID_CHECKBOX[7] = { 
		IDC_CHECK_DUMMY, IDC_CHECK_AAXIS_HORIZ, IDC_CHECK_XAXIS_CENTER,
		IDC_CHECK_BAXIS_HORIZ, IDC_CHECK_YAXIS_CENTER, IDC_CHECK_ZAXIS_ORG_OFFSET,
		IDC_CHECK_AB_DISTANCE
	};

	for( int i = 0; i<7; i++ )
	{
		if( PREV_SELECT[i] != pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[i] )
		{
			PREV_SELECT[i] = pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[i];
			((CButton*)GetDlgItem(nID_CHECKBOX[i]))->SetCheck( PREV_SELECT[i] );
		}
	}
}

//////////////////////////////////////////////////////////////////////////

void CSetupTeachingAutoCalCoordOffsetDlg::OnBnClickedButtonStartStop()
{
	CString strBtn;
	CString strMsg;

	((CButton*)GetDlgItem(IDC_BUTTON_START_STOP))->GetWindowText( strBtn );

	if( strBtn == CString( _T("Start") ) )
	{
		strMsg.Format( _T("do you want to start auto calibration ?") );
		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_OKCANCEL, CMsgDlg::ICON_QUEST, strMsg );
		CMsgDlg::EN_RET ret = CMsgDlgThread::GetInstance()->Wait();

		if( ret == CMsgDlg::RET_OK ) 
		{
			nIsPressStopButton_ = 0;

			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[0] = ((CButton*)GetDlgItem(IDC_CHECK_DUMMY))->GetCheck();
			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[1] = ((CButton*)GetDlgItem(IDC_CHECK_AAXIS_HORIZ))->GetCheck();
			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[2] = ((CButton*)GetDlgItem(IDC_CHECK_XAXIS_CENTER))->GetCheck();
			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[3] = ((CButton*)GetDlgItem(IDC_CHECK_BAXIS_HORIZ))->GetCheck();
			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[4] = ((CButton*)GetDlgItem(IDC_CHECK_YAXIS_CENTER))->GetCheck();
			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[5] = ((CButton*)GetDlgItem(IDC_CHECK_ZAXIS_ORG_OFFSET))->GetCheck();
			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[6] = ((CButton*)GetDlgItem(IDC_CHECK_AB_DISTANCE))->GetCheck();

#ifdef _STANDARD_COORD_
			if (pa::MODEL_INFO.GetNumAxis() == 4 ) {
				pa::PPAStatus->GetThreadState()->hAutoCal_RotateAxis = pa::AXIS_B;
			} 
			else {
				pa::PPAStatus->GetThreadState()->hAutoCal_RotateAxis = pa::AXIS_A;
			}
#else 
			if (pa::MODEL_INFO.GetNumAxis() == 4 ) {
				pa::PPAStatus->GetThreadState()->hAutoCal_RotateAxis = pa::AXIS_A;
			} 
			else {
				pa::PPAStatus->GetThreadState()->hAutoCal_RotateAxis = pa::AXIS_B;
			}
#endif 
			PPNC_IPC_CLIENT->Start_AutoCal_CoordinateOffset();
		}
	}
	else if( strBtn == CString( _T("Stop") ) )
	{
		strMsg.Format( _T("do you want to stop auto calibration ?") );
		CMsgDlgThread::GetInstance()->Show( CMsgDlg::TYPE_OKCANCEL, CMsgDlg::ICON_QUEST, strMsg );
		CMsgDlg::EN_RET ret = CMsgDlgThread::GetInstance()->Wait();

		if( ret == CMsgDlg::RET_OK ) 
		{
			nIsPressStopButton_ = 1;

			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[0] = 0; 
			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[1] = 0;
			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[2] = 0;
			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[3] = 0;
			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[4] = 0;
			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[5] = 0;
			pa::PPAStatus->GetThreadState()->nAutoCal_CheckingItem[6] = 0;

			PPNC_IPC_CLIENT->Stop_AutoCal_CoordinateOffset();
		}
	}
}

void CSetupTeachingAutoCalCoordOffsetDlg::OnBnClickedCheckDummy()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void CSetupTeachingAutoCalCoordOffsetDlg::OnBnClickedCheckAaxisHoriz()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void CSetupTeachingAutoCalCoordOffsetDlg::OnBnClickedCheckBaxisHoriz()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void CSetupTeachingAutoCalCoordOffsetDlg::OnBnClickedCheckXaxisCenter()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void CSetupTeachingAutoCalCoordOffsetDlg::OnBnClickedCheckYaxisCenter()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void CSetupTeachingAutoCalCoordOffsetDlg::OnBnClickedCheckZaxisOrgOffset()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

// 모든 측정 항목을 체크 한다 
void CSetupTeachingAutoCalCoordOffsetDlg::OnBnClickedButtonSelectAll()
{
	int axis_5_id[] = 
	{
		IDC_CHECK_DUMMY, IDC_CHECK_AAXIS_HORIZ, IDC_CHECK_BAXIS_HORIZ,
		IDC_CHECK_XAXIS_CENTER, IDC_CHECK_YAXIS_CENTER, IDC_CHECK_ZAXIS_ORG_OFFSET
	};
	int axis_4_id[] = 
	{
		IDC_CHECK_DUMMY, IDC_CHECK_AAXIS_HORIZ, 
		IDC_CHECK_XAXIS_CENTER, IDC_CHECK_ZAXIS_ORG_OFFSET
	};

	for (int i = 0; i<6; i++) 
	{
		((CButton*)GetDlgItem(axis_5_id[i]))->SetCheck(FALSE);
	}

	if (pa::MODEL_INFO.GetNumAxis() == 5) 
	{
		for (int i = 0; i<6; i++) 
		{
			((CButton*)GetDlgItem(axis_5_id[i]))->SetCheck(TRUE);
		}
	}
	else if (pa::MODEL_INFO.GetNumAxis() == 4) 
	{
		for (int i = 0; i<4; i++) 
		{
			((CButton*)GetDlgItem(axis_4_id[i]))->SetCheck(TRUE);
		}
	}
}

// 모든 측정 항목의 체크를 클리어 한다 
void CSetupTeachingAutoCalCoordOffsetDlg::OnBnClickedButtonClearAll()
{
	int axis_5_id[] = { 
		IDC_CHECK_DUMMY, IDC_CHECK_AAXIS_HORIZ, IDC_CHECK_BAXIS_HORIZ,
		IDC_CHECK_XAXIS_CENTER, IDC_CHECK_YAXIS_CENTER, IDC_CHECK_ZAXIS_ORG_OFFSET
	};

	for (int i = 0; i<6; i++)
	{
		((CButton*)GetDlgItem(axis_5_id[i]))->SetCheck(FALSE);
	}
}
