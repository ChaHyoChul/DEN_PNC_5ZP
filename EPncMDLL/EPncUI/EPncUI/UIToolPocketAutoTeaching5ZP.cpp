#include "StdAfx.h"
#include "UIToolPocketAutoTeaching5ZP.h"

pa::CUIToolPocketAutoTeaching5ZP::CUIToolPocketAutoTeaching5ZP(void)
{
}

pa::CUIToolPocketAutoTeaching5ZP::~CUIToolPocketAutoTeaching5ZP(void)
{
}

// Tool 개수 리턴 
int pa::CUIToolPocketAutoTeaching5ZP::GetToolNum(void)
{
	return 15;
}

// Tool Pocket에서 Tool의 위치 계산 
void pa::CUIToolPocketAutoTeaching5ZP::InitToolPocketLayout(CRect rcWnd)
{
	const int HALF_DIAMETER = 18;
	int baseX = (int)(rcWnd.Width() / 4.0 + 0.5);
	int baseY = (int)(rcWnd.Height() / 7.0 + 0.5);
	int pitchX = baseX;
	int pitchY = baseY;
	int index = 0;

	for (int x = 0; x<3; x++)
	{
		for (int y = 0; y<5; y++)
		{
			rcTool_[index].left		= baseX + (pitchX * x) - HALF_DIAMETER;
			rcTool_[index].top		= baseY + (pitchY * y) - HALF_DIAMETER;
			rcTool_[index].right	= baseX + (pitchX * x) + HALF_DIAMETER;
			rcTool_[index].bottom	= baseY + (pitchY * y) + HALF_DIAMETER;

			rcToolSel_[index] = rcTool_[index];
			rcToolSel_[index].left -= 3;
			rcToolSel_[index].top -= 3;
			rcToolSel_[index].right += 3;
			rcToolSel_[index].bottom+= 3;

			rcErrMsg_[index].left	= rcTool_[index].right + 1;
			rcErrMsg_[index].top	= rcTool_[index].bottom - 30; //20;
			rcErrMsg_[index].right	= rcTool_[index].right + 52; //55;
			rcErrMsg_[index].bottom = rcTool_[index].bottom;

			index += 1;
		}
	}
}

// index 번째 툴 위치 리턴 
CRect pa::CUIToolPocketAutoTeaching5ZP::GetToolPos(int index)
{
	return rcTool_[index];
}

CRect pa::CUIToolPocketAutoTeaching5ZP::GetToolSelPos(int index)
{
	return rcToolSel_[index];
}

// index 번째 툴의 에러 메시지 위치 리턴 
CRect pa::CUIToolPocketAutoTeaching5ZP::GetToolErrorMegPos(int index)
{
	return rcErrMsg_[index];
}

