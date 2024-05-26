// stdafx.h : 자주 사용하지만 자주 변경되지는 않는
// 표준 시스템 포함 파일 및 프로젝트 관련 포함 파일이
// 들어 있는 포함 파일입니다.
//

#pragma once

#include "targetver.h"

#define WIN32_LEAN_AND_MEAN             // 거의 사용되지 않는 내용은 Windows 헤더에서 제외합니다.
#define _ATL_CSTRING_EXPLICIT_CONSTRUCTORS      // 일부 CString 생성자는 명시적으로 선언됩니다.

#ifndef VC_EXTRALEAN
#define VC_EXTRALEAN            // 거의 사용되지 않는 내용은 Windows 헤더에서 제외합니다.
#endif

#include <afx.h>
#include <afxwin.h>         // MFC 핵심 및 표준 구성 요소입니다.
#include <afxext.h>         // MFC 확장입니다.
#ifndef _AFX_NO_OLE_SUPPORT
#include <afxdtctl.h>           // Internet Explorer 4 공용 컨트롤에 대한 MFC 지원입니다.
#endif
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>                     // Windows 공용 컨트롤에 대한 MFC 지원입니다.
#endif // _AFX_NO_AFXCMN_SUPPORT

#include <iostream>
// Windows 헤더 파일:
#include <windows.h>


// TODO: 프로그램에 필요한 추가 헤더는 여기에서 참조합니다.

#include <vector>
#include <math.h>

#include "../Common/hcutil.h"
#include "../Common/IpcLib.h"
#include "Log.h"
#include "../Common/CEIniFile.h"
#include "../Common/EPACommonHeader.h"
#include "hcsock.h"

#include "hc3dutil.h"
#include "Comm232.h"
#include "ThreadMgr.h"
#include "barcode_comm.h"
#include "Transform.h"

#include "GCodeHelper.h"
#include "pa.h"
#include "PAAsyncComm.h"
#include "PAMotion.h"
#include "PAStatus.h"
#include "PAutoLoader.h"
#include "PConfig.h"
#include "PContinueRunInfo.h"
#include "PIpcServer.h"
#include "PNCFile.h"
#include "PNCFileMgr.h"
#include "PThread.h"
#include "PTool.h"
#include "ToolPocketAutoTeachingBase.h"
#include "ToolPocketAutoTeaching5Z.h"
#include "ToolPocketAutoTeaching5ZC1.h"
#include "ToolPocketAutoTeaching5ZC2.h"
#include "ToolPocketAutoTeaching5A.h"
#include "ToolPocketAutoTeaching4WG.h"
#include "ToolPocketAutoTeaching5W.h"
#include "ToolPocketAutoTeaching5ZP.h"

#include "EPncMDlg.h"
#include "EPncMDllApp.h"

#include "ErrorDlg.h"
#include "HomeDlg.h"
#include "AutoCalDlg.h"
#include "UserConfirmDlg.h"

#include "ScreenCapture.h"
#include "RemoteServer.h"

#include "ExtComm.h"

#pragma comment (lib, "Iphlpapi.lib")
