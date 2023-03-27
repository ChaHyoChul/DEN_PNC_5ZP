#include "StdAfx.h"
#include "UIToolPocketAutoTeachingBase.h"

//////////////////////////////////////////////////////////////////////////

CString pa::SUIToolPocketAutoTeachingParam::STR_PARAM_NAME[] = 
{
	_T("MeausrePosX1"), 
	_T("MeausrePosY1"), 
	_T("MeausrePosZ1"), 
	_T("MeausrePosX2"), 
	_T("MeausrePosY2"), 
	_T("MeausrePosZ2"), 
	_T("MeausrePosX3"), 
	_T("MeausrePosY3"), 
	_T("MeausrePosZ3"), 

	_T("Tool_No"),
	_T("Tool_Diameter"),
	_T("Measure_Count"),

	_T("1stPocketPosX"),
	_T("1stPocketPosY"),
	_T("PocketXDist"),
	_T("PocketYDist"),
	_T("SensorXDist"),
	_T("SensorYDist"),

	_T("1st_MaxDistance"),
	_T("2nd_MeasureOffset"),
	_T("MoveSpeed_For_MeasurePosition"), 

	_T("Measure_Dir_Y")
};

BOOL pa::SUIToolPocketAutoTeachingParam::Load(CString strFilepath)
{
	CCEIniFile	iniFile;
	double		fVal;

	if (!iniFile.Open(strFilepath)) return FALSE;

	for (int i = 0; i<SUIToolPocketAutoTeachingParam::NUM; i++)
	{
		fVal = 0.0;

		iniFile.GetValue(
			_T("AT_ToolPocket"), 
			SUIToolPocketAutoTeachingParam::STR_PARAM_NAME[i], 
			(double*)&fVal);

		fParam[i] = fVal;
	}

	iniFile.Close();

	return TRUE;
}

