#pragma once


// CTouchSignalCheckBox

class CTouchSignalCheckBox : public CButton
{
	DECLARE_DYNAMIC(CTouchSignalCheckBox)

public:
	CTouchSignalCheckBox();
	virtual ~CTouchSignalCheckBox();

protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct);
	virtual void DrawItem(LPDRAWITEMSTRUCT /*lpDrawItemStruct*/);
};


