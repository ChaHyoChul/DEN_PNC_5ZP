#pragma once

namespace pa
{
	class CExtComm : public CGeneralThread 
	{
		CComm232 comm_;
		int portNo_;
		int baudRate_;
		unsigned char szRecvBuffer_[256];
		unsigned int nRecvBufferIndex_;
		unsigned char szSendBuffer_[256];
		unsigned int nSendBufferIndex_;

		BOOL loadParam(CString& strFilePath, CString& strErrMsg);
		BOOL openCommPort(CString& strErrMsg);
		void closeCommPort();

		void processCommand(unsigned char* pCommand);
		void processGSTA();
		void processGNCF();
		void processGPOS(unsigned char* pCommand);
		void processGDIO();

		int parsing(unsigned char* pCommand, int num_params, char params[][10]);

	public:
		CExtComm(void);
		~CExtComm(void);

		BOOL Initialize(DWORD dwCycleTime, CString strFilePath, CString& strErrMsg);
		void Destroy();


	public:
		virtual void Execute();
	};

}
