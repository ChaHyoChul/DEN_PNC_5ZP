#include "StdAfx.h"
#include "ToolPocketAutoTeachingBase.h"

CString pa::SToolPocketAutoTeachingParam::STR_PARAM_NAME[] = 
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


//////////////////////////////////////////////////////////////////////////

#define SEND_CMD_MDA(StepVar, StepNo, NextStepNo, LineCmd)					\
	case StepNo:															\
		PAMotion->MDA(FALSE, LineCmd);										\
		Sleep(300);															\
		StepVar = NextStepNo;												\
		break;																\

#define MOVE_DNE_MDA(StepVar, StepNo, NextStepNo)							\
	case StepNo:															\
		if( PAMotion->MotionDone(CPAAsyncComm::CMD_RND_MDA, TRUE) )			\
			StepVar = NextStepNo;											\
		break;																\

//////////////////////////////////////////////////////////////////////////


BOOL pa::SToolPocketAutoTeachingParam::Load(CString strFilepath)
{
	CCEIniFile	iniFile;
	double		fVal;

	if (!iniFile.Open(strFilepath)) return FALSE;

	for (int i = 0; i<SToolPocketAutoTeachingParam::NUM; i++)
	{
		fVal = 0.0;

		iniFile.GetValue(
			_T("AT_ToolPocket"), 
			SToolPocketAutoTeachingParam::STR_PARAM_NAME[i], 
			(double*)&fVal);

		fParam[i] = fVal;
	}

	iniFile.Close();

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////

pa::CToolPocketAutoTeachingBase::CToolPocketAutoTeachingBase(void)
{
}

pa::CToolPocketAutoTeachingBase::~CToolPocketAutoTeachingBase(void)
{
}

BOOL pa::CToolPocketAutoTeachingBase::Initialize(CString strFilepath)
{
	create_shared_mem_object();

	load_parameter_data(strFilepath);

	return TRUE;
}

void pa::CToolPocketAutoTeachingBase::Destroy()
{
	if (pShMem_)
	{
		delete pShMem_;
		pShMem_ = NULL;
		pToolPocketAutoTeachingParam_ = NULL;
	}
}

BOOL pa::CToolPocketAutoTeachingBase::create_shared_mem_object()
{
	pShMem_ = new hcipc::CSharedMem();

	if (pShMem_ == NULL) 
	{
		return FALSE;
	}

	pToolPocketAutoTeachingParam_ = (SToolPocketAutoTeachingParam*)pShMem_->Create(
		NULL, 
		_T("TOOL_POCKET"), 
		sizeof(SAutoCalCoordinateOffsetParam), 
		TRUE, 
		0);

	if (pToolPocketAutoTeachingParam_ == NULL)
	{
		return FALSE;
	}

	return TRUE;
}

BOOL pa::CToolPocketAutoTeachingBase::load_parameter_data(CString strFilepath)
{
	pToolPocketAutoTeachingParam_->Load(strFilepath);
	return TRUE;
}

BOOL pa::CToolPocketAutoTeachingBase::Run(BOOL bResetStep)
{
	static int N_MEASURE_INDEX = 0;
	static int PREV_STEP = -1;
	int& step = nStepNo_;

	step = (bResetStep == TRUE) ? 1 : step;

	if (PREV_STEP != step)
	{
		PREV_STEP = step;
		PPAStatus->GetThreadState()->nToolPocketAutoTeachingStepCount += 1;
	}

	switch (step)
	{
	case 1:
		PPAStatus->GetThreadState()->nToolPocketAutoTeachingStepCount = 0;
		N_MEASURE_INDEX = 0;
		for (int i = 0; i<3; i++)
			fMeasureResult_[i][0] = fMeasureResult_[i][1] = 0.0;
		step++;
		break; 

	case 2:
		// ATC-Door를 연다 
		pa::PAMotion->ATCDoor(CPAMotion::OPEN);
		Sleep(300);
		step++;
		break;

		// PN 측정 
	case 3:
		if (N_MEASURE_INDEX >= 3) step = 100;
		else step = 12;
		break;

		// XY-Move 
	case 12:
		move_pN_position(TRUE, N_MEASURE_INDEX);
		step++;
		break;
	case 13:
		if (move_pN_position(FALSE, N_MEASURE_INDEX))
			step++;
		break;
	case 14: 
		measure_position(TRUE, N_MEASURE_INDEX);
		step++;
		break;
	case 15:
		if (measure_position(FALSE, N_MEASURE_INDEX)) 
			step++;
		break; 
	case 16:
		N_MEASURE_INDEX += 1;
		step = 3; 
		break;

		// Z-Up
		SEND_CMD_MDA(step, 100, 101, "G00 G90 G53 Z0")
		MOVE_DNE_MDA(step, 101, 102)

	case 102:
		sprintf_s( szCommand_, 127, "G00 G90 G53 X%.3f Y%.3f Z%.3f",
			PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_READYPOS][pa::AXIS_X],
			PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_READYPOS][pa::AXIS_Y],
			0.0);
		step = 103;
		break;
		SEND_CMD_MDA(step, 103, 104, szCommand_) 
		MOVE_DNE_MDA(step, 104, 105)

	case 105:
		sprintf_s( szCommand_, 127, "G00 G90 G53 A%.3f B%.3f",
			PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_READYPOS][pa::AXIS_A],
			PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_READYPOS][pa::AXIS_B] );
		step = 106;
		break; 
		SEND_CMD_MDA(step, 106, 107, szCommand_)
		MOVE_DNE_MDA(step, 107, 108)

		// Calc.
	case 108:
		calc_pocket_position();
		step = 200;
		break;

	case 200:
		PREV_STEP = -1;
		step = 0;
		break;
	}

	return (step == 0);
}

