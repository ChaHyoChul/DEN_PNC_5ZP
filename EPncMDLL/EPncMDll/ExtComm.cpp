#include "StdAfx.h"
#include "ExtComm.h"


pa::CExtComm::CExtComm(void)
{
	portNo_ = 1;
	baudRate_ = 9600;
}

pa::CExtComm::~CExtComm(void)
{
}

BOOL pa::CExtComm::Initialize(DWORD dwCycleTime, CString strFilePath, CString& strErrMsg)
{
	memset((void*)szRecvBuffer_, 0, 256);
	memset((void*)szSendBuffer_, 0, 256);
	nRecvBufferIndex_ = 0;

	// 파라메타 로딩 
	if (loadParam(strFilePath, strErrMsg) == FALSE) 
	{
		return FALSE;
	}
	// 컴포트 오픈 
	if (openCommPort(strErrMsg) == FALSE) 
	{
		return FALSE;
	}
	// Threa 
	if (Create(dwCycleTime, IThread::ThreadType_Continue, NULL, 0) == FALSE)
	{
		return FALSE;
	}

	return TRUE;
}

void pa::CExtComm::Destroy()
{
	closeCommPort();
}

BOOL pa::CExtComm::loadParam(CString& strFilePath, CString& strErrMsg)
{
	CCEIniFile iniFile;

	iniFile.Open(strFilePath);

	iniFile.GetValue(_T("ExtComm"), _T("PortNo"), (int*)&portNo_);
	iniFile.GetValue(_T("ExtComm"), _T("BaudRate"), (int*)&baudRate_);

	iniFile.Close();

	return TRUE;
}

BOOL pa::CExtComm::openCommPort(CString& strErrMsg)
{
	comm_.SetComPort(portNo_, baudRate_, 8, 0, 0);
	if (comm_.CreateCommInfo() == FALSE) 
	{
		strErrMsg.Format(_T("ExtComm. CreateCommInfo() Error"));
		return FALSE;
	}
	if (comm_.OpenComPort() == FALSE)
	{
		strErrMsg.Format(_T("ExtComm. OpenCommPort() Error"));
	}
	comm_.Purge();

	return TRUE;
}

void pa::CExtComm::closeCommPort()
{
	comm_.DestroyComm();
}

//////////////////////////////////////////////////////////////////////////

void pa::CExtComm::Execute()
{
	unsigned char szTemp[128];
	unsigned char szCommand[64];
	int len = 0;

	// 데이터 확인 
	len = comm_.ReadCommBlock((LPSTR)szTemp, 127);
	if (len <= 0) {
		return ;
	}

	// 데이터를 buffer에 복사 
	memcpy((void*)(szRecvBuffer_ + nRecvBufferIndex_), szTemp, len);
	nRecvBufferIndex_ += len;

	while (TRUE)
	{
		// 명령이 있는지 확인 
		unsigned char* pCommand = (unsigned char*)strstr((const char*)szRecvBuffer_, (const char*)"\r\n");
		if (pCommand == NULL) {
			break; 
		}

		// 명령 부분을 저장한다 
		int CommandLen = pCommand - szRecvBuffer_;
		if (CommandLen > 0)
		{
			memset((void*)szCommand, 0, 64);
			memcpy((void*)szCommand, szRecvBuffer_, CommandLen);
		}

		// RecvBuffer 정리 
		memcpy((void*)(szRecvBuffer_), (const char*)(pCommand + 2), (nRecvBufferIndex_ - (CommandLen - 2)));
		nRecvBufferIndex_ = nRecvBufferIndex_ - CommandLen - 2;
		memset((void*)(szRecvBuffer_ + nRecvBufferIndex_), 0, 256 - nRecvBufferIndex_);

		// Process...
		processCommand(szCommand);
	}
}

void pa::CExtComm::processCommand(unsigned char* pCommand)
{
	if (pCommand == NULL) return ;

	if (strncmp((const char*)pCommand, "GSTA", 4) == 0)
	{
		processGSTA();
	}
	else if (strncmp((const char*)pCommand, "GNCF", 4) == 0)
	{
		processGNCF();
	}
	else if (strncmp((const char*)pCommand, "GPOS", 4) == 0)
	{
		processGPOS(pCommand);
	}
	else if (strncmp((const char*)pCommand, "GDIO", 4) == 0)
	{
		processGDIO();
	}
	else 
	{
		sprintf_s((char*)szSendBuffer_, 255, "%s E01\r\n", pCommand);
		int len = strlen((const char*)szSendBuffer_);
		comm_.WriteCommBlock((LPSTR)szSendBuffer_, len);
	}
}

