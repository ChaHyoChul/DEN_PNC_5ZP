#pragma once

#include "Comm232.h"
#include <afxsock.h>

#define MAXSIZE 256

class barcode_comm
{
public:
    
    int                 barcode_Data[5];
    int                 barcode_No;
    int                 port; 
    int                 BBOUDRATE;
    int                 stopbit;
    char                Separator[2];
    CComm232*           bcomm;
    CString             IpAddr;
    char                IpAddr_[MAXSIZE];
    CString             Response;
    int                 Port;
    char                buffer[128];
    CSocket bsocket;
    static const BYTE   SYN_CODE;
    bool                isTCP;
    char*		        recvData;

	bool bInitFail;

    barcode_comm(void);
    ~barcode_comm(void);

    ///////////////////////////// Serial
    bool Initialize(int port);
    bool Initialize(CString bport, CString Bboudrate, CString sbit, CString Sep);

    ///////////////////////////// IP
    bool Initialize(CString Ip, CString port);

    //////////////////////////// 공통
    int ReadBarcode(int* dBarcodeNo, CString* arrBarcode);
    CString ReadSingleBarcode(void);
    int ReadDigit();

    void BarcodeTriggerOnOff( bool isOn );
	BOOL InitFail();

private:
    bool connect(void);
    void disconnect(void);
    void Purge(void);
    int SEND( char* cmd, bool isTrigger );
    bool RECV(char*,int);
    bool DoCMD( CString strSend );      // 버퍼 내용 비우기 함수
	bool loadConfig(int& portno, int& baudrate );


};
