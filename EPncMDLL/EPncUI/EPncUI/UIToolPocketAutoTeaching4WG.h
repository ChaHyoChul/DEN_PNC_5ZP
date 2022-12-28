#pragma once
#include "UIToolPocketAutoTeachingBase.h"

namespace pa
{
	class CUIToolPocketAutoTeaching4WG : public CUIToolPocketAutoTeachingBase
	{
	private:
		CRect rcTool_[24];
		CRect rcToolSel_[24];
		CRect rcErrMsg_[24];

	public:
		CUIToolPocketAutoTeaching4WG(void);
		virtual ~CUIToolPocketAutoTeaching4WG(void);

	public:
		virtual int GetToolNum(void);					// Tool 개수 리턴 
		virtual void InitToolPocketLayout(CRect rcWnd);	// Tool Pocket에서 Tool의 위치 계산 
		virtual CRect GetToolPos(int index);			// index 번째 툴 위치 리턴 
		virtual CRect GetToolSelPos(int index);
		virtual CRect GetToolErrorMegPos(int index);	// index 번째 툴의 에러 메시지 위치 리턴 
	};
}