// GSTA 
void pa::CExtComm::processGSTA()
{
	EN_RUNMODE run_mode = pa::PPAStatus->GetRunMode();
	int total_ncfile_line = pa::PPAStatus->GetThreadState()->hNCFileInfo.total_lines;
	int curr_ncfile_line = pa::PPAStatus->GetThreadState()->nCurrentNCCodeStepNo;
	int error_type = 0;
	int error_code = 0;
	int len = 0;

	if (run_mode == EN_RUNMODE::RUNMODE_ERROR)
	{
		error_type = PPAStatus->GetThreadState()->nErrorType;
		error_code = PPAStatus->GetThreadState()->nErrorCode;
	}
	else 
	{
		error_type = 0;
		error_code = 0;
	}

	sprintf_s((char*)szSendBuffer_, 255, 
		"GSTA %d,%d,%d,%d,%d\r\n", 
		run_mode, 
		total_ncfile_line,
		curr_ncfile_line, 
		error_type, 
		error_code);

	len = strlen((const char*)szSendBuffer_);

	comm_.WriteCommBlock((LPSTR)szSendBuffer_, len);
}

// GNCF
void pa::CExtComm::processGNCF()
{
	int len = 0;
	char szNCFile[256];

	if (pa::PPAStatus->GetThreadState()->bIsOpenNCFile == TRUE)
	{
		memset((void*)szNCFile, 0, 256);
		hcutil::UNICODE_TO_ASCII(pa::PPAStatus->GetThreadState()->szOpenedNCFileName, szNCFile, 255);
		sprintf_s(
			(char*)szSendBuffer_, 
			255, 
			"GNCF %s\n\r", szNCFile);
	}
	else
	{
		sprintf_s((char*)szSendBuffer_, 255, "GNCF\r\n");
	}

	len = strlen((char*)szSendBuffer_);

	comm_.WriteCommBlock((LPSTR)szSendBuffer_, len);
}

// GPOS 
void pa::CExtComm::processGPOS(unsigned char* pCommand)
{
	int num_axis = pa::MODEL_INFO.GetNumAxis();
	int	coord_no = 53;
	double pos[10];
	unsigned char szTemp[32];
	int len = 0;

	char param[10][10];
	int num_param = parsing(pCommand, 10, param);

	if (num_param > 0)
	{
		coord_no = atoi(param[0]);
		sprintf_s((char*)szSendBuffer_, 255, "GPOS ");
		switch (coord_no)
		{
		case 53:
			for (int i = 0; i<num_axis; i++)
			{
				pos[i] = pa::PPAStatus->GetPAStatus()->fPosition[i];
				sprintf_s((char*)szTemp, 32, "%.3f,", pos[i]);
				strcat((char*)szSendBuffer_, (const char*)szTemp);
			}
			break; 
		case 54:
		case 55:
		case 56:
		case 57:
		case 58:
		case 59:
			for (int i = 0; i<num_axis; i++) {
				pos[i] = pa::PPAStatus->GetPAStatus()->fPosition[i] - PConfig->pConfig_->fCoordOffset[coord_no-53][i];
				sprintf_s((char*)szTemp, 32, "%.3f,", pos[i]);
				strcat((char*)szSendBuffer_, (const char*)szTemp);
			}
			break;
		default:
			sprintf_s((char*)szSendBuffer_, 255, "GPOS E02 ");
			break; 
		}
	}
	else 
	{
		sprintf_s((char*)szSendBuffer_, 255, "GPOS E02 ");	
	}

	// 마지막 줄 제거 
	len = strlen((char*)szSendBuffer_);
	szSendBuffer_[len-1] = 0;

	// 응답 데이터에 ETX 추가 
	strcat((char*)szSendBuffer_, (const char*)"\r\n");

	// 응답 데이터 전송 
	len = strlen((char*)szSendBuffer_);
	comm_.WriteCommBlock((LPSTR)szSendBuffer_, len);
}

void pa::CExtComm::processGDIO()
{
	unsigned char hex_i[5];
	unsigned char hex_o[5];

	pa::PPAStatus->GetPAStatus()->get_input_hex(hex_i);
	pa::PPAStatus->GetPAStatus()->get_output_hex(hex_o);

	sprintf_s((char*)szSendBuffer_, 255, 
		 "GDIO %02X%02X%02X%02X%02X,%02X%02X%02X%02X%02X\r\n", 
		 hex_i[4],hex_i[3],hex_i[2],hex_i[1],hex_i[0],
		 hex_o[4],hex_o[3],hex_o[2],hex_o[1],hex_o[0]);

	int len = strlen((char*)szSendBuffer_);
	comm_.WriteCommBlock((LPSTR)szSendBuffer_, len);
}

//////////////////////////////////////////////////////////////////////////

int pa::CExtComm::parsing(unsigned char* pCommand, int num_params, char params[][10])
{
	int		num = 0;
	char*	p = strstr((char*)pCommand, " ");	// 첫번재 space를 찾는다 
	int		len = 0; 

	if (p == NULL) {
		return num;
	}

	p += 1;
	len = strlen(p);

	int index = 0;
	for (int i = 0; i<len; i++) 
	{
		if (p[i] != ',') {
			params[num][index++] = p[i];
		}
		else {
			params[num][index++] = 0;
			num += 1;
			index = 0;
		}

		// p += 1;
	}

	num += 1;

	return num;
}

