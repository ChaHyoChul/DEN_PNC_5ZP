#pragma once


// CSplashDlgThread
#include "SplashDlg.h"

class CSplashDlgThread : public CWinThread
{
	DECLARE_DYNCREATE(CSplashDlgThread)

private:
	CSplashDlg* pDlg_;

public:
	void Show();
	void Hide();
	CSplashDlg* GetDlg();

protected:
public:
	CSplashDlgThread();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CSplashDlgThread();

public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();

protected:
	DECLARE_MESSAGE_MAP()

private:
	static CSplashDlgThread* PSPLASH_DLG_THREAD;
public:
	static CRITICAL_SECTION hCS;
	static CSplashDlgThread* GetInstance();
	static void DeleteInstance();
};


