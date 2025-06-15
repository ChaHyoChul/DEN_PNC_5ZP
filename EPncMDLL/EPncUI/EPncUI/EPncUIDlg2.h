#pragma once

#include "AutoLoaderRefillDlg.h"
#include "NCFileListBoxEx.h"
#include "IconWnd.h"

// CEPncUIDlg2 대화 상자입니다.

class CEPncUIDlg2 : public CDialog
{
	DECLARE_DYNAMIC(CEPncUIDlg2)

public:
	enum EN_OPER_BUTTON
	{
		OPER_BTN_EMO = 0,
		OPER_BTN_SETUP,
		OPER_BTN_START,
		OPER_BTN_PAUSE,
		OPER_BTN_STOP,
		OPER_BTN_OPEN,
		OPER_BTN_READY_POS,
		OPER_BTN_TOOL,
		OPER_BTN_TOOL_ERROR,	// Tool에 Error가 있을 때, 버튼 전환
		OPER_BTN_BLOCK,			// Vacuum 과 같이 사용 
		OPER_BTN_CLEAN, 
		OPER_BTN_NCFILE_ADD,
		OPER_BTN_NCFILE_DELETE,
		OPER_BTN_NCFILE_UP,
		OPER_BTN_NCIFLE_DOWN,

		OPER_BTN_TOOL_COLLET,
		OPER_BTN_TOOL_ATCDOOR,
		OPER_BTN_TOOL_RETURN,
		OPER_BTN_TOOL_SETUP,

		OPER_BTN_EXPAND,
		OPER_BTN_COLLAPSE,

		OPER_BTN_FLV_COPY_TO_USB,

		OPER_BTN_FLV_SELECT_ALL,
		OPER_BTN_FLV_DESELECT_ALL,
		
		OPER_BTN_RESCAN_CASSETTE,
		OPER_BTN_RETURN_ITEMS,
		OPER_BTN_AL_INIT_POS, 

// 		OPER_BTN_PROGRAM_COLLAPSE,	// PC 버전 추가 
// 		OPER_BTN_PROGRAM_CLOSE,		// PC 버전 추가 

		OPER_BTN_MANUAL_1,
		OPER_BTN_MANUAL_2,
		OPER_BTN_MANUAL_3,
		OPER_BTN_MANUAL_4,
		OPER_BTN_MANUAL_5,
		OPER_BTN_MANUAL_6,

		OPER_BTN_NUM
	};

	enum EN_STATUS {
		STATUS_TOOL_TITLE,
		STATUS_TOOL_INFO1,		// NO.1 
//		STATUS_TOOL_INFO2,		// 05:20:30
		STATUS_TOOL_INFO2_1,
		STATUS_TOOL_INFO2_2,
		STATUS_TOOL_INFO2_3,
		STATUS_TOOL_INFO3,		// [55%]
		STATUS_SPINDLE_TITLE,
		STATUS_SPINDLE,			// 1800 RPM
		STATUS_FEEDRATE_TITLE,
		STATUS_FEEDRATE,		// 1000
		STATUS_MILLING_TIME_TITLE,
		STATUS_MILLING_TIME_STATUS1,
		STATUS_MILLING_TIME_STATUS2,
		STATUS_MILLING_TIME_STATUS1_1,
		STATUS_MILLING_TIME_STATUS1_2,
		STATUS_MILLING_TIME_STATUS1_3,
		STATUS_PROG_RATE1,		// progress bar
		STATUS_PROG_RATE2,		// rate text 

//		STATUS_NUM_SELECT_NCFILE,

		STATUS_NUM
	};
	
	enum EN_STATUS_ICON {
		STATUS_ICON_USB = 0,
		STATUS_ICON_REMOTE,
		STATUS_ICON_BLOCK,	
		STATUS_ICON_NUM
	};
private:
//	HANDLE		hEvent_;

	TCHAR*				pResourcePath_;
	hcutil::CCanvasCE*	pCanvasCE_;
	int					nBackgroundLayerIndex_;
	int					nStatusLayerIndex_;

	CImgButtonEx2*			pOperButtonsEx_[OPER_BTN_NUM];
	CNCFileListBoxEx*		pNCFileListBoxEx_;
	CAutoLoaderStateWnd*	pAutoLoaderStateWnd_;

	CFont	hFntRate_;
	CFont	hFntStatusTitle_;
	CFont	hFntStatus_;
	CFont	hFntNcFile_;
	CFont	hFntModel_;
	CFont	hFntMaxxLink_;
	CBrush	m_brModelInfo;
	CBrush	m_brNCFileInfo;
	CBrush	m_brProgressPercent;

	BOOL	bConnectedUsbMemory_;

	BOOL	bToolButtonPressed_;						// 툴 버튼이 눌렸을 경우, TRUE
	BOOL	bReadyPosButtonPressed_;						// Ready Poisition button pressed -> TRUE

	CIconWnd*	pIconWnd_[STATUS_ICON_NUM];
	CRect		rcStatusArea_[STATUS_NUM];				// 상태 출력 영역 
	CRect		rcStatusIconArea_[STATUS_ICON_NUM];

	int			nPREV_MILLING_TIME_;					// 가공 남은 시간 
	int			nBEFORE_TOOLCHANGE_RUNNINGTIME_;		// 툴 교체전 까지 가공시간

	int			millingStartLine;
	int			nNumManualButton_;						// 매뉴얼 버튼의 개수 

	BOOL		isUSBConnected_;
	CString		strDriverName_;
	BOOL		isToolError_;

	CRect	CUICRect_m;
	LPPOINT NewPos;

private:
	void init_status_layout();

