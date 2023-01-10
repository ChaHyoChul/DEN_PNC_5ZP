#pragma once

/** 
 * Pmac 제어기의 공유메모리를 읽어 저장한다 
 * Memory Map File에 연결한다 
 */ 

namespace pa 
{
//////////////////////////////////////////////////////////////////////////

class CPAStatus
{
private:
	hcipc::CSharedMem	*pShMem_;						// 
	SPAStatus			*pPAStatus_;					// 공유 메모리를 참조 한다 
	BOOL				bUpdateFlag_;					// Reset 후 한번이라도 Update 했으면 TRUE

	hcipc::CSharedMem	*pShMemForThreadState_;			// 
	SThreadState		*pThreadState_;					//

	hcipc::CSharedMem		*pShMemForMultiOriginHolderInfo_;	//
	SMultiOriginHolderInfo	*pMultiOriginHolderInfo_;			//

	hcipc::CSharedMem	*pShMemForMultiOrigin_;			// Multi Origin 옵셋 데이터
	SMultiOriginData	*pMultiOriginData_;				// 

	hcipc::CSharedMem	*pShMemForAutoCalCoordinateOffsetParam_;
	SAutoCalCoordinateOffsetParam	*pAutoCalCoordinateOffsetParam_;

	hcipc::CSharedMem			*pShMemForAutoTeachMultiOrgParam_;
	SAutoTeachMultiOrgParam		*pAutoTeachMultiOrgParam_;

	hcipc::CSharedMem			*pShMemForCoordinateOffsetDataRange_;		// coordinate offset의 데이터 값 범위
	SCoordinateOffsetDataRange	*pCoordinateOffsetDataRange_;				//

	hcipc::CSharedMem			*pShMemForMeasureParamEtc_;					//
	SMeasureParamEtc			*pMeasureParamEtc_;							//

public:
	BOOL Initialize( CString& strErrMsg );
	void Destroy();

	//////////////////////////////////////////////////////////////////////////
	//
	void ResetUpdateFlag() { bUpdateFlag_ = FALSE; }
	BOOL GetUpdateFlag() { return bUpdateFlag_; }

	//////////////////////////////////////////////////////////////////////////
	//
// 	void SetNCFileInfo( int nNCFileIndex );									// ThreadState의 NCFileInfo에 index 번째 NCFile의 정보를 저장한다. File Open 상태로 만든다  
// 	void ResetNCFileInfo();													// ThreadState의 NCFileInfo에 정보를 지우고, File Close 상태로 만든다 
// 
// 	void SetNCFileState( pa::EN_NC_FILESTATE state, BOOL bSaveMem );		// 현재 열린 NC File에 대해서 작업.
// 	void SetNCFileFinish( TCHAR finish, BOOL bSaveMem );					// 열린 파일이 없을 경우, 에러
// 	void SetNCFileTotalLine( int nTotalLine, BOOL bSaveMem );				// 
// 	void SetNCFileMachiningLine( int nMachiningLine, BOOL bSaveMem );		//
// 	void SetNCFileStartTime( BOOL bSaveMem );								// 
// 	void SetNCFileWorkTime( DWORD sec, BOOL bSaveMem );						// 
// 
// 	pa::EN_NC_FILESTATE GetNCFileState();

	//////////////////////////////////////////////////////////////////////////
	//
	SPAStatus* GetPAStatus() { return pPAStatus_; }

	SThreadState* GetThreadState() { return pThreadState_; }				// 

	SMultiOriginHolderInfo* GetMultiOriginHolderInfo() { return pMultiOriginHolderInfo_; }

	SMultiOriginData* GetMultiOriginData() { return pMultiOriginData_; }	//

	SAutoCalCoordinateOffsetParam* GetAutoCalCoordinateOffsetParam() { return pAutoCalCoordinateOffsetParam_; }

	SAutoTeachMultiOrgParam* GetAutoTeachMultiOrgParam() { return pAutoTeachMultiOrgParam_; }

	SCoordinateOffsetDataRange* GetCoordinateOffsetDataRange() { return pCoordinateOffsetDataRange_; }

	SMeasureParamEtc* GetMeasureParamEtc() { return pMeasureParamEtc_; }

	// 	void UpdatePAStatus( char* pPAStatus );									// 제어기 상태를 업데이트 한다 

	EN_RUNMODE GetRunMode() { return pThreadState_->hRunMode; }			
	void SetRunMode( EN_RUNMODE hRunMode ) { 
#ifdef _USE_PMAC_
//#if _USE_PA_
		pThreadState_->hRunMode = hRunMode; 
#endif
	} 

	void IncRunningTime() {
		pThreadState_->dwRunningTime++;
	}

	void IncFirstHalfRunningTime() {
#ifdef _USE_PA_
		pThreadState_->dwFirstHalfRunningTime++;
#endif
	}

	void IncSecondHalfRunningTime() {
#ifdef _USE_PA_
		pThreadState_->dwSecondHalfRunningTime++;
#endif
	}

	DWORD GetRunningTime() { return pThreadState_->dwRunningTime; }

	//////////////////////////////////////////////////////////////////////////
	//
	void SetIpcCommandComplete( BOOL bComplete ) {
		pThreadState_->bIpcCmdComplete_ = bComplete;
	}
	//////////////////////////////////////////////////////////////////////////

	//////////////////////////////////////////////////////////////////////////
	// MultiOrigin Holder 기능 
	// 선택된 Index 번째 Holder의 데이터를 로딩한다 
	BOOL ReloadMultiOriginDataWithHolderIndex(int holderIndex, CString& strErrMsg, BOOL bCheckError);
	BOOL ReloadMultiOriginDataWithHolderNumber(int holderNumber, CString& strErrMsg, BOOL bCheckError);

public:
	CPAStatus(void);
	~CPAStatus(void);
};

//////////////////////////////////////////////////////////////////////////
}

