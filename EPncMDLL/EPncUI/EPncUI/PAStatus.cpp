#include "StdAfx.h"
#include "PAStatus.h"

pa::CPAStatus::CPAStatus(void)
{
	pShMem_		= NULL;
	pPAStatus_	= NULL;
	bUpdateFlag_= FALSE;
}

pa::CPAStatus::~CPAStatus(void)
{
	Destroy();
}

BOOL pa::CPAStatus::Initialize( CString& strErrMsg )
{
	//////////////////////////////////////////////////////////////////////////
	pShMem_ = new hcipc::CSharedMem();
	if( pShMem_ == NULL ) {
		strErrMsg.Format( _T("memory alloc error for pa::CPState::pShMem_ object") );
		return FALSE;
	}

	pPAStatus_ = (SPAStatus *)pShMem_->Create( NULL, PMAC_STATE_OBJECT_NAME, sizeof(SPAStatus), FALSE, 0 );
	if( pPAStatus_ == NULL ) {
		strErrMsg.Format( _T("create shared memory error for pa::CPState::pState_ object") );
		return FALSE;
	}

	pShMem_->MemSet( 0 );

	//////////////////////////////////////////////////////////////////////////
	pShMemForThreadState_ = new hcipc::CSharedMem();
	if( pShMemForThreadState_ == NULL ) {
		strErrMsg.Format( _T("memory alloc error for pmac::CPThreadStateImpl::pShMemForThreadState_ object") );
		return FALSE;
	}
	pThreadState_ = (SThreadState *)pShMemForThreadState_->Create( NULL, PTHREADSTATE_OBJECT_NAME, sizeof(SThreadState), FALSE, 0 );
	if( pThreadState_ == NULL ) {
		strErrMsg.Format( _T("create shared memory error for pa::CPThreadStateImpl::pShMemForThreadState_ object") );
		return FALSE;
	}

	//////////////////////////////////////////////////////////////////////////
	// 1. Multi Origin Holder 기능 추가 
	pShMemForMultiOriginHolderInfo_ = new hcipc::CSharedMem();
	if (pShMemForMultiOriginHolderInfo_ == NULL) {
		strErrMsg.Format( _T("memory alloc error for pa::SMultiOriginHolderInfo object") );
		return FALSE;
	}
	pMultiOriginHolderInfo_ = (SMultiOriginHolderInfo *)pShMemForMultiOriginHolderInfo_->Create(NULL, MULTIORG_HOLDERINFO_OBJECT_NAME, sizeof(SMultiOriginHolderInfo), FALSE, 0);
	if (pMultiOriginHolderInfo_ == NULL) {
		strErrMsg.Format( _T("create shared memory error for pa::SMultiOriginHolderInfo object") );
		return FALSE;
	}
	if (pMultiOriginHolderInfo_->Load(INI_MULTI_ORIGIN_HOLDERINFO_PATH, strErrMsg) == FALSE)
	{
		strErrMsg.Format(_T("load MultiOriginHolderInfo data from file"));
		return FALSE;
	}

	//////////////////////////////////////////////////////////////////////////
	// 1. Multi Origin Data
	CString strMultiOriginFilePath = CONFIG_FILEPATH + CString(_T("\\MultiOriginData.ini"));
	pShMemForMultiOrigin_ = new hcipc::CSharedMem();
	if( pShMemForMultiOrigin_ == NULL ) {
		strErrMsg.Format( _T("memory alloc error for pa::SMultiOriginData object") );
		return FALSE;
	}
	pMultiOriginData_ = (SMultiOriginData *)pShMemForMultiOrigin_->Create( NULL, MULTIORIGIN_OBJECT_NAME, sizeof(SMultiOriginData), FALSE, 0 );
	if( pMultiOriginData_ == NULL ) {
		strErrMsg.Format( _T("create shared memory error for pa::SMultiOriginData object") );
		return FALSE;
	}
// 	int holderNumber = pMultiOriginHolderInfo_->GetSelectedHolderNumber();
// 	pMultiOriginData_->Load(INI_MULTI_ORIGIN_CONFIG_PATH, strErrMsg, FALSE, holderNumber);
	//

	//////////////////////////////////////////////////////////////////////////
	// 2. Auto Cal. CoordinateOffsetParam
	pShMemForAutoCalCoordinateOffsetParam_ = new hcipc::CSharedMem();
	if( pShMemForAutoCalCoordinateOffsetParam_ == NULL ) {
		strErrMsg.Format( _T("memory alloc error for pa::SAutoCalParamForCoordOffset") );
		return FALSE;
	}
	pAutoCalCoordinateOffsetParam_ = (SAutoCalCoordinateOffsetParam *)pShMemForAutoCalCoordinateOffsetParam_->Create( NULL, AUTOCAL_PARAM_OBEJCT_NAME, sizeof(SAutoCalCoordinateOffsetParam), FALSE, 0 );
	if( pAutoCalCoordinateOffsetParam_ == NULL ) {
		strErrMsg.Format( _T("create shared memory error for pa::SAutoCalParamForCoordOffset") );
		return FALSE;
	}

	//////////////////////////////////////////////////////////////////////////
	// 3. Auto Teaching Multi Origin
	pShMemForAutoTeachMultiOrgParam_ = new hcipc::CSharedMem();
	if( pShMemForAutoTeachMultiOrgParam_ == NULL ) {
		strErrMsg.Format( _T("memory alloc error for pa::SAutoTeachMultiOrgParam") );
		return FALSE;
	}
	pAutoTeachMultiOrgParam_ = (SAutoTeachMultiOrgParam *)pShMemForAutoTeachMultiOrgParam_->Create( NULL,  AUTOTEACH_MULTIORG_PARAM_OBJECT_NAME, sizeof(SAutoTeachMultiOrgParam), FALSE, 0 );
	if( pAutoTeachMultiOrgParam_ == NULL ) {
		strErrMsg.Format( _T("create shared memory error for pmac::SAutoTeachMultiOrgParam") );
		return FALSE;
	}

	pMultiOriginHolderInfo_->SetRefMultiOriginData(pMultiOriginData_);
	pMultiOriginHolderInfo_->SetRefAutoTeachMultiOrgParam(pAutoTeachMultiOrgParam_);
	pMultiOriginHolderInfo_->LoadSelectedHolderData(strErrMsg);

	//////////////////////////////////////////////////////////////////////////
	// 6. Coordinate Offset Data Range 
	pShMemForCoordinateOffsetDataRange_ = new hcipc::CSharedMem();
	if( pShMemForCoordinateOffsetDataRange_ == NULL ) {
		strErrMsg.Format( _T("memory alloc error for pa::SCoordinateOffsetDataRange") );
		return FALSE;
	}
	pCoordinateOffsetDataRange_ = 
		(SCoordinateOffsetDataRange*)pShMemForCoordinateOffsetDataRange_->
		Create( NULL, COORDINATE_OFFSET_DATA_RANGE, sizeof(SCoordinateOffsetDataRange), FALSE, 0 );
	if( pCoordinateOffsetDataRange_ == NULL ) {
		strErrMsg.Format( _T("create shared memory error for pa::SCoordinateOffsetDataRange") );
		return FALSE;
	}
	pCoordinateOffsetDataRange_->Load( INI_COORDINATE_OFFSET_DATA_RANGE_PATH, strErrMsg );

	//////////////////////////////////////////////////////////////////////////
	// 7. Measure Param ETC.
	pShMemForMeasureParamEtc_ = new hcipc::CSharedMem();
	if( pShMemForMeasureParamEtc_ == NULL ) {
		strErrMsg.Format( _T("memory alloc error for pa::SMeasureParamEtc") );
		return FALSE;
	}
	pMeasureParamEtc_ = (SMeasureParamEtc *)pShMemForMeasureParamEtc_->
		Create( NULL, MEASRE_PARAM_ETC, sizeof(SMeasureParamEtc), FALSE, 0 );
	if( pMeasureParamEtc_ == NULL ) {
		strErrMsg.Format( _T("create shared memory error for pa::SMeasureParamEtc") );
		return FALSE;
	}
	pMeasureParamEtc_->Load( INI_MEASURE_PARAM_ETC_PATH, strErrMsg );

	//////////////////////////////////////////////////////////////////////////
	pThreadState_->bIpcCmdComplete_		= TRUE;
	pThreadState_->bIsDemoMode_			= FALSE;
	pThreadState_->bIsClientConnected_	= FALSE;
	pThreadState_->bRemoteLock_			= FALSE;

	pThreadState_->bHideErrorMsgDialog_	= FALSE;
	pThreadState_->bShowSetupToolDlg_	= FALSE;

	pThreadState_->bRemoteAutoUpdate_	= TRUE; //FALSE;
	pThreadState_->bSendRegistered_NCFileList_	= FALSE;
	pThreadState_->bSendSDMemory_NCFileList_	= FALSE;
	
	memset((void*)(pThreadState_->szUIProgVersion), 0, sizeof(TCHAR)*128);
	
	return TRUE;
}