	void draw_model_info();

	void draw_MaxxLink_info();

	void initialize_OperButtons();
	void destroy_OperButtons();

	BOOL preinitialize_pmac_object( CString& strErrMsg );

	BOOL initialize_pmac_object( CString& strErrMsg );
	void destroy_pmac_object();

	BOOL initialize_NCFileListBox( CString& strErrMsg );
	void destroy_NCFileListBox();

	BOOL initialize_AutoLoaderStateWnd( CString& strErrMsg );
	void destroy_AutoLoaderStateWnd();

	BOOL initialize_ErrorDlg();
	void destroy_ErrorDlg();

	BOOL initialize_SetupDlg();
	void destroy_SetupDlg();

	BOOL initialize_NcFileAddDlg();
	void destroy_NcFileAddDlg();

	BOOL initialize_StatusIconWnd();
	void destroy_StatusIconWnd();

	BOOL initialize_ToolPocketObject();
	void destroy_ToolPocketObject();

	void updateButtonState();						// 화면중 버튼 상태를 갱신 한다

	void updateNCFileListBox();						// ncfile 리스트의 상태를 갱신한다 

//	void updateStatus();							// tool info, spindle, feedrate 출력. 아래 4개의 함수로 대체 함 

	void updateToolInfoDisp();						// 현재 잡고있는 툴 정보를 화면에 표시
	void updateSpindleInfoDisp();					// 스핀들 정보를 화면에 표시 
	void updateFeedRateInfoDisp();					// FeedRate 정보를 화면에 표시 
	void updateMillingTimeDisp();					// 가공 시간 정보를 화면에 표시 
	void updateNumSelectNcFileDisp();				// 선택된 NC 파일 개수를 화면에 표시
	void updateRemoteModeDisp();					// remote mode 표시 출력 
	void updateUsbMemConnectDisp();					// usb memory 표시 출력
	void updateBlockExistDisp();
	void updateProgressBarStatus();					// 작업 진행상태 표시 출력  

	//
	void doButtonEMO();
	void doButtonSetup();
	void doButtonRunPause();
	void doButtonStop();
	void doButtonOpen();
	void doButtonReadyPos();
	void doButtonMoveReadyPos();
	void doButtonManual(int id);
	void doButtonTool();
	void doButtonBlock();
	void doButtonClean();
	void doButtonNcFileAdd();
	void doButtonNcFileDelete();
	void doButtonNcFileMoveUp();
	void doButtonNcFileMoveDown();
	void doButtonToolCollet();
	void doButtonToolATCDoor();
	void doButtonToolReturn();
	void doButtonToolSetup();
	void doButtonExpand();
	void doButtonCollapse();
	void doButtonCopyToUSB();
	void doButtonFLVSelectAll();
	void doButtonFLVDeselectAll();
	void doButtonRescanCassette();
	void doButtonReturnItems();
	void doButtonAutoloaderInitPos();
// 	void doButtonProgramCollapse();
// 	void doButtonProgramClose();

	void writeLog( LPCTSTR log_msg );

	void updateDemoModeDisp();						// demo mode 표시 출력 

	int calcExcpetTime( DWORD dwRunningTime, int nTotalLine, int nCurrLine );
	int calcExcpetTime2( DWORD dwRunningTime, int nTotalLine, int nCurrLine );
	int findRemainingTime( int nTotalLine, int nCurrLine );

	bool WaitForFileToOpen(DWORD dwTimeout) ;
	void getManualButtonInfo(int* pNumManualButton, CString* strButtonName);

	void DeleteLeftOverNCFiles();
	BOOL OnDeviceChange(UINT nEventType, DWORD dwData);

public:
	BOOL Splash_Call_Init(int stepNo);	// Splash 다이얼로그에서, 프로그램을 초기화 하기 위해 호출 (step => 0 ~ 20)
	void Quit();

public:
	CEPncUIDlg2(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CEPncUIDlg2();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_EPNCUI_DIALOG2 };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
	virtual void PreInitDialog();
public:
	afx_msg void OnPaint();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg LRESULT OnImgButtonExClicked(WPARAM wparam, LPARAM lparam); // WM_IMGBUTTONEX_CLICKED
	afx_msg LRESULT OnAutoLoaderRefill(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnUsbMemory(WPARAM wparam, LPARAM lparam);

	afx_msg LRESULT OnNcHitTest(CPoint point);
	afx_msg void OnMove(int x, int y);

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnWindowPosChanging(WINDOWPOS FAR* lpwndpos); 

	afx_msg LRESULT OnEPncUIDlgQuit(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnSplashStep(WPARAM wparam, LPARAM lparam);

	afx_msg LRESULT OnSetup(WPARAM wparam, LPARAM lparam);

	afx_msg LRESULT OnEPncUIHide(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnEPncUIExit(WPARAM wparam, LPARAM lparam);

	static double F_CURRENT_RUN_RATE;

	//////////////////////////////////////////////////////////////////////////
	// running 시간을 첵크하기 위해...
	// 시간을 저장할 라이 번호를 입력한 후, 현재 라인이 저장된 라인보다 크면 라인 번호와 시간 저장 
	// 시간 저장 라인 번호도 갱신 
#ifdef _SAVE_RUNTIME_UI_
	int DBG_SAVE_RUNNING_TIME;
	void SAVE_RUNNING_TIME(BOOL b, TCHAR* pFilePath, int nLineNo, int nRunningTime, int nRemainTime, int nRemainTime2 );
#endif
	//////////////////////////////////////////////////////////////////////////
	afx_msg void OnBnClickedButtonV2Emo2();
	afx_msg void OnClose();
};
