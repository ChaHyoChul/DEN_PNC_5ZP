#include "StdAfx.h"
#include "UIToolPocketAutoTeaching5W.h"

pa::CUIToolPocketAutoTeaching5W::CUIToolPocketAutoTeaching5W(void)
{
}

pa::CUIToolPocketAutoTeaching5W::~CUIToolPocketAutoTeaching5W(void)
{
}

// Tool 개수 리턴 
int pa::CUIToolPocketAutoTeaching5W::GetToolNum()
{
	return 16;
}

// Tool Pocket에서 Tool의 위치 계산 
void pa::CUIToolPocketAutoTeaching5W::InitToolPocketLayout(CRect rcWnd)
{
	const int ROW_NUM = 8;
	const int COL_NUM = 2;
	const int nDiameter = 20;
	const int nSelectDiameter = 24;

	int nLeft = rcWnd.Width() / (COL_NUM + 1);
	int nTop  = rcWnd.Height() / (ROW_NUM + 1);

	int index = 0;

	for (int i = 1; i<=COL_NUM; i++)
	{
		for (int j = 1; j<=ROW_NUM; j++)
		{
			rcTool_[index].left	= (nLeft * i) - nDiameter;
			rcTool_[index].top	= (nTop * j) - nDiameter;
			rcTool_[index].right= (nLeft * i) + nDiameter;
			rcTool_[index].bottom= (nTop * j) + nDiameter;

			rcToolSel_[index] = rcTool_[index]; 
			rcToolSel_[index].left -= 3;
			rcToolSel_[index].top -= 3;
			rcToolSel_[index].right += 3;
			rcToolSel_[index].bottom += 3;

			rcErrMsg_[index].left	= rcTool_[index].right + 5;
			rcErrMsg_[index].top	= rcTool_[index].bottom - 30; //20;
			rcErrMsg_[index].right	= rcTool_[index].right + 55;
			rcErrMsg_[index].bottom	= rcTool_[index].bottom;

			index++;
		}
	}
}

// index 번째 툴 위치를 리턴 
CRect pa::CUIToolPocketAutoTeaching5W::GetToolPos(int index)
{
	return rcTool_[index];
}

// 
CRect pa::CUIToolPocketAutoTeaching5W::GetToolSelPos(int index)
{
	return rcToolSel_[index];
}

// index 번째 툴의 에러 메시지 위치 리턴 
CRect pa::CUIToolPocketAutoTeaching5W::GetToolErrorMegPos(int index)
{
	return rcErrMsg_[index];
}