BOOL pa::CToolPocketAutoTeachingBase::move_pN_position(BOOL resetStep, int point)
{
#ifdef _STANDARD_COORD_
	const double	F_A_ESCAPE_POS = 0.0;	
	const double	F_B_ESCAPE_POS = -18.0;	
#else
	const double	F_A_ESCAPE_POS = -18.0;	
	const double	F_B_ESCAPE_POS = 0.0;	
#endif 

	static int step = 0;

	step = (resetStep) ? 1 : step;

	switch (step)
	{
		SEND_CMD_MDA(step, 1, 2, "G00 G90 G53 Z0")
		MOVE_DNE_MDA(step, 2, 3)

	case 3:
		{
			int x, y;
			switch (point)
			{
			case 0: 
				x = SToolPocketAutoTeachingParam::P1_XPOS; 
				y = SToolPocketAutoTeachingParam::P1_YPOS;
				break;
			case 1:
				x = SToolPocketAutoTeachingParam::P2_XPOS; 
				y = SToolPocketAutoTeachingParam::P2_YPOS;
				break;
			case 2:
				x = SToolPocketAutoTeachingParam::P3_XPOS; 
				y = SToolPocketAutoTeachingParam::P3_YPOS;
				break;
			}
			// 측정 위치 저장 
			fMeasurePoint_[0] = pToolPocketAutoTeachingParam_->fParam[x];
			fMeasurePoint_[1] = pToolPocketAutoTeachingParam_->fParam[y];

			sprintf_s(szCommand_, 127, "G00 G90 G53 X%.3f Y%.3f Z0 A%.3f B%.3f", 
				fMeasurePoint_[0], 
				fMeasurePoint_[1], 
				F_A_ESCAPE_POS, 
				F_B_ESCAPE_POS);
		}
		step = 4;
		break;
		SEND_CMD_MDA(step, 4, 5, szCommand_)
		MOVE_DNE_MDA(step, 5, 6)

	case 6:
		{
			int z;
			switch (point)
			{
			case 0: z = SToolPocketAutoTeachingParam::P1_ZPOS; break;
			case 1: z = SToolPocketAutoTeachingParam::P2_ZPOS; break;
			case 2: z = SToolPocketAutoTeachingParam::P3_ZPOS; break;
			}
			sprintf_s(szCommand_, 127, "G00 G90 G53 Z%.3f", 
				pToolPocketAutoTeachingParam_->fParam[z]);
		}
		step = 7;
		break; 
		SEND_CMD_MDA(step, 7, 8, szCommand_)
		MOVE_DNE_MDA(step, 8, 9)

	case 9:
		step = 0;
		break;
	}

	return (step == 0);
}

