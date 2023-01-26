#pragma once


// CImgButtonEx2Manual

class CImgButtonEx2Manual : public CImgButtonEx2
{
	DECLARE_DYNAMIC(CImgButtonEx2Manual)

	CFont hfnt_;

public:
	CImgButtonEx2Manual();
	virtual ~CImgButtonEx2Manual();

protected:
	virtual void after_create();
	virtual void update();

public:
	void SetButtonText(const CString strName);

protected:
	DECLARE_MESSAGE_MAP()
};


