#include "stdafx.h"
#include "Minidump.h"

LPTOP_LEVEL_EXCEPTION_FILTER MiniDump::m_prevFilter;

namespace {

MiniDump g_MiniDump;

}

MiniDump::MiniDump(void)
{
	m_prevFilter = SetUnhandledExceptionFilter(ExceptionHandler);
}

MiniDump::~MiniDump(void)
{
	SetUnhandledExceptionFilter(m_prevFilter);
}

LONG WINAPI MiniDump::ExceptionHandler(EXCEPTION_POINTERS* pep)
{
	CreateDump(pep);

	if (m_prevFilter)
		return m_prevFilter(pep);
	else
		return EXCEPTION_CONTINUE_SEARCH;
}

void MiniDump::CreateDump(EXCEPTION_POINTERS* pep)
{
	//////////////////////////////////////////////////////////////////////////
   // 2018. 09. 08
   SYSTEMTIME stm;
   GetLocalTime( &stm );
   CString strMiniDumpFilename;

   strMiniDumpFilename.Format( _T("MiniDump_LN2_%04d%02d%02d_%02d%02d%02d_%03d.dmp"), 
             stm.wYear, stm.wMonth, stm.wDay, 
             stm.wHour, stm.wMinute, stm.wSecond, 
             stm.wMilliseconds );
   //////////////////////////////////////////////////////////////////////////


	HANDLE hFile = CreateFile(strMiniDumpFilename, GENERIC_READ | GENERIC_WRITE, 0, 
		NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);

	if ((hFile == NULL) || (hFile == INVALID_HANDLE_VALUE))
	{
		_tprintf(_T("CreateFile failed. Error: %u \n"), GetLastError());
		return;
	}

	MINIDUMP_EXCEPTION_INFORMATION mdei;

	mdei.ThreadId			= GetCurrentThreadId();
	mdei.ExceptionPointers	= pep;
	mdei.ClientPointers		= FALSE;

	MINIDUMP_CALLBACK_INFORMATION mci;

	mci.CallbackRoutine		= (MINIDUMP_CALLBACK_ROUTINE)MyMiniDumpCallback;
	mci.CallbackParam		= 0;

	MINIDUMP_TYPE mdt		= (MINIDUMP_TYPE)(MiniDumpWithIndirectlyReferencedMemory | MiniDumpScanMemory);

	BOOL rv = MiniDumpWriteDump(GetCurrentProcess(), GetCurrentProcessId(),
		hFile, mdt, (pep != 0) ? &mdei : 0, 0, &mci);

	if (!rv)
		_tprintf(_T("MiniDumpWriteDump failed. Error: %u \n"), GetLastError());
	else
		_tprintf(_T("Minidump creted.\n"));

	CloseHandle(hFile);
}

BOOL CALLBACK MiniDump::MyMiniDumpCallback(
										PVOID			pParam,
										const PMINIDUMP_CALLBACK_INPUT	pInput,
										PMINIDUMP_CALLBACK_OUTPUT		pOutput)
{
	BOOL bRet = FALSE;

	if (pInput == 0)
	{
		return FALSE;
	}

	if (pOutput == 0)
	{
		return FALSE;
	}

	switch (pInput->CallbackType)
	{
	case IncludeModuleCallback:
		{
			bRet = TRUE;
		}
		break;

	case IncludeThreadCallback:
		{
			bRet = TRUE;
		}
		break;

	case ModuleCallback:
		{
			if (!(pOutput->ModuleWriteFlags & ModuleReferencedByMemory))
			{
				wprintf(L"Excluding module: %s \n", pInput->Module.FullPath);
				pOutput->ModuleWriteFlags &= (~ModuleWriteModule);
			}
			bRet = TRUE;
		}
		break;

	case ThreadCallback:
		{
			bRet = TRUE;
		}
		break;

	case ThreadExCallback:
		{
			bRet = TRUE;
		}
		break;

	case MemoryCallback:
		{
			bRet = FALSE;
		}
		break;

	case CancelCallback:
		break;
	}

	return bRet;
}