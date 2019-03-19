// EPncUIDlg.h : 헤더 파일
//

#pragma once
#include "AutoLoaderRefillDlg.h"
#include "NCFileListBoxEx.h"

//////////////////////////////////////////////////////////////////////////
#define WM_USB_MEMORY		(WM_USER+160)		// wparam : 0(not connect), 1(connect)
//////////////////////////////////////////////////////////////////////////

// CEPncUIDlg 대화 상자
class CEPncUIDlg : public CDialog
{
public:
	enum EN_OPER_BUTTON
	{
		OPER_BTN_EMG_RESET = 0,
		OPER_BTN_HOME,
		OPER_BTN_TOOL_CALMP_UNCLAMP,
		OPER_BTN_BLOCK_GRIP_UNGRIP,
		OPER_BTN_SETUP,
		OPER_BTN_OPEN,
		OPER_BTN_RUN,
		OPER_BTN_PAUSE_STOP,
		OPER_BTN_NCFILE_MGR,
		OPER_BTN_NCFILE_UP,
		OPER_BTN_NCFILE_DN,
		OPER_BTN_MANUAL,		// ReadyPos 버튼으로 사용 (pause-stop 버튼 위치)
		OPER_BTN_NUM
	};

private:
	HANDLE	hEvent_;

	TCHAR*				pResourcePath_;
	hcutil::CCanvasCE*	pCanvasCE_;
	int					nBackgroundLayerIndex_;

//	CImgButtonEx*			pOperButtons_[OPER_BTN_NUM];
	CImgButtonEx2*			pOperButtonsEx_[OPER_BTN_NUM];
	CNCFileListBoxEx*		pNCFileListBoxEx_;
	CAutoLoaderStateWnd*	pAutoLoaderStateWnd_;
	CNCStatusBarWnd*		pNCStateBarWnd_;
	
	BOOL	bConnectedUsbMemory_;

private:
	void draw_model_info();

	void initialize_OperButtons();
	void destroy_OperButtons();

	BOOL preinitialize_pmac_object( CString& strErrMsg );

	BOOL initialize_pmac_object( CString& strErrMsg );
	void destroy_pmac_object();

	BOOL initialize_NCFileListBox( CString& strErrMsg );
	void destroy_NCFileListBox();

	BOOL initialize_AutoLoaderStateWnd( CString& strErrMsg );
	void destroy_AutoLoaderStateWnd();

	BOOL initialize_NCStateBarWnd( CString& strErrMgs );
	void destroy_NCStateBarWnd();

	BOOL initialize_ErrorDlg();
	void destroy_ErrorDlg();

	BOOL initialize_SetupDlg();
	void destroy_SetupDlg();

	void updateButtonState();						// 화면중 버튼 상태를 갱신 한다

	void updateNCFileListBox();						// ncfile 리스트의 상태를 갱신한다 

	void updateOperationM28Disp();					// 
	void updateRemoteModeDisp();					// remote mode 표시 출력 
	void updateDemoModeDisp();						// demo mode 표시 출력 
	void updateUsbMemConnectDisp();					// usb memory 표시 출력
	void updateConnStatePmac();

	void doButtonEmoReset();
	void doButtonHome();
// 	void doButtonOperModeChange();
	void doButtonToolClampUnclamp();
	void doButtonBlockGripUngrip();
	void doButtonSetup();
	void doButtonOpen();
	void doButtonRun();
	void doButtonPauseStop();
	void doButtonNCFileMgr();
	void doButtonNCFileUp();
	void doButtonNCFuleDn();
	void doButtonMoveResdyPosition();

	void writeLog( LPCTSTR log_msg );

// 생성입니다.
public:
	CEPncUIDlg(CWnd* pParent = NULL);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
	enum { IDD = IDD_EPNCUI_DIALOG };


	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.

// 구현입니다.
protected:
	HICON m_hIcon;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
#if defined(_DEVICE_RESOLUTION_AWARE) && !defined(WIN32_PLATFORM_WFSP)
	afx_msg void OnSize(UINT /*nType*/, int /*cx*/, int /*cy*/);
#endif
	DECLARE_MESSAGE_MAP()
	virtual void PreInitDialog();
public:
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg LRESULT OnImgButtonExClicked(WPARAM wparam, LPARAM lparam); // WM_IMGBUTTONEX_CLICKED
	afx_msg LRESULT OnAutoLoaderRefill(WPARAM wparam, LPARAM lparam);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg LRESULT OnUsbMemory(WPARAM wparam, LPARAM lparam);
};
