#include "StdAfx.h"
#include "UIToolPocketAutoTeaching5Z.h"

pa::CUIToolPocketAutoTeaching5Z::CUIToolPocketAutoTeaching5Z(void)
{
}

pa::CUIToolPocketAutoTeaching5Z::~CUIToolPocketAutoTeaching5Z(void)
{
}

int pa::CUIToolPocketAutoTeaching5Z::GetToolNum()
{
	return 8;
}

void pa::CUIToolPocketAutoTeaching5Z::InitToolPocketLayout(CRect rcWnd)
{
	const int ROW_NUM = 4;
	const int COL_NUM = 2;
	const int HALF_DIAMETER = 20;
	
	int baseX = (int)(rcWnd.Width() / (COL_NUM + 1));
	int baseY = (int)(rcWnd.Height() / (ROW_NUM + 1));
	int pitchX = baseX;
	int pitchY = baseY;
	int index = 0;

	for (int x = 0; x<COL_NUM; x++)
	{
		for (int y = 0; y<ROW_NUM; y++)
		{
			rcTool_[index].left		= baseX + (pitchX * x) - HALF_DIAMETER;
			rcTool_[index].top		= baseY + (pitchY * y) - HALF_DIAMETER;
			rcTool_[index].right	= baseX + (pitchX * x) + HALF_DIAMETER;
			rcTool_[index].bottom	= baseY + (pitchY * y) + HALF_DIAMETER;

			rcToolSel_[index] = rcTool_[index];
			rcToolSel_[index].left	-= 3;
			rcToolSel_[index].top	-= 3;
			rcToolSel_[index].right	+= 3;
			rcToolSel_[index].bottom+= 3;

			rcErrMsg_[index].left	= rcTool_[index].right + 5;
			rcErrMsg_[index].top	= rcTool_[index].bottom - 30; //20;
			rcErrMsg_[index].right	= rcTool_[index].right + 55;
			rcErrMsg_[index].bottom	= rcTool_[index].bottom;

			index++;
		}
	}
}

CRect pa::CUIToolPocketAutoTeaching5Z::GetToolPos(int index)
{
	return rcTool_[index];
}

CRect pa::CUIToolPocketAutoTeaching5Z::GetToolSelPos(int index)
{
	return rcToolSel_[index];
}

CRect pa::CUIToolPocketAutoTeaching5Z::GetToolErrorMegPos(int index)
{
	return rcErrMsg_[index];
}
