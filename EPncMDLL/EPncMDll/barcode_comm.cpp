#include "StdAfx.h"
#include "barcode_comm.h"
#include "Comm232.h"
#include <string>
//#include "SystemManagerConfig.h"
const BYTE barcode_comm::SYN_CODE = 0x16;
using namespace std; 

barcode_comm::barcode_comm(void)
{
    //delete bcomm;
    bcomm = NULL;
    isTCP = false;
    bsocket.m_hSocket = INVALID_SOCKET;
}

barcode_comm::~barcode_comm(void)
{
    if (bcomm != NULL)
    {
        bcomm->DestroyComm();
        bcomm->Purge();
        delete bcomm;
        bcomm = NULL;
    }
    if (bsocket.m_hSocket != INVALID_SOCKET)
    {
        disconnect();
    }
}

bool barcode_comm::loadConfig(int& portno, int& boudrate )
{
	TCHAR*		P_FILEPATH = INI_BARCODE_CONFIG_PATH;
	CCEIniFile	hIniFile;
	CString		strKeyName;

	// default 
	portno	= 3;
	boudrate= 115200;

	if( hcutil::IsExistFile( P_FILEPATH ) == FALSE )
	{
		// barcode config 파일이 없으면 리턴 
		return FALSE;
	}

	hIniFile.Open(P_FILEPATH);

	strKeyName.Format( _T("barcode") );
	hIniFile.GetValue( strKeyName, _T("PortNo"), (int*)&portno );
	hIniFile.GetValue( strKeyName, _T("BoudRate"), (int*)&boudrate );

	hIniFile.Close();

	return TRUE;
}

bool barcode_comm::Initialize(int port)
{
    bool rtn = true;
	bInitFail = false;
    bcomm = new CComm232;
	sprintf_s(Separator,sizeof(Separator),"\r");
	 
	// default
	port = 3;
	BBOUDRATE = 115200;
   
	loadConfig( port, BBOUDRATE );
	
	bcomm->SetComPort( port, BBOUDRATE, 8, 0, 0 );

    if(!bcomm->CreateCommInfo())
    {
        rtn = false;
		bInitFail = true;
		//throw pa::CPException( pa::ERR_PNC, pa::PNC_ERR_IOBOARD_NOT_CONNECT, _T("") );
    }
    if(!bcomm->OpenComPort())
    {
        rtn = false;
		bInitFail = true;
		//throw pa::CPException( pa::ERR_PNC, pa::PNC_ERR_IOBOARD_NOT_CONNECT, _T("") );
    }   
    bcomm->Purge();
    if( !rtn ) {
        if (bcomm != NULL)
        {
            bcomm->DestroyComm();
            bcomm->Purge();
            delete bcomm;
            bcomm = NULL;
        }
    }
    return rtn;
}

bool barcode_comm::Initialize(CString bport, CString Bboudrate, CString sbit, CString Sep)
{
    bool rtn = true;
    bcomm = new CComm232;
    port = _wtoi(bport);
    BBOUDRATE = _wtoi(Bboudrate);
    stopbit = _wtoi(sbit);
    //Separator=(LPSTR)(LPCTSTR)Sep;
    //Separator=CT2CA(Sep.operator LPCWSTR());
    //WideCharToMultiByte(CP_ACP,0,Sep,-1,Separator,Sep.GetLength()+1,NULL,NULL);
    int sepint = _wtoi(Sep);

    Separator[0] = (char)sepint;
    Separator[1] = NULL;

    bcomm->SetComPort(port, BBOUDRATE, 8, stopbit,0);
    if(!bcomm->CreateCommInfo())
    {
        rtn = false;
    }
    if(!bcomm->OpenComPort())
    {
        rtn = false;
    }
    bcomm->Purge();

    if( !rtn ) {
        if (bcomm != NULL)
        {
            bcomm->DestroyComm();
            bcomm->Purge();
            delete bcomm;
            bcomm = NULL;
        }
    }

    return rtn;
}

bool barcode_comm::Initialize(CString Ip, CString port)
{
    bool rtn;
    IpAddr = Ip;
    memcpy( (void*)IpAddr_, Ip, sizeof(Ip) );
    Port = _wtoi(port);
    isTCP = true;
    if( !connect() ) {
        //throw CMtException(CMtException::Barcode,"Barcode Connection Fail");
        disconnect();
        isTCP = false;
        rtn = false;
    } else {
        rtn = true;
    }
    return rtn;
}

