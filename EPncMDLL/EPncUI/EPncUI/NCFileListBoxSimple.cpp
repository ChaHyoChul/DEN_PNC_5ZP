// NCFileListBoxSimple.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "NCFileListBoxSimple.h"


//////////////////////////////////////////////////////////////////////////
// CNCFileListBoxSimple
//////////////////////////////////////////////////////////////////////////

IMPLEMENT_DYNAMIC(CNCFileListBoxSimple, CListBox)

CNCFileListBoxSimple::CNCFileListBoxSimple()
{
	clrBkgnd_ = RGB( 128, 128, 128 );

	szFont_.SetSize( 16, 10 );
	nItemHeight_ = 24; 
}

CNCFileListBoxSimple::~CNCFileListBoxSimple()
{
}

void CNCFileListBoxSimple::SetBackgroundColor( COLORREF clrBkgnd )
{
	clrBkgnd_ = clrBkgnd;
}

void CNCFileListBoxSimple::SetFontSize( int nCX, int nCY )
{
	szFont_.SetSize( nCX, nCY );
}

void CNCFileListBoxSimple::SetItemHeight( int nItemHeight )
{
	nItemHeight_ = nItemHeight;
}

//////////////////////////////////////////////////////////////////////////

BEGIN_MESSAGE_MAP(CNCFileListBoxSimple, CListBox)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_CTLCOLOR_REFLECT()
	ON_WM_LBUTTONUP()
END_MESSAGE_MAP()

//////////////////////////////////////////////////////////////////////////
// CNCFileListBoxSimple 메시지 처리기입니다.
//////////////////////////////////////////////////////////////////////////

BOOL CNCFileListBoxSimple::PreCreateWindow(CREATESTRUCT& cs)
{
// 	cs.style |= WS_VSCROLL /*| WS_TABSTOP*/ | LBS_OWNERDRAWVARIABLE | LBS_NOINTEGRALHEIGHT | LBS_HASSTRINGS | LBS_NOTIFY;	
	cs.style |= WS_VSCROLL /*| WS_TABSTOP*/ | LBS_OWNERDRAWFIXED | LBS_NOINTEGRALHEIGHT | LBS_HASSTRINGS | LBS_NOTIFY;	

	return __super::PreCreateWindow(cs);
}

void CNCFileListBoxSimple::MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct)
{
	lpMeasureItemStruct->itemHeight = nItemHeight_;	// 폰트를 키우기 위해, Height 값도 키워야 한다 
}

int CNCFileListBoxSimple::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (__super::OnCreate(lpCreateStruct) == -1)
		return -1;

	// Font 
	hFont_.CreateFont( 
		szFont_.cy, szFont_.cx, 
		0, 0, FW_BOLD, //FW_NORMAL, 
		FALSE, FALSE, FALSE, 
		ANSI_CHARSET, 
		OUT_DEFAULT_PRECIS, 
		CLIP_DEFAULT_PRECIS, 
		DEFAULT_QUALITY, 
		DEFAULT_PITCH, _T("Courier New") ); //_T("MS Sans Serif") );
	SetFont( &hFont_, TRUE );

	// Background's brush 
	brhBkgnd_.CreateSolidBrush( clrBkgnd_ );

	//
	CRect rc;
	GetClientRect( &rc );
	nLineNumPerCtrl_ = (int)( (double)(rc.Height()) / (double)nItemHeight_ );

	return 0;
}

void CNCFileListBoxSimple::OnDestroy()
{
	hFont_.DeleteObject();
	brhBkgnd_.DeleteObject();

	__super::OnDestroy();
}

HBRUSH CNCFileListBoxSimple::CtlColor(CDC* /*pDC*/, UINT /*nCtlColor*/)
{
	return brhBkgnd_;
}