BOOL pa::SUIToolPocketAutoTeachingParam::Save(CString strFilepath)
{
	CCEIniFile	iniFile;
	double		fVal = 0.0;

	if (!iniFile.Open(strFilepath)) return FALSE; 

	for (int i = 0; i<SUIToolPocketAutoTeachingParam::NUM; i++)
	{
		fVal = fParam[i];

		iniFile.SetValue(
			_T("AT_ToolPocket"), 
			SUIToolPocketAutoTeachingParam::STR_PARAM_NAME[i], 
			(double)fVal);
	}

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////

pa::CUIToolPocketAutoTeachingBase::CUIToolPocketAutoTeachingBase(void)
{
	pShMem_ = NULL;
}

pa::CUIToolPocketAutoTeachingBase::~CUIToolPocketAutoTeachingBase(void)
{
}

BOOL pa::CUIToolPocketAutoTeachingBase::Initialize(CString strFilepath)
{
	strFilepath_ = strFilepath;

	create_shared_mem_object();

	load_parameter_data();

	return TRUE;
}

void pa::CUIToolPocketAutoTeachingBase::Destroy()
{
	if (pShMem_)
	{
		delete pShMem_;
		pShMem_ = NULL;
		pToolPocketAutoTeachingParam_ = NULL;
	}
}

void pa::CUIToolPocketAutoTeachingBase::SaveParamData(void)
{
	save_parameter_data();
}

void pa::CUIToolPocketAutoTeachingBase::LoadParamData(void)
{
	load_parameter_data();
}

BOOL pa::CUIToolPocketAutoTeachingBase::create_shared_mem_object(void)
{
	pShMem_ = new hcipc::CSharedMem();

	if (pShMem_ == NULL) 
	{
		return FALSE;
	}

	pToolPocketAutoTeachingParam_ = (SUIToolPocketAutoTeachingParam*)pShMem_->Create(
		NULL, 
		_T("TOOL_POCKET"), 
		sizeof(SUIToolPocketAutoTeachingParam), 
		FALSE, // TRUE
		0);

	if (pToolPocketAutoTeachingParam_ == NULL)
	{
		return FALSE;
	}

	return TRUE;	
}

BOOL pa::CUIToolPocketAutoTeachingBase::load_parameter_data(void)
{
	return pToolPocketAutoTeachingParam_->Load(strFilepath_);
}

BOOL pa::CUIToolPocketAutoTeachingBase::save_parameter_data(void)
{
	return pToolPocketAutoTeachingParam_->Save(strFilepath_);
}

// 파라메타 개수를 리턴한다 
int pa::CUIToolPocketAutoTeachingBase::GetParamNum(void)
{
	return (int)(pa::SUIToolPocketAutoTeachingParam::NUM);
}

// 파라메타 이름을 리턴한다 
CString pa::CUIToolPocketAutoTeachingBase::GetParamName(int index)
{
	return SUIToolPocketAutoTeachingParam::STR_PARAM_NAME[index];
}

// 파라메타 데이터를 리턴한다 
CString pa::CUIToolPocketAutoTeachingBase::GetParamDataS(int index)
{
	CString strData;

	switch (index)
	{
	case pa::SUIToolPocketAutoTeachingParam::P1_XPOS: 
	case pa::SUIToolPocketAutoTeachingParam::P1_YPOS: 
	case pa::SUIToolPocketAutoTeachingParam::P1_ZPOS: 
	case pa::SUIToolPocketAutoTeachingParam::P2_XPOS: 
	case pa::SUIToolPocketAutoTeachingParam::P2_YPOS: 
	case pa::SUIToolPocketAutoTeachingParam::P2_ZPOS: 
	case pa::SUIToolPocketAutoTeachingParam::P3_XPOS: 
	case pa::SUIToolPocketAutoTeachingParam::P3_YPOS: 
	case pa::SUIToolPocketAutoTeachingParam::P3_ZPOS: 
	case pa::SUIToolPocketAutoTeachingParam::TOOL_DIAMETER: 
	case pa::SUIToolPocketAutoTeachingParam::FIRST_POCKET_X_DIST: 
	case pa::SUIToolPocketAutoTeachingParam::FIRST_POCKET_Y_DIST: 
	case pa::SUIToolPocketAutoTeachingParam::POCKET_X_DIST: 
	case pa::SUIToolPocketAutoTeachingParam::POCKET_Y_DIST: 
	case pa::SUIToolPocketAutoTeachingParam::SENSOR_X_DIST: 
	case pa::SUIToolPocketAutoTeachingParam::SENSOR_Y_DIST: 
	case pa::SUIToolPocketAutoTeachingParam::FIRST_MAX_DISTANCE: 
	case pa::SUIToolPocketAutoTeachingParam::SECOND_MEASURE_OFFSET: 
	case pa::SUIToolPocketAutoTeachingParam::MOVESPEED_FOR_MEAS_POS: 
		strData.Format(_T("%.3f"), pToolPocketAutoTeachingParam_->fParam[index]);
		break; 

	case pa::SUIToolPocketAutoTeachingParam::MEASURE_COUNT: strData.Format(_T("%d")); break;
		strData.Format(_T("%d"), (int)(pToolPocketAutoTeachingParam_->fParam[index]));
		break;

	default: strData.Format(_T("")); break;
	}

	return strData;
}

// 파라메타 데이터를 리턴한다 
double pa::CUIToolPocketAutoTeachingBase::GetParamDataD(int index)
{
	return (double)(pToolPocketAutoTeachingParam_->fParam[index]);
}

// 파라메타 데이터의 주소를 리턴한다 
double* pa::CUIToolPocketAutoTeachingBase::GetParamPtr(int index)
{
	return (double*)&(pToolPocketAutoTeachingParam_->fParam[index]);
}

void pa::CUIToolPocketAutoTeachingBase::SetParamDataD(int index, double fVal)
{
	pToolPocketAutoTeachingParam_->fParam[index] = fVal;
}

