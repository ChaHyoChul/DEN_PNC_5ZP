#pragma once

namespace pa 
{
//////////////////////////////////////////////////////////////////////////
/*
struct SAutoLoaderConfig
{
	BOOL	bUsingAutoLoader;						// AutoLoader 사용 유/무 
	int		nNumBlock_;								// 블록 개수 
	double	fScale_;								// 모터의 스케일 
	double	fTeachingPoint_[AUTOLOADER_TP_NUM];		// Teaching 위치 저장 
};
*/

class CPAutoLoader
{
private:
	CString strFilePath_;
// 	BOOL	bUsingAutoLoader_;						// AutoLoader 사용 여부 
// 	int		nNumBlock_;								// 블록의 개수 
// 	double	fAxisScale_;							// 모터축 Scale 
	// 	double	fTeachingPoint_[AUTOLOADER_TP_NUM];		// AutoLoader의 티칭 위치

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

	BOOL IsUsingAutoLoader() { return pAutoLoaderConfig_->bUsingAutoLoader; }		//{ return bUsingAutoLoader_; }
	void SetUsingAutoLoader( BOOL b ) {
		pAutoLoaderConfig_->bUsingAutoLoader = b;
	}

	int  GetNumBlock() { return pAutoLoaderConfig_->nNumBlock_; }					//{ return nNumBlock_; }
	double GetAxisScale() { return pAutoLoaderConfig_->fScale_; }					// { return fAxisScale_; }
	double GetTeachingPoint( EN_AUTOLOADER_TEACHING_POINT teachingPoint ) {			// return fTeachingPoint_[teachingPoint]; }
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