void CNCFileListBoxSimple::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
// 	static const int nCharPerLine	= 44;		// 라인당 문자개수 40개 
// 	static const int nCheckBoxWidth = 32;		// 앞 Check 박스 영역 크기 
// 	static const int nFileSizeWidth = 56;		// File 크기 출력 영역 크기 
// 	static const int nCharPerLine	= 40;		// 라인당 문자개수 40개 

	static const int nCharPerLine	= 42;		// 라인당 문자개수 40개 
	static const int nCheckBoxWidth = 42;		// 앞 Check 박스 영역 크기 
	static const int nFileSizeWidth = 56;		// File 크기 출력 영역 크기 

	CDC		hDC;
	pa::SNCFileInfo*	pInfo = (pa::SNCFileInfo*)lpDrawItemStruct->itemData;
	CRect	rcItem = lpDrawItemStruct->rcItem;
	int		nPrevMode;
	CRect	rcCheckBox;
	CRect	rcFilePath;
	CRect	rcFileSize;
	CRect	rcFileSelect;

	hDC.Attach( lpDrawItemStruct->hDC );
	nPrevMode = hDC.SetBkMode( TRANSPARENT );

	int nFilePathWidth = rcItem.Width() - nCheckBoxWidth - nFileSizeWidth;

	rcCheckBox = rcItem; rcCheckBox.right = nCheckBoxWidth;
	rcFilePath = rcItem; rcFilePath.left = nCheckBoxWidth+1; rcFilePath.right = rcFilePath.left + nFilePathWidth;
	rcFileSize = rcItem; rcFileSize.left = rcItem.Width() - nFileSizeWidth + 1;
	rcFileSelect = rcFilePath;

	//////////////////////////////////////////////////////////////////////////
	// Draw Grid
	hDC.FillSolidRect( rcItem, RGB(180, 180, 180) );
	hDC.Draw3dRect( &rcCheckBox, RGB(128, 128, 128), RGB(64, 64, 64) );			// check box 영역 
	hDC.FillSolidRect( &rcFilePath, pa::CLR_NC_FILESTATE[pInfo->state] );		//
	hDC.Draw3dRect( &rcFilePath, RGB(128, 128, 128), RGB(64, 64, 64) );			// filename 영역 
	hDC.Draw3dRect( &rcFileSize, RGB(128, 128, 128), RGB(64, 64, 64) );			// filesize 영역 

	//////////////////////////////////////////////////////////////////////////
	// Draw CheckBox
	if( pInfo->is_select != 0 ) {
		hDC.DrawFrameControl( &rcCheckBox, DFC_BUTTON, DFCS_BUTTONCHECK | DFCS_CHECKED );
	} else {
		hDC.DrawFrameControl( &rcCheckBox, DFC_BUTTON, DFCS_BUTTONCHECK );
	}

	//////////////////////////////////////////////////////////////////////////
	// Draw FilePath 
	CString strTempFilePath;
	strTempFilePath.Format( _T("%s"), pInfo->file_name );
	strTempFilePath.Insert( nCharPerLine, _T("\r\n") );

	if( pInfo->is_select_updown ) {
		rcFileSelect.DeflateRect( 2, 2, 2, 2 );
// 		hDC.Draw3dRect( &rcFileSelect, RGB(250, 100, 100), RGB(150, 32, 32) );
		hDC.Draw3dRect( &rcFileSelect, RGB(200, 200, 200), RGB(64, 64, 64) );
		rcFileSelect.DeflateRect( 1, 1, 1, 1 );
// 		hDC.Draw3dRect( &rcFileSelect, RGB(250, 100, 100), RGB(150, 32, 32) );
		hDC.Draw3dRect( &rcFileSelect, RGB(200, 200, 200), RGB(64, 64, 64) );
	}

	rcFilePath.DeflateRect( 6, 4 ,6, 4 );
	hDC.DrawText( strTempFilePath, &rcFilePath, DT_LEFT );

	//////////////////////////////////////////////////////////////////////////
	// Draw FileSize 
	CString strFileSize;

	if( pInfo->file_size == 0 ) {
		strFileSize.Format( _T("0.0\r\nbyte") );
	} else {
		if( pInfo->file_size > 1024 * 1024 ) {
			// MB
			strFileSize.Format( _T("%.1f\r\nMB"), (double)pInfo->file_size / ( 1024.0 * 1024.0 ) );
		} 
		else if( pInfo->file_size > 1024 ) {
			// KB
			strFileSize.Format( _T("%.1f\r\nKB"), (double)pInfo->file_size / ( 1024.0 ) );
		}
		else {
			// byte
			strFileSize.Format( _T("%d\r\nbyte"), pInfo->file_size );
		}
	}
	rcFileSize.DeflateRect( 4, 2, 4, 2 );
	hDC.DrawText( strFileSize, &rcFileSize, DT_CENTER );


	hDC.SetBkMode( nPrevMode );

	hDC.Detach();
}