bool barcode_comm::connect(void)
{
    bsocket.m_hSocket = socket(AF_INET,SOCK_STREAM,0);
    if( bsocket.m_hSocket == INVALID_SOCKET )
    {
        // throw CMtException(CMtException::PRC,"Barcode Socket Creation Fails");
    }

    fd_set fdset;
    FD_ZERO( &fdset );
    FD_SET( bsocket.m_hSocket, &fdset );
    //  timeval timeOut;
    //  timeOut.tv_sec = 3;
    //  timeOut.tv_usec = 0;
    //  int ret = Prc_sock.Connect(IpAddr, Port);

    timeval timeOut;
    timeOut.tv_sec = 1;
    timeOut.tv_usec = 0;

    SOCKADDR_IN address;
    address.sin_family = AF_INET;
    address.sin_port = htons(Port);

    char* ip;
    int len = IpAddr.GetLength()+1;
    ip = new char[len];
    //strcpy_s(ip, len, (CStringA)IpAddr);
    WideCharToMultiByte(CP_ACP,0,IpAddr,-1,ip,len,NULL,NULL);
    address.sin_addr.s_addr = inet_addr( ip );

    int ret = ::connect(bsocket.m_hSocket,(SOCKADDR*)&address,sizeof(address));

    if(ret == SOCKET_ERROR && WSAGetLastError() != WSAEWOULDBLOCK)
    {
        delete [] ip;
        return false;
    }
    // 여기서 3초간 블럭
    if(select(0, NULL, &fdset, NULL, &timeOut) == SOCKET_ERROR)
    {
        delete [] ip;
        return false;
    }
    // 3초 후에 블럭이 플렸다면 현재 소켓이 열려 있는지 확인
    if ( !FD_ISSET(bsocket.m_hSocket, &fdset ) )
    {
        /// 3초만에 안열린 것이고
        shutdown(bsocket.m_hSocket,3);
        closesocket(bsocket.m_hSocket);
        bsocket.m_hSocket = INVALID_SOCKET;
        //throw CMtException(CMtException::PRC,"PRC Socket Connect Fail");
        delete [] ip;
        return false;

    }
    ::setsockopt(bsocket.m_hSocket,SOL_SOCKET,SO_RCVTIMEO,(char *)&timeOut,sizeof(struct timeval));
    delete [] ip;
    sprintf_s(Separator,sizeof(Separator),"\r");
    return true;
}

void barcode_comm::disconnect(void)
{
    if( isTCP ) {
        shutdown(bsocket.m_hSocket,3);
        closesocket( bsocket.m_hSocket );
        bsocket.m_hSocket = INVALID_SOCKET;
    } else {
        if (bcomm != NULL)
        {
            bcomm->DestroyComm();
            bcomm->Purge();
            delete bcomm;
            bcomm = NULL;
        }
    }
}

int barcode_comm::ReadBarcode(int* dBarcodeNo, CString* arrBarcode)
{

    char receiveBuffer[MAXSIZE];
    CString strReceive, temp;
    int sepIndex = 0, i=0;
    barcode_No = 0;
    ZeroMemory(receiveBuffer,sizeof(receiveBuffer));

    strReceive = receiveBuffer;

    if(!RECV((LPSTR)receiveBuffer,sizeof(receiveBuffer)))
    {
        *dBarcodeNo = barcode_No;
        *arrBarcode = "";
        return barcode_No;
    }
    int len = strlen(receiveBuffer);

    if (len > 0)
    {
        char *ptr;
        char *context;
        string tmp;
        ptr  = strtok_s(receiveBuffer,Separator,&context);
        tmp = ptr;
        while(ptr != NULL)
        {
            ptr = strtok_s(NULL, Separator,&context);
            if(ptr !=NULL)
            {
                if (strstr(tmp.data(),ptr)==NULL)
                {           
                    arrBarcode[barcode_No++] = tmp.c_str();
                    tmp = ptr;
                }
                else
                {
                    tmp = ptr;
                }
            }
            else
            {
                arrBarcode[barcode_No++] = tmp.c_str();
            }
        }
        *dBarcodeNo = barcode_No;
    }
    return barcode_No;
}

CString barcode_comm::ReadSingleBarcode() {
    int tempFeed;
    CString rtnBarcode;

    tempFeed = ReadBarcode( &tempFeed, &rtnBarcode );
    if (tempFeed != -1) {
        return rtnBarcode;
    } else {
        // TODO: Should I throw?
        return CString("FAILED");
    }
};

int barcode_comm::ReadDigit(void)
{
    char receiveBuffer[MAXSIZE];

    ZeroMemory(receiveBuffer,sizeof(receiveBuffer));

    if(!RECV((LPSTR)receiveBuffer,sizeof(receiveBuffer)))
    {
        return -1;
    }
    int len = strlen(receiveBuffer);

    if (len > 0)
    {
        return atoi(receiveBuffer);
    } else {
        return -1;
    }
}

void barcode_comm::Purge(void)
{
    if( isTCP ) {
        if (bsocket.m_hSocket != INVALID_SOCKET)
        {
            RECV(buffer,sizeof(buffer));
        }

    } else {
        if (bcomm != NULL)
        {
            bcomm->Purge();
        }
    }       
}

