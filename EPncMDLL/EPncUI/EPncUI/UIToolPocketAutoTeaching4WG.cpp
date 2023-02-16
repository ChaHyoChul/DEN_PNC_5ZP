#include "StdAfx.h"
#include "UIToolPocketAutoTeaching4WG.h"

pa::CUIToolPocketAutoTeaching4WG::CUIToolPocketAutoTeaching4WG(void)
{
}

pa::CUIToolPocketAutoTeaching4WG::~CUIToolPocketAutoTeaching4WG(void)
{
}


// Tool 개수 리턴 
int pa::CUIToolPocketAutoTeaching4WG::GetToolNum(void)
{
	return 12;
}

// Tool Pocket에서 Tool의 위치 계산 
void pa::CUIToolPocketAutoTeaching4WG::InitToolPocketLayout(CRect rcWnd)
{
	const int HALF_DIAMETER = 18;
	int baseX = (int)(rcWnd.Width() / 4.0 + 0.5);
	int baseY = (int)(rcWnd.Height() / 6.0 + 0.5);
	int pitchX = baseX;
	int pitchY = baseY;
	int index = 0;

	for (int x = 0; x<3; x+=2)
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
			rcToolSel_[index].bottom += 3;

			rcErrMsg_[index].left	= rcTool_[index].right + 5;
			rcErrMsg_[index].top	= rcTool_[index].bottom - 30; //20;
			rcErrMsg_[index].right	= rcTool_[index].right + 55;
			rcErrMsg_[index].bottom	= rcTool_[index].bottom;

			index += 1;
		}
		index += 2;
	}

	// 중간 4개(7, 8, 9, 10)의 위치를 계산 한다 
	for (int i = 5; i<7; i++)
	{
		int x, y;
		// x축은 +/-5 위치의 중간 
		x = (int)((rcTool_[i-4].left + rcTool_[i+4].left) / 2.0 + 0.5) + HALF_DIAMETER;
		// y축은 +/-6 위치의 중간 
		y = (int)((rcTool_[i-4].top + rcTool_[i-3].top) / 2.0 + 0.5) + HALF_DIAMETER;

		rcTool_[i].left		= x - HALF_DIAMETER;
		rcTool_[i].top		= y - HALF_DIAMETER;
		rcTool_[i].right	= x + HALF_DIAMETER;
		rcTool_[i].bottom	= y + HALF_DIAMETER;

		rcToolSel_[index] = rcTool_[index]; 
		rcToolSel_[index].left -= 3;
		rcToolSel_[index].top -= 3;
		rcToolSel_[index].right += 3;
		rcToolSel_[index].bottom += 3;

		rcErrMsg_[index].left	= rcTool_[index].right + 5;
		rcErrMsg_[index].top	= rcTool_[index].bottom - 20;
		rcErrMsg_[index].right	= rcTool_[index].right + 55;
		rcErrMsg_[index].bottom	= rcTool_[index].bottom;
	}
}

// index 번째 툴 위치 리턴 
CRect pa::CUIToolPocketAutoTeaching4WG::GetToolPos(int index)
{
	return rcTool_[index];
}

CRect pa::CUIToolPocketAutoTeaching4WG::GetToolSelPos(int index)
{
	return rcToolSel_[index];
}

// index 번째 툴의 에러 메시지 위치 리턴 
CRect pa::CUIToolPocketAutoTeaching4WG::GetToolErrorMegPos(int index)
{
	return rcErrMsg_[index];
}

