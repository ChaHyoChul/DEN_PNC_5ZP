#pragma once


// CSetupMultiOriginHolderInfoWnd

class CSetupMultiOriginHolderInfoWnd : public CWnd
{
	DECLARE_DYNAMIC(CSetupMultiOriginHolderInfoWnd)

	hcutil::CCanvasCE* pCanvasCE_;
	CString strFilepath_;

	void create_canvas();
	void delete_canvas();

public:
	CSetupMultiOriginHolderInfoWnd();
	virtual ~CSetupMultiOriginHolderInfoWnd();

	BOOL Create(CWnd* pParent, CRect rcWnd, TCHAR *pFilename);

protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
};


