
#pragma once 

// #include <mmsystem.h>					//Using.. MultiMedia Timer 
// #pragma comment ( lib, "Winmm.lib" )

/*
#include <map>
using namespace std;
#pragma warning( disable:4786 )
*/

//////////////////////////////////////////////////////////////////////////
// CXXXThread 클래스가 상속받을 Base class
//////////////////////////////////////////////////////////////////////////
class IThread
{
public:
	enum DefThreadType
	{
		ThreadType_Continue,
		ThreadType_OneShot
	};
		
private:
	virtual void Execute( void ) = 0;

public:
	virtual bool Create( DWORD dwCycleTime, DefThreadType hThreadType, HWND hParentWnd=NULL, UINT nMsgNo=0 ) = 0;
	virtual void Destroy( void ) = 0;

	virtual bool InitializeExternal( void ) = 0;
	virtual bool DestroyExternal( void ) = 0;

	virtual void SetThreadType( DefThreadType hThreadType ) = 0;
	virtual void SetParentWnd( HWND hParentWnd ) = 0;
	virtual void SetMessageNo( UINT nMsgNo ) = 0;
	virtual void SetCycleTime( DWORD dwCycleTime ) = 0;

	virtual bool SetThreadPriority( int nPriority ) = 0;
	virtual bool SetThreadResume( void ) = 0; 
	virtual bool SetThreadSuspend( void ) = 0; 

	virtual bool Start( void ) = 0;
	virtual bool Stop( void ) = 0;

	virtual bool IsRunning( void ) = 0;

public:
	IThread( void ) {}
	virtual ~IThread( void ) {}
};


//////////////////////////////////////////////////////////////////////////
// 일반적인 Thread 객체의 Base 클래스. 
// CGeneralThread.에서 상속받아 가상함수 Execute()를 재정의 해서 사용해야 함.
//////////////////////////////////////////////////////////////////////////
class CGeneralThread : public IThread
{
	// Attribute
private:
	DWORD			dwCycleTime_;
	HANDLE			hThread_;
	HANDLE			evtRunning_;
	HANDLE			evtOneStep_;
	DefThreadType	hThreadType_;
	
//	HANDLE			evtStop_;

protected:
	HWND			hParentWnd_;
	UINT			nMsgNo_;
	bool			bIsRunning_;		// Thread가 동작중 이면 true, 그러지 않으면 false 
										// 상속 받는 class의 Execute() 함수에서 무한 Loop를 실행한다면,
										// 이 변수의 값이 false 일때, 무한 루프에서 강제로 빠져 나와야 한다.

public:
		// Implement 
private:
	unsigned int running( void );
	virtual void Execute( void ) = 0;
	
public:
	virtual bool Create( DWORD dwCycleTime, DefThreadType hThreadType, HWND hParentWnd=NULL, UINT nMsgNo=0 );
	virtual void Destroy( void );

	virtual bool InitializeExternal( void ) { return true; }
	virtual bool DestroyExternal( void ) { return true; }

	virtual void SetThreadType( DefThreadType hThreadType ); 
	virtual void SetParentWnd( HWND hParentWnd ) { hParentWnd_ = hParentWnd; }
	virtual void SetMessageNo( UINT nMsgNo ) { nMsgNo_ = nMsgNo; }
	virtual void SetCycleTime( DWORD dwCycleTime ); 

	virtual bool SetThreadPriority( int nPriority ) { if( hThread_ == NULL ) return false; ::SetThreadPriority( hThread_, nPriority ); return true; }
	virtual bool SetThreadResume( void ) { if( hThread_ == NULL ) return false; ::ResumeThread( hThread_ ); return true; };
	virtual bool SetThreadSuspend( void ) { if( hThread_ == NULL ) return false; ::SuspendThread( hThread_ ); return true; }

	virtual bool Start( void );
	virtual bool Stop( void );

	virtual bool IsRunning( void ) { return bIsRunning_; }


	// Constructor & Destructor
public:
	CGeneralThread( void );
	virtual ~CGeneralThread( void );
	// Static Member Function
// 	static unsigned int __stdcall threadProc( void* pParam )
// 	{
// 		CGeneralThread*		pThread = static_cast<CGeneralThread *>( pParam );
// 		return pThread->running();
// 	}
	static DWORD threadProc( LPVOID* pParam ) 
	{
		CGeneralThread* pThread = (CGeneralThread*)pParam;	//static_cast<CGeneralThread*>(pParam);
		return pThread->running();
	}
};


//////////////////////////////////////////////////////////////////////////
// MMTimer Thread를 만든다.
//////////////////////////////////////////////////////////////////////////
// class CMMTimerThread : public IThread
// {
// 	// Attribute
// private:
// 	DWORD			dwCycleTime_;
// 	DefThreadType	hThreadType_;
// 	HANDLE			hThread_;
// 	HANDLE			evtRunning_;
// 	MMRESULT		hMMTImer_;
// 
// protected:
// 	HWND			hParentWnd_;
// 	UINT			nMsgNo_;
// 	bool			bIsRunning_;
// 
// public:
// 
// 	// Implement 
// private:
// 	unsigned int running( void );
// 	virtual void Execute( void ) = 0;
// 
// public:
// 	virtual bool Create( DWORD dwCycleTime, DefThreadType hThreadType, HWND hParentWnd=NULL, UINT nMsgNo=0 );
// 	virtual void Destroy( void );
// 
// 	virtual bool InitializeExternal( void ) { return true; }
// 	virtual bool DestroyExternal( void ) { return true; }
// 
// 	virtual void SetThreadType( DefThreadType hThreadType );
// 	virtual void SetParentWnd( HWND hParentWnd ) { hParentWnd_ = hParentWnd; }
// 	virtual void SetMessageNo( UINT nMsgNo ) { nMsgNo_ = nMsgNo; }
// 	virtual void SetCycleTime( DWORD dwCycleTime );
// 
// 	// MultiMedia Timer에서는 아래 Thread 속성이 의미가 없음. 일반적이기 위해 만들어 놓았음.
// 	virtual bool SetThreadPriority( int nPriority ) { return true; }
// 	virtual bool SetThreadResume( void ) { return true; };
// 	virtual bool SetThreadSuspend( void ) { return true; }
// 
// 	virtual bool Start( void );
// 	virtual bool Stop( void );
// 
// 	virtual bool IsRunning( void ) { return bIsRunning_; }
// 
// 
// 	// Constructor & Destructor 
// public:
// 	CMMTimerThread( void );
// 	virtual ~CMMTimerThread( void );
// 
// 	// Static Member Function
// 	static unsigned int __stdcall threadProc( void* pParem )
// 	{
// 		CMMTimerThread*		pThread = static_cast<CMMTimerThread *>( pParem );
// 		return pThread->running();
// 	}
// };


//////////////////////////////////////////////////////////////////////////
// IThread Class에서 상속된 Thread 객체를 관리하기 위한 Manager Class 
//////////////////////////////////////////////////////////////////////////
/*
class CThreadMgr
{
	// Attribute
private:
	map< CString, IThread* >	hMap_;

public:

	// Implement 
private:

public:
	bool Initialize( void );

	void Destroy( void );

	// Thread를 Map에 등록한다.
	bool Add( const CString& strKey, IThread* pThread );
	// Thread를 Map에서 제거하고, 조건에 대해 Thread 객체를 제거한다.
	bool Remove( const CString& strKey, bool bDeleteThread );
	// strKey인 Thread 객체의 포인터를 리턴한다.
	IThread* Find( const CString& strKey );

public:
	CThreadMgr( void );
	virtual ~CThreadMgr( void );
};
*/
