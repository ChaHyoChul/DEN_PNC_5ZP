#pragma once

#include <windows.h>
#include <tchar.h>
#include <dbghelp.h>
#include <stdio.h>
#include <crtdbg.h>

#pragma comment(lib, "dbghelp.lib")

class MiniDump
{
private:
	static LPTOP_LEVEL_EXCEPTION_FILTER m_prevFilter;

public:
	MiniDump(void);
	~MiniDump(void);

	static LONG WINAPI ExceptionHandler(EXCEPTION_POINTERS* pep);

	static void CreateDump(EXCEPTION_POINTERS* pep);

	static BOOL CALLBACK MyMiniDumpCallback(
		PVOID			pParam,
		const PMINIDUMP_CALLBACK_INPUT	pInput,
		PMINIDUMP_CALLBACK_OUTPUT		pOutput);
};

namespace {

extern MiniDump g_MiniDump;

}
