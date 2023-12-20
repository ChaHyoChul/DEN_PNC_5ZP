#pragma once

#include "TitleBarWnd.h"
#include "OptionDataListBox.h"
#include "afxwin.h"

// CSetupMultiOriginDlg 대화 상자입니다.

class CSetupMultiOriginDlg : public CDialogListPage
{
public:
	enum EN_SUB_PAGE
	{
		SUB_PAGE_MULTI_ORG = 0,
		SUB_PAGE_MULTI_ORG_TEACH
	};

private:
	DECLARE_DYNCREATE(CSetupMultiOriginDlg)

	CWnd*	pParentWnd_;
	TCHAR*	pResourcePath_;

	hcutil::CCanvasCE*	pCanvasCE_;

	CDialogMap			*pDlgMap_;			// 
	EN_SUB_PAGE			hCurrSubPage_;		// 

	BOOL	bIsModify_;
	BOOL	bIsModifyAutoTeach_;
	BOOL	isATCOpened_;

	CTitleBarWnd*		pTitleBarWnd_;
	CFont				fntButton_;
	CFont				fntHolderList_;
	CBrush				brhBackground_;
	CBrush				brhBackButton_;

	COptionDataListBox*	pDataListBox_;

	CRect CUIrectSMO;

	// 백업용 데이터 
	pa::SMultiOriginData	hTempMultiOriginData_;

	//
	void update_button_state();

	// multi origin 데이터를 제어기에서 pc로 읽어 들인다 
	void upload_to_pc();

	// 제어기에 "sav" 명령 전송 
	void save_control();	

	// listbox 
	void reflash_listbox();

	// 
	void reflash_max_min_data();

	//
	void writeLog( LPCTSTR log_msg );

	void initialize_DlgMap();
	void destroy_DlgMap();

	void display_select_holder_number();

	void update_atc_door_state();
	void update_block_clamp_state();
	void initialize_blockclamp_button();

public:
	CSetupMultiOriginDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSetupMultiOriginDlg();

	void SetParentWnd( CWnd* pParent ) { pParentWnd_ = pParent; }
	virtual void StartPageWork();
	virtual void StopPageWork();
	virtual void UpdatePage();

	void SetModifyAutoTeach( BOOL b ) { bIsModifyAutoTeach_ = b; }

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_SETUP_MULTIORG };


protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
protected:
	virtual void PreInitDialog();
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnDestroy();
	afx_msg void OnBnClickedButtonClose();
	LRESULT OnNotifyPointDataListBox(WPARAM wparam, LPARAM lparam);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnBnClickedButtonDownloadToCtrl();
//	afx_msg void OnBnClickedButtonUploadToPc();
	afx_msg void OnBnClickedButtonSav();
	afx_msg void OnBnClickedButtonAutoTeach();
	afx_msg void OnBnClickedButtonLoad();
	afx_msg LRESULT OnWindowMove(WPARAM wparam, LPARAM lparam);
	afx_msg void OnStnClickedStaticTable2();
	CListBox lbHolderList_;
	afx_msg void OnBnClickedButtonSelectHolder();
	afx_msg void OnBnClickedCheckAtcDoor();
	CButton btnBlockClamp_;
	afx_msg void OnBnClickedButtonBlockClamp();
};