BOOL pa::CToolPocketAutoTeachingBase::measure_position(BOOL resetStep, int point)
{
	static int step = 0;

	step = (resetStep) ? 1 : step;

	switch (step)
	{
	case 1:
		{
			int measure_count = (int)pToolPocketAutoTeachingParam_->fParam[SToolPocketAutoTeachingParam::MEASURE_COUNT];
			int move_speed = (int)pToolPocketAutoTeachingParam_->fParam[SToolPocketAutoTeachingParam::MOVESPEED_FOR_MEAS_POS];

#ifdef _STANDARD_COORD_
			switch (point)
			{
			case 0:
			case 1:
				{
					// +X축 접근 
					double first_max_distance = pToolPocketAutoTeachingParam_->fParam[SToolPocketAutoTeachingParam::FIRST_MAX_DISTANCE];
					double second_measure_offset = pToolPocketAutoTeachingParam_->fParam[SToolPocketAutoTeachingParam::SECOND_MEASURE_OFFSET] * -1.0;
					PAMotion->DO_MEASURE(FALSE, 
						pa::AXIS_X, 
						0.01, -0.001,
						(int)move_speed, 
						(int)measure_count, 
						first_max_distance, 
						second_measure_offset);
				}
				break; 

			case 2:
				{
					if (fabs(pToolPocketAutoTeachingParam_->fParam[SToolPocketAutoTeachingParam::MEASURE_DIR_Y]) < 0.001)
					{
						// +Y축 접근 
						double first_max_distance = pToolPocketAutoTeachingParam_->fParam[SToolPocketAutoTeachingParam::FIRST_MAX_DISTANCE];
						double second_measure_offset = pToolPocketAutoTeachingParam_->fParam[SToolPocketAutoTeachingParam::SECOND_MEASURE_OFFSET] * -1.0;
						PAMotion->DO_MEASURE(FALSE, 
							pa::AXIS_Y, 
							0.01, -0.001, 
							(int)move_speed, 
							(int)measure_count, 
							first_max_distance, 
							second_measure_offset);
					}
					else 
					{
						// - Y축 접근 
						double first_max_distance = pToolPocketAutoTeachingParam_->fParam[SToolPocketAutoTeachingParam::FIRST_MAX_DISTANCE] * -1.0;
						double second_measure_offset = pToolPocketAutoTeachingParam_->fParam[SToolPocketAutoTeachingParam::SECOND_MEASURE_OFFSET];
						PAMotion->DO_MEASURE(FALSE, 
							pa::AXIS_Y, 
							-0.01, 0.001, 
							(int)move_speed, 
							(int)measure_count, 
							first_max_distance, 
							second_measure_offset);
					}
				}
				break;				 
			}
#else 
			switch (point)
			{
			case 0:
			case 1:
				{
					// -X축 접근 
					double first_max_distance = pToolPocketAutoTeachingParam_->fParam[SToolPocketAutoTeachingParam::FIRST_MAX_DISTANCE] * -1.0;
					double second_measure_offset = pToolPocketAutoTeachingParam_->fParam[SToolPocketAutoTeachingParam::SECOND_MEASURE_OFFSET];
					PAMotion->DO_MEASURE(FALSE, 
						pa::AXIS_X, 
						-0.01, 0.001,
						(int)move_speed, 
						(int)measure_count, 
						first_max_distance, 
						second_measure_offset);
				}
				break; 

			case 2:
				{
					if (fabs(pToolPocketAutoTeachingParam_->fParam[SToolPocketAutoTeachingParam::MEASURE_DIR_Y]) < 0.001)
					{
						// - Y축 접근 
						double first_max_distance = pToolPocketAutoTeachingParam_->fParam[SToolPocketAutoTeachingParam::FIRST_MAX_DISTANCE] * -1.0;
						double second_measure_offset = pToolPocketAutoTeachingParam_->fParam[SToolPocketAutoTeachingParam::SECOND_MEASURE_OFFSET];
						PAMotion->DO_MEASURE(FALSE, 
							pa::AXIS_Y, 
							-0.01, 0.001, 
							(int)move_speed, 
							(int)measure_count, 
							first_max_distance, 
							second_measure_offset);
					}
					else 
					{
						// +Y축 접근 
						double first_max_distance = pToolPocketAutoTeachingParam_->fParam[SToolPocketAutoTeachingParam::FIRST_MAX_DISTANCE];
						double second_measure_offset = pToolPocketAutoTeachingParam_->fParam[SToolPocketAutoTeachingParam::SECOND_MEASURE_OFFSET] * -1.0;
						PAMotion->DO_MEASURE(FALSE, 
							pa::AXIS_Y, 
							0.01, -0.001, 
							(int)move_speed, 
							(int)measure_count, 
							first_max_distance, 
							second_measure_offset);
					}
				}
				break;				 
			}
#endif 
		}
		Sleep(300);
		step++;
		break; 

	case 2:
		if (PAMotion->MotionDone(CPAAsyncComm::CMD_RND_DO_MEASURE, TRUE) == TRUE)
			step = 3;
		break; 

	case 3:
		{
			// 측정 결과 저장 
			PAMotion->GET_MEASURE_RESULT();
			switch (point)
			{
			case 0:
			case 1:
				fMeasureResult_[point][0] = CPAAsyncComm::F_TEMP_MEASURE_RESULT;
				fMeasureResult_[point][1] = fMeasurePoint_[1];
				break;

			case 2:
				fMeasureResult_[point][0] = fMeasurePoint_[0];
				fMeasureResult_[point][1] = CPAAsyncComm::F_TEMP_MEASURE_RESULT;
				break;
			}
		}
		step = 0;
		break;
	}

	return (step == 0);
}


