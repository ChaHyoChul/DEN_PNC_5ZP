
// stdafx.cpp : 표준 포함 파일만 들어 있는 소스 파일입니다.
// EPncUI.pch는 미리 컴파일된 헤더가 됩니다.
// stdafx.obj에는 미리 컴파일된 형식 정보가 포함됩니다.

#include "stdafx.h"

namespace pa
{
    // 2017.06.21 
    // bychul2 
//  ACAutoLoader*            PAutoLoader = NULL;
    CPAutoLoader*   PAutoLoader = NULL;
    CPAStatus*      PPAStatus = NULL;
    CPNCFile*       PNCFile = NULL;
    CPNCFileMgr*    PNCFileMgr = NULL;
    CPTool*         PTool = NULL;
    CPSWConfig*     PSWConfig = NULL;
	CUIToolPocketAutoTeachingBase*	PUIToolPocketAutoTeaching = NULL;
}
