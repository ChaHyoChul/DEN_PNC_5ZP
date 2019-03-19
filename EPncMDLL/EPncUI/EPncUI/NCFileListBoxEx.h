#pragma once


// CNCFileListBoxEx

class CNCFileListBoxEx : public CListBox, public pa::INCFileMgrObserver
{
	DECLARE_DYNAMIC(CNCFileListBoxEx)

	COLORREF	clrBkgnd_;		// 배경 색 
	CBrush		brhBkgnd_;		// 배경 블러쉬
	CFont		hFont_;			// 문자 폰트 
	CFont		hFontSelect_;	// 선택된 문자 폰트 

	CSize		szFont_;			// 폰트 크기
	int			nItemHeight_;		// list item의 높이 
	int			nLineNumPerCtrl_;	// 컨트롤에 표시되는 Item의 개수 

	int		nPrevSelIndex_;

	BOOL	bShowAllSelectDlg_;		// 3초 이상 눌렸을 경우, All Select 다이얼로그를 띄운다 

public:
	CNCFileListBoxEx();
	virtual ~CNCFileListBoxEx();

	void SetBackgroundColor( COLORREF clrBkgnd );
	void SetFontSize( int nCX, int nCY );
	void SetItemHeight( int nItemHeight );

	void UpdateFileList();

	void SelectAll();
	void UnselectAll();
	void MoveUp( BOOL bSort=FALSE );
	void MoveDown( BOOL bSort=FALSE );
	void Expand();
	void Collapse();

	int GetSelectedFileName( CString strFileNames[] );			// 선택된 NC File 이름을 리턴 한다 
	int GetUpDownSelectedFileName( CString strFileNames[] );
	BOOL DoesExist( CString strFileName );


	//////////////////////////////////////////////////////////////////////////
	// INCFileMgrObserver's Virtual Method
public:
	virtual void NCFMObsvr_AddNewNCFile();						// 리스트 마지막에 새로 작업을 등록 
	virtual void NCFMObsvr_InsertNewNCFile( int nIndex );		// nIndex 번째 새로 작업을 등록 
	virtual void NCFMObsvr_RemoveNCFile( int nIndex );			// nIndex 번째 작업 데이터 삭제 
	virtual void NCFMObsvr_MoveUpNCFile( int nIndex );			// nIndex 번째 작업 데이터 Up
	virtual void NCFMObsvr_MoveDownNCFile( int nIndex );		// nIndex 번째 작업 데이터 Down  
	virtual void NCFMObsvr_SetCurrentWorkIndex( int nIndex );	// nIndex 번째 작업 데이터 선택 됨 
	virtual void NCFMObsvr_UpdateNCFileInfo( int nIndex );		// nIndex 번째 작업 데이터 정보를 Update 한다 
	virtual void NCFMObsvr_UpdateNCFileList();

protected:
	DECLARE_MESSAGE_MAP()
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
public:
	virtual void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg HBRUSH CtlColor(CDC* /*pDC*/, UINT /*nCtlColor*/);
//	virtual void DeleteItem(LPDELETEITEMSTRUCT lpDeleteItemStruct);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};