// ~ 42| ~ |56~
void CNCFileListBoxSimple::OnLButtonUp(UINT nFlags, CPoint point)
{
	int		nCurSel = GetCurSel();

	if( nCurSel >= 0 ) 
	{
		CRect	rcCheck, rcFilePath, rcWnd;
		GetItemRect( nCurSel, rcCheck );
		rcFilePath = rcCheck;
		GetClientRect( &rcWnd );
		rcCheck.right = 45;
		rcFilePath.left = 50;
		rcFilePath.right-= 60;
	
		// checking 영역 
		if( rcCheck.PtInRect( point ) == TRUE ) 
		{
			int i = pa::PNCFileMgr->GetNCFileSelect( nCurSel );
			pa::PNCFileMgr->SetNCFileSelect( nCurSel, ( i == 0 ? 1 : 0 ), TRUE );
		}
		// filepath 영역 
		else if( rcFilePath.PtInRect( point ) == TRUE ) 
		{
			int i = pa::PNCFileMgr->GetNCFileSelectUpDown( nCurSel );
			pa::PNCFileMgr->SetNCFileSelectUpDown( nCurSel, ( i == 0 ? 1 : 0 ), TRUE );
		}
		
		//
		// 스크롤 영역 확인 
		int		scroll_pos	= GetScrollPos( 1 );
		CRect	rcScroll	= rcWnd;
		rcScroll.left	= rcScroll.right - 45;
		rcScroll.bottom	= rcWnd.Height() / 3;
		if( scroll_pos > 0 && rcScroll.PtInRect( point ) == TRUE ) {
			// Scroll Up
			SetTopIndex( scroll_pos - 1 );
		}

		rcScroll.top	= rcScroll.bottom * 2;
		rcScroll.bottom	= rcWnd.bottom;
		if( scroll_pos < GetCount() && rcScroll.PtInRect( point ) == TRUE ) {
			// Scroll Down
			SetTopIndex( scroll_pos + 1 );
		}
	}

	__super::OnLButtonUp(nFlags, point);
}

//////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////

void CNCFileListBoxSimple::UpdateFileList()
{
	int nCount = 0;

	// 리스트에서 모든 데이터 삭제 
	nCount = GetCount();
	for( int i = 0; i<nCount; i++ ) {
		DeleteString( 0 );
	}

	// 리스트에 NC File 데이터 추가 
	nCount = pa::PNCFileMgr->GetNumNCFile();
	for( int i = 0; i<nCount; i++ ) {
		pa::SNCFileInfo* pInfo = pa::PNCFileMgr->GetNCFileInfo( i );
		if( pInfo ) {
			int index = AddString(_T(""));
			SetItemDataPtr( index, pInfo );
		}
	}
}

void CNCFileListBoxSimple::SelectAll()
{
	int nCount = 0;

	nCount = GetCount();
	for( int i = 0; i<nCount; i++ ) 
	{
		pa::PNCFileMgr->SetNCFileSelect( i, 1, TRUE );
	}
}

void CNCFileListBoxSimple::UnselectAll()
{
	int nCount = 0;

	nCount = GetCount();
	for( int i = 0; i<nCount; i++ ) 
	{
		pa::PNCFileMgr->SetNCFileSelect( i, 0, TRUE );
	}
}

