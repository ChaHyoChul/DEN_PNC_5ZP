#pragma once
#include "UIToolPocketAutoTeachingBase.h"

namespace pa
{
	class CUIToolPocketAutoTeaching5W : public CUIToolPocketAutoTeachingBase
	{
	private:
		CRect rcTool_[24];
		CRect rcToolSel_[24];
		CRect rcErrMsg_[24];

	public:
		CUIToolPocketAutoTeaching5W(void);
		~CUIToolPocketAutoTeaching5W(void);

	public:
		virtual int GetToolNum(void);
		virtual void InitToolPocketLayout(CRect rcWnd);
		virtual CRect GetToolPos(int index);
		virtual CRect GetToolSelPos(int index);
		virtual CRect GetToolErrorMegPos(int index);
	};
}

