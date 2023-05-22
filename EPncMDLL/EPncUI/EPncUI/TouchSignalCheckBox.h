#pragma once


// CTouchSignalCheckBox

class CTouchSignalCheckBox : public CButton
{
	DECLARE_DYNAMIC(CTouchSignalCheckBox)

	COLORREF	clrBackgnd_;
	COLORREF	clrChecked_;
	COLORREF	clrUnchecked_;

	BOOL bChecked_;

public:
	CTouchSignalCheckBox();
	virtual ~CTouchSignalCheckBox();

	void SetColor(COLORREF clrBackgnd, COLORREF clrChecked, COLORREF clrUnchecked);
	void SetCheck(BOOL b) { bChecked_ = b; }
	BOOL GetCheck() { return bChecked_; }

protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct);
	virtual void DrawItem(LPDRAWITEMSTRUCT /*lpDrawItemStruct*/);
};


