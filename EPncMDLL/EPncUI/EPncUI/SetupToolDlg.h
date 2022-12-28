#pragma once
#include "afxwin.h"
#include "TitleBarWnd.h"
#include "ToolIndexDispWnd.h"
#include "ToolListBoxEx.h"
#include "ToolDrawWnd.h"
#include "ToolDrawIndexWnd.h"

// CSetupToolDlg 대화 상자입니다.

class CSetupToolDlg : public CDialogListPage
{
	DECLARE_DYNCREATE(CSetupToolDlg)

	CWnd* pParentWnd_;
	TCHAR*	pResourcePath_;
	CRect	PCUIrectST; 
	hcutil::CCanvasCE*	pCanvasCE_;

	CTitleBarWnd*		pTitleBarWnd_;			// Tool Managenent 
	CToolListBoxEx*		pToolListBox_;			// 
	CToolIndexDispWnd*	pToolIndexDispWnd_;		// ListBox's Item (Tool 정보 표시) 
	CToolDrawWnd*		pToolDrawWnd_;			// 오른쪽 Tool pocket 모양을 그리는 윈도우 
	CToolDrawIndexWnd*	pToolDrawIndexWnd_;		// ToolDrawIndexWnd 윈도우 아래 "Curremt/Selected/Error" 화면 표시 

	DWORD	dwPrevErr_[pa::MAX_TOOL_NUM];
	DWORD	dwPrevMax_[pa::MAX_TOOL_NUM];
	DWORD	dwPrevCur_[pa::MAX_TOOL_NUM];

	DWORD	dwPrevUsingTimeErr[pa::MAX_TOOL_NUM];
	DWORD	dwPrevUsingTimeMax[pa::MAX_TOOL_NUM];
	DWORD	dwPrevUsingTimeCur[pa::MAX_TOOL_NUM];

	int		nPrevToolNo_;
	int		nPrevSpindleRun_;

public:
	CSetupToolDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSetupToolDlg();

	TCHAR*	szGetToolCommand[8];			// Get Tool을 위한 커맨드
	int		nSpindleOverride_;

	BOOL	bDirectAccess_;					// Operation 화면에서 직접 접근 

	CBrush	brhBkgnd_;						// 다이얼로그 배경 색 
	CBrush	brhBackButton_;

	CFont	fntButton_;						// 버튼의 폰트 
	CFont	fntRelToolList_;				// 리스트의 폰트 
	CFont	fntMenuButton_;					// 매뉴 버튼 
	CFont	fntSpindleRPM_;

	CButton chkMaxToolUsageTime_;
	CButton chkUsingBackupTool_;
	CButton chkBtnToolClamp_;
	CButton	chkBtnSpindleRun_;

	CString strErrMsg[pa::MAX_TOOL_NUM];
	BOOL is_tool_error[pa::MAX_TOOL_NUM];

	// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_SETUP_TOOL };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	virtual void StartPageWork();
	virtual void StopPageWork();

	void updateBackupTool();
	void updateToolErrMsg();
	void updateSpindleRPM();
	void updateState_MenuButton();
	void updateUsingTime();

	void writeLog( LPCTSTR log_msg );
	void SetParentWnd( CWnd* p ) { pParentWnd_ = p; }
	void SetDirectAccess( BOOL b ) { bDirectAccess_ = b; };

	CString GetToolErrMsg(int ToolNum);
	int GetCurSel();
	void SetCurSel(int nCursel);
	BOOL GetToolErrStatus(int ToolNum);
	void setSpindleRPMOverride( int new_ovr );

	void send_maxxlink_data();

	void DrawTools(CBrush* brush, int radius);
	void initToolDrawWnd();
	void initToolDrawIndexWnd();
	void RedrawToolDrawing();
	void RedrawListBox(int nCurSel);
	void RedrawBackupTool();
	void LoadBackupToolMatrix();

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnPaint();

	BOOL isToolClamp_;
	BOOL isSpindleRun_;
	BOOL isATCOpened_;

protected:
	virtual void PreInitDialog();
public:
	afx_msg void OnBnClickedButtonUp();
	afx_msg void OnBnClickedButtonDown();
	afx_msg void OnBnClickedButtonClose();
	afx_msg void OnBnClickedButtonGetTool();
	afx_msg void OnBnClickedButtonToolReturn();
	afx_msg void OnBnClickedButtonResetToolNo();
	afx_msg void OnBnClickedCheckToolClampUnclamp();
	afx_msg void OnBnClickedCheckSpindleRun();
	afx_msg void OnBnClickedCheckAtcDoor();
	afx_msg void OnBnClickedButtonClearError();
	afx_msg void OnBnClickedButtonResetUsageTime();
	afx_msg void OnBnClickedButtonEditTool();
	afx_msg void OnBnClickedCheckMaxUsageTime();
	afx_msg void OnBnClickedCheckUsingBackupTool();
};