// 위에 있는 파일 부터 올린다. 못 올라가면 다음 파일도 올리지 않는다 
// 첫번째 파일이 선택되어 있으면 모두 올리지 못 한다 
// 첫번째 파일이 화면에서 안보이면, 리스트의 맨 위에 보이도록 조정한다 
void CNCFileListBoxSimple::MoveUp()
{
	int		nCount = 0;

	nCount = GetCount();
	for( int i = 0; i<nCount; i++ ) {
		pa::SNCFileInfo* pInfo = pa::PNCFileMgr->GetNCFileInfo( i );
		if( pInfo && pInfo->is_select_updown != 0 ) {
			if( i == 0 ) {
				break;
			}

			pa::PNCFileMgr->MoveUpWorkNCFileInfo( i, TRUE );	// NCFileMgr에서 변경 
															// 변경 후 Observer를 통해서 화면 갱신 함수를 호출한다 
															// NCFMObsvr_MoveUpNCFile()
			if( i-1 < GetTopIndex() ) {
				SetTopIndex( i-1 );
			}
		}
	}
}

// 아래 있는 파일부터 내린다. 못 내려가면 다음 파일도 내리지 못 한다 
// 마지막 파일이 선택되면 모두 내리지 못 한다 
void CNCFileListBoxSimple::MoveDown()
{
	int	nCount = 0;

	nCount = GetCount();
	for( int i = nCount-1; i>=0; i-- ) {
		pa::SNCFileInfo* pInfo = pa::PNCFileMgr->GetNCFileInfo( i );
		if( pInfo && pInfo->is_select_updown != 0 ) {
			if( i == nCount-1 ) {
				break;
			}
			
			pa::PNCFileMgr->MoveDownWorkNCFileInfo( i, TRUE );

			int topindex = GetTopIndex();
			if( (i+1) > topindex+nLineNumPerCtrl_ ) {
				SetTopIndex( (i+1)-nLineNumPerCtrl_ );
			}
		}
	}
}

//////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////

// 리스트 마지막에 새로 작업을 등록 
void CNCFileListBoxSimple::NCFMObsvr_AddNewNCFile()
{
	UpdateFileList();
}

// nIndex 번째 새로 작업을 등록 
void CNCFileListBoxSimple::NCFMObsvr_InsertNewNCFile( int nIndex )
{
	UpdateFileList();
}

// nIndex 번째 작업 데이터 삭제
void CNCFileListBoxSimple::NCFMObsvr_RemoveNCFile( int nIndex ) 
{
	UpdateFileList();
}

// nIndex 번째 작업 데이터 Up
// nIndex 번째 데이터와 nIndex-1 번째 데이터를 교환 
void CNCFileListBoxSimple::NCFMObsvr_MoveUpNCFile( int nIndex )
{
//	UpdateFileList();

	Invalidate( TRUE );
}

// nIndex 번째 작업 데이터 Down  
void CNCFileListBoxSimple::NCFMObsvr_MoveDownNCFile( int nIndex )
{
//	UpdateFileList();

	Invalidate( TRUE );
}

// nIndex 번째 작업 데이터 선택 됨 
void CNCFileListBoxSimple::NCFMObsvr_SetCurrentWorkIndex( int nIndex )
{
//	UpdateFileList();
	
	CRect rect;
	GetItemRect( nIndex, &rect );
	InvalidateRect( &rect );
}

// nIndex 번째 작업 데이터 정보를 Update 한다 
void CNCFileListBoxSimple::NCFMObsvr_UpdateNCFileInfo( int nIndex )
{
// 	UpdateFileList();

	CRect rect;
	GetItemRect( nIndex, &rect );
	InvalidateRect( &rect );
}

void CNCFileListBoxSimple::NCFMObsvr_UpdateNCFileList()
{
	UpdateFileList();
}

//////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////


