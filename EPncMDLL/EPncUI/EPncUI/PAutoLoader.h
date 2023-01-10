#pragma once

namespace pa 
{
//////////////////////////////////////////////////////////////////////////

class CPAutoLoader
{
private:
	CString strFilePath_;

public:
	hcipc::CSharedMem		*pShMemALConfig_;
	SAutoLoaderConfig		*pAutoLoaderConfig_;
	
	hcipc::CSharedMem		*pShMemBlockState_;		// 블록의 상태를 저장하는 공유 메모리 주소 
	SAutoLoaderBlockState	*pBlockState_;			// 

	hcipc::CSharedMem		*pShMemItemLocationState_;
	ItemLocationState		*pItemLocationState_;

public:
	BOOL Initialize( CString& strConfigFilePath, CString& strErrMsg );
	void Destroy();

	BOOL IsUsingAutoLoader() { return pAutoLoaderConfig_->bUsingAutoLoader; }	
	void SetUsingAutoLoader( BOOL b ) {
		pAutoLoaderConfig_->bUsingAutoLoader = b;
	}

	int  GetNumBlock() { return pAutoLoaderConfig_->nNumBlock_; }		// 2023.01.09
	double GetAxisScale() { return pAutoLoaderConfig_->fScale_; }				
	double GetTeachingPoint( EN_AUTOLOADER_TEACHING_POINT teachingPoint ) {		
		return pAutoLoaderConfig_->fTeachingPoint_[teachingPoint];
	}
	void SetTeachingPoint( EN_AUTOLOADER_TEACHING_POINT teachingPoint, double fVal ) {
		pAutoLoaderConfig_->fTeachingPoint_[teachingPoint] = fVal;
	} 
	void ResetBlockStates();

	EN_AUTOLOADER_BLOCK_STATE GetBlockState( int nIndex );
	int GetItemNumberFromSlotIndex(int index);
	void SetBlockState( int nIndex, EN_AUTOLOADER_BLOCK_STATE hBlockState );

	void SetWorkIndex( int nIndex ); 
	int  GetWorkIndex() { return pBlockState_->nWorkIndex; }

	void SaveAutoLoaderConfig();					// AutoLoader 데이터를 ini 파일에 저장한다 
	void LoadAutoLoaderConfig();

	int GetAutoLoaderHandItemNumber();
	int GetItemPasserItemNumber();
	int GetWorkSpaceItemNumber();

public:
	CPAutoLoader(void);
	~CPAutoLoader(void);

	static int AUTOLOADER_AXIS_NO;
};

//////////////////////////////////////////////////////////////////////////
}