void pa::CPAStatus::Destroy()
{
	if( pShMem_ ) {
		pShMem_->Destroy();
		delete pShMem_;
		pShMem_ = NULL;
		pPAStatus_ = NULL;
	}

	if( pShMemForThreadState_ ) {
		pShMemForThreadState_->Destroy();
		delete pShMemForThreadState_;
		pShMemForThreadState_ = NULL;
		pThreadState_ = NULL;
	}

	if (pShMemForMultiOriginHolderInfo_) {
		pShMemForMultiOriginHolderInfo_->Destroy();
		delete pShMemForMultiOriginHolderInfo_;
		pShMemForMultiOriginHolderInfo_ = NULL;
		pMultiOriginHolderInfo_ = NULL;
	}

	if( pShMemForMultiOrigin_ ) {
		pShMemForMultiOrigin_->Destroy();
		delete pShMemForMultiOrigin_;
		pShMemForMultiOrigin_ = NULL;
		pMultiOriginData_ = NULL;
	}

	if( pShMemForAutoCalCoordinateOffsetParam_ ) {
		pShMemForAutoCalCoordinateOffsetParam_->Destroy();
		delete pShMemForAutoCalCoordinateOffsetParam_;
		pShMemForAutoCalCoordinateOffsetParam_ = NULL;
		pAutoCalCoordinateOffsetParam_ = NULL;
	}

	if( pShMemForAutoTeachMultiOrgParam_ ) {
		pShMemForAutoTeachMultiOrgParam_->Destroy();
		delete pShMemForAutoTeachMultiOrgParam_;
		pShMemForAutoTeachMultiOrgParam_ = NULL;
		pAutoTeachMultiOrgParam_ = NULL;
	}

	if( pShMemForAutoTeachMultiOrgParam_ ) {
		pShMemForAutoTeachMultiOrgParam_->Destroy();
		delete pShMemForAutoTeachMultiOrgParam_;
		pShMemForAutoTeachMultiOrgParam_ = NULL;
		pAutoTeachMultiOrgParam_ = NULL;
	}

	if( pShMemForCoordinateOffsetDataRange_ ) {
		pShMemForCoordinateOffsetDataRange_->Destroy();
		delete pShMemForCoordinateOffsetDataRange_;
		pShMemForCoordinateOffsetDataRange_ = NULL;
		pCoordinateOffsetDataRange_ = NULL;
	}

	if( pShMemForMeasureParamEtc_ ) {
		pShMemForMeasureParamEtc_->Destroy();
		delete pShMemForMeasureParamEtc_;
		pShMemForMeasureParamEtc_ = NULL;
		pMeasureParamEtc_ = NULL;
	}
}

// HolderIndex 번호를 사용해서 MultiOrigin 데이터를 Reload 한다
BOOL pa::CPAStatus::ReloadMultiOriginDataWithHolderIndex(int holderIndex, CString& strErrMsg, BOOL bCheckError)
{
	pMultiOriginHolderInfo_->SetSelectIndex(holderIndex);
	int holderNumber = pMultiOriginHolderInfo_->GetSelectedHolderNumber();
	if (holderNumber == -1) {
		return FALSE;
	}

	if (pMultiOriginHolderInfo_->LoadSelectedHolderData(strErrMsg))
	{
		return FALSE;
	}

	return TRUE;
}

// HolderNumber 번호를 사용해서 MultiOrigin 데이터를 Reload 한다
BOOL pa::CPAStatus::ReloadMultiOriginDataWithHolderNumber(int holderNumber, CString& strErrMsg, BOOL bCheckError)
{
	int holderIndex = pMultiOriginHolderInfo_->HolderIndex(holderNumber);
	return ReloadMultiOriginDataWithHolderIndex(holderIndex, strErrMsg, bCheckError);
}


