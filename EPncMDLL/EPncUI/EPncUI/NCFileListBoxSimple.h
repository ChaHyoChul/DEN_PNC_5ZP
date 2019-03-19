#pragma once

//////////////////////////////////////////////////////////////////////////
// CNCFileListBoxSimple
// 
// NCFileMgr의 상태를 간단히 표시 
//
//	--------------------------------------------------------------------
//	    | File Name                                             | Size
//	    |                                                       | Unit
//	--------------------------------------------------------------------
//
//	> 작업의 현재 상태를 FileName 배경색으로 표시 
//	> 현재 작업중인 Item은 삭제할 수 없도록 한다 
//
//////////////////////////////////////////////////////////////////////////

class CNCFileListBoxSimple : public CListBox, public pa::INCFileMgrObserver
{
	DECLARE_DYNAMIC(CNCFileListBoxSimple)

	COLORREF	clrBkgnd_;		// 배경 색 
	CBrush		brhBkgnd_;		// 배경 블러쉬
	CFont		hFont_;			// 문자 폰트 

	CSize		szFont_;			// 폰트 크기
	int			nItemHeight_;		// list item의 높이 
	int			nLineNumPerCtrl_;	// 컨트롤에 표시할 수 있는 라인 개수 

public:
	CNCFileListBoxSimple();
	virtual ~CNCFileListBoxSimple();

	void SetBackgroundColor( COLORREF clrBkgnd );
	void SetFontSize( int nCX, int nCY );
	void SetItemHeight( int nItemHeight );

	void UpdateFileList();

	void SelectAll();
	void UnselectAll();
	void MoveUp();
	void MoveDown();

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
public:
	virtual void MeasureItem(LPMEASUREITEMSTRUCT /*lpMeasureItemStruct*/);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg HBRUSH CtlColor(CDC* /*pDC*/, UINT /*nCtlColor*/);
	virtual void DrawItem(LPDRAWITEMSTRUCT /*lpDrawItemStruct*/);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
protected:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
};