int barcode_comm::SEND( char* cmd, bool isTrigger )
{
    char szTemp[128];
    char szSend[128];
    memset( (void*)szTemp, 0, sizeof(char)*128 );
    memset( (void*)szSend, 0, sizeof(char)*128 );
    if( isTrigger ) {
        sprintf_s( szSend,128, "%c%s%s", SYN_CODE, cmd, "\r" ); 
    } else {
        sprintf_s( szSend,128, "%c%s%s%s%s", SYN_CODE, "M", "\r", cmd, "." );   
    }

    int len = strlen( szSend );

    if (isTCP)
    {
        return ::send(bsocket.m_hSocket,szSend, strlen(szSend),0);
    } 
    else
    {
		if (bcomm == NULL) {
			// exception 
			throw pa::CPException(pa::ERR_PNC, pa::PCN_ERR_BARCODE_NOT_INIT, _T("Barcode is not initialized"));
		}
        return bcomm->WriteCommBlock( szSend, 11 );
    }
}

bool barcode_comm::RECV(char* buffer, int leng)
{
    if( isTCP ) {
        bool    bRet = true;
        char    sztemp[MAXSIZE];
        int     idxtemp = 0;
        DWORD   dwTime = GetTickCount();

        memset( (void*)buffer, 0, sizeof(char)*leng );

        Sleep(10);

        while( true ) {
            memset( (void*)sztemp, 0, sizeof(char)*MAXSIZE );
            int leng = ::recv( bsocket.m_hSocket, sztemp, MAXSIZE, 0 );
            if( leng > 0 ) {
                memcpy( (void*)(buffer+idxtemp), (const void*)sztemp, leng );
                recvData = sztemp;
                idxtemp += leng;
                if (leng < MAXSIZE && buffer[idxtemp-1] == '\r')
                {
                    break;
                }
            }
            else
            {
                if( (GetTickCount() - dwTime) > 3000 ) {
                    bRet = false;
                    break;
                }
            }
            Sleep( 0 );
        }
        return bRet;
    } 
	else 
	{
		if (bcomm == NULL) {
			// exception 
			throw pa::CPException(pa::ERR_PNC, pa::PCN_ERR_BARCODE_NOT_INIT, _T("Barcode is not initialized"));
		}

		char    sztemp[MAXSIZE];
        int     index = 0;
        DWORD   dwTime = GetTickCount();
        bool    bRet = true;
        //int len = 0;
        int sindex = 0;
        ZeroMemory(buffer, leng);
        Sleep(10);
        while( true ) {
            ZeroMemory(sztemp, MAXSIZE);
            leng = bcomm->ReadCommBlock((LPSTR)sztemp, MAXSIZE);    //(Prc_sock.m_hSocket, sztemp, 128);
            //          while(*(sztemp+sindex) != SYN_CODE && sindex < len)
            //          {
            //              sindex++;
            //          }           
            //          if( sindex > 5 ) {
            //              recvData = sztemp;
            //              break;
            //          }           
            //          if( (GetTickCount()-dwTime) > 3000 ) {
            //              bRet = false;
            //              break;
            //          } 
            if( leng > 0 ) {
                memcpy( (void*)(buffer+sindex), (const void*)sztemp, leng );
                recvData = sztemp;
                sindex += leng;
                if (leng < MAXSIZE && buffer[sindex-1] == 10)
                {
                    break;
                }
            }
            else
            {
                if( (GetTickCount() - dwTime) > 3000 ) {
                    bRet = false;
                    break;
                }
            }
            Sleep(0);
        }
        return bRet;
    }
}

bool barcode_comm::DoCMD( CString strSend )
{
    //char szAscii[MAXSIZE];
    char receiveBuffer[MAXSIZE]="";
    char szSend[128];
    char data[5];

    memset( (void*)szSend, 0, sizeof(char)*128 );
    memset((void*)data,0,sizeof(char)*5);
    sprintf_s( szSend, 128, "%s", (CStringA)strSend );
    SEND(szSend, false);

    bool rtn = RECV(receiveBuffer,MAXSIZE);

    if (!rtn)
    {
        //bcomm->Purge();
        disconnect();
        connect();
        SEND(szSend, false);
        rtn = RECV(receiveBuffer,sizeof(receiveBuffer));
        if(!rtn){
            return false;
        }
    }
    return true;
}

void barcode_comm::BarcodeTriggerOnOff( bool isOn )
{
    CString strCMD;
    char szSend[8];

    memset( (void*)szSend, 0, sizeof(char)*8 );
    if( isOn ) {
        strCMD = _T("T");
        sprintf_s( szSend, 8, "%s", (CStringA)strCMD );         
    } else {
        strCMD = _T("U");
        sprintf_s( szSend, 8, "%s", (CStringA)strCMD );     
    }

    SEND( szSend, true );
}

BOOL barcode_comm::InitFail()
{
	return bInitFail;
}