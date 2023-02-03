// SplashDlgThread.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "EPncUI.h"
#include "SplashDlgThread.h"

//////////////////////////////////////////////////////////////////////////

CSplashDlgThread* CSplashDlgThread::PSPLASH_DLG_THREAD = NULL;

CSplashDlgThread* CSplashDlgThread::GetInstance()
{
	if (PSPLASH_DLG_THREAD == NULL)
	{
		PSPLASH_DLG_THREAD = new CSplashDlgThread();
		PSPLASH_DLG_THREAD->CreateThread();
	}

	return PSPLASH_DLG_THREAD;
}

void CSplashDlgThread::DeleteInstance()
{
	if (PSPLASH_DLG_THREAD)
	{
		// PSPLASH_DLG_THREAD->PostThreadMessage(WM_QUIT, 0, 0);
		PSPLASH_DLG_THREAD->ExitInstance();
		delete PSPLASH_DLG_THREAD;
		PSPLASH_DLG_THREAD = NULL;
	}
}

//////////////////////////////////////////////////////////////////////////
// CSplashDlgThread

IMPLEMENT_DYNCREATE(CSplashDlgThread, CWinThread)

CSplashDlgThread::CSplashDlgThread()
{
	pDlg_ = NULL;
}

CSplashDlgThread::~CSplashDlgThread()
{
}

BOOL CSplashDlgThread::InitInstance()
{
	pDlg_ = new CSplashDlg();
	pDlg_->UpdateWindow();
	pDlg_->ShowWindow(SW_HIDE);

	return TRUE;
}

int CSplashDlgThread::ExitInstance()
{
	if (pDlg_)
	{
		pDlg_->DestroyWindow();
		delete pDlg_;
		pDlg_ = NULL;
	}

	return CWinThread::ExitInstance();
}

BEGIN_MESSAGE_MAP(CSplashDlgThread, CWinThread)
END_MESSAGE_MAP()


// CSplashDlgThread 메시지 처리기입니다.

void CSplashDlgThread::Show()
{
	if (pDlg_)
	{
		pDlg_->ShowWindow(SW_SHOW);
		pDlg_->SetTimer(1, 1, NULL);
	}
}

void CSplashDlgThread::Hide()
{
	if (pDlg_)
	{
		pDlg_->KillTimer(1);
		pDlg_->ShowWindow(SW_HIDE);
	}
}

CSplashDlg* CSplashDlgThread::GetDlg()
{
	return pDlg_;
}

