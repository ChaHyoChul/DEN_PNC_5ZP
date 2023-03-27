#include "StdAfx.h"
#include "ToolPocketAutoTeaching5A.h"

pa::CToolPocketAutoTeaching5A::CToolPocketAutoTeaching5A(void)
{
}

pa::CToolPocketAutoTeaching5A::~CToolPocketAutoTeaching5A(void)
{
}

void pa::CToolPocketAutoTeaching5A::calc_pocket_position()
{
	SToolPocketAutoTeachingParam* p = pToolPocketAutoTeachingParam_;

#ifdef _STANDARD_COORD_
	double x1 = fMeasureResult_[0][0] * -1.0;
	double y1 = fMeasureResult_[0][1] * -1.0;
	double x2 = fMeasureResult_[1][0] * -1.0;
	double y2 = fMeasureResult_[1][1] * -1.0;
	double x3 = fMeasureResult_[2][0] * -1.0;
	double y3 = fMeasureResult_[2][1] * -1.0;
#else 
	double x1 = fMeasureResult_[0][0];
	double y1 = fMeasureResult_[0][1];
	double x2 = fMeasureResult_[1][0];
	double y2 = fMeasureResult_[1][1];
	double x3 = fMeasureResult_[2][0];
	double y3 = fMeasureResult_[2][1];
#endif 

	double p1, q1, p2, q2, p3, q3, p4, q4;
	double ToolPoint[16][2];
	double SensorPoint[2];

	// 틀어진 각도 구하기
	double fdX = x2 - x1;
	double fdY = y2 - y1;

	double fRadian = atan( fdX / fdY );
	double fcos = cos(fRadian);
	double fsin = sin(fRadian);


	// 찍힌 점의 위치 구하기
	p1 = x1 - ( p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_DIAMETER] / 2 ) * fcos;
	q1 = y1 + ( p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_DIAMETER] / 2 ) * fsin;

	p2 = x2 - ( p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_DIAMETER] / 2 ) * fcos;
	q2 = y2 + ( p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_DIAMETER] / 2 ) * fsin;

	if (fabs(p->fParam[SToolPocketAutoTeachingParam::MEASURE_DIR_Y]) < 0.001) 
	{
		p3 = x3 - ( p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_DIAMETER] / 2 ) * fsin;
		q3 = y3 - ( p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_DIAMETER] / 2 ) * fcos;
	}
	else 
	{
		p3 = x3 - ( p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_DIAMETER] / 2 ) * fsin;
		q3 = y3 + ( p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_DIAMETER] / 2 ) * fcos;
	}
 
	// 기준점 좌표 구하기
	p4 = ((q2 - q1)*(p1*q2 - p2*q1) + p3*(p2 - p1)*(p2 - p1) + q3*(p2 - p1)*(q2 - q1)) / ((p2 - p1)*(p2 - p1) + (q2 - q1)*(q2 - q1));
	q4 = ((p2 - p1)*(p2*q1 - p1*q2) + q3*(q2 - q1)*(q2 - q1) + p3*(p2 - p1)*(q2 - q1)) / ((p2 - p1)*(p2 - p1) + (q2 - q1)*(q2 - q1));

	// 툴 포켓 좌표 구하기
	double a = p->fParam[SAutoTeachToolPocketParam::PARAM_1ST_POCKET_X_DIST];
	double b = p->fParam[SAutoTeachToolPocketParam::PARAM_1ST_POCKET_Y_DIST];
	double m = p->fParam[SAutoTeachToolPocketParam::PARAM_POCKET_X_DIST];
	double n = p->fParam[SAutoTeachToolPocketParam::PARAM_POCKET_Y_DIST];
	double c = p->fParam[SAutoTeachToolPocketParam::PARAM_SENSOR_X_DIST];
	double d = p->fParam[SAutoTeachToolPocketParam::PARAM_SENSOR_Y_DIST];

	ToolPoint[0][0] = p4 + (-a) * fcos + (-b) * fsin;
	ToolPoint[0][1] = q4 - (-a) * fsin + (-b) * fcos;
	ToolPoint[1][0] = p4 + (-a) * fcos + (-b+n) * fsin;
	ToolPoint[1][1] = q4 - (-a) * fsin + (-b+n) * fcos;
	ToolPoint[2][0] = p4 + (-a) * fcos + (-b+2*n) * fsin;
	ToolPoint[2][1] = q4 - (-a) * fsin + (-b+2*n) * fcos;
	ToolPoint[3][0] = p4 + (-a) * fcos + (-b+3*n) * fsin;
	ToolPoint[3][1] = q4 - (-a) * fsin + (-b+3*n) * fcos;
	ToolPoint[4][0] = p4 + (-a) * fcos + (-b+4*n) * fsin;
	ToolPoint[4][1] = q4 - (-a) * fsin + (-b+4*n) * fcos;
	ToolPoint[5][0] = p4 + (-a) * fcos + (-b+5*n) * fsin;
	ToolPoint[5][1] = q4 - (-a) * fsin + (-b+5*n) * fcos;

	ToolPoint[6][0] = p4 + (-a-m) * fcos + (-b+n+10) * fsin;
	ToolPoint[6][1] = q4 - (-a-m) * fsin + (-b+n+10) * fcos;
	ToolPoint[7][0] = p4 + (-a-m) * fcos + (-b+2*n+10) * fsin;
	ToolPoint[7][1] = q4 - (-a-m) * fsin + (-b+2*n+10) * fcos;
	ToolPoint[8][0] = p4 + (-a-m) * fcos + (-b+3*n+10) * fsin;
	ToolPoint[8][1] = q4 - (-a-m) * fsin + (-b+3*n+10) * fcos;
	ToolPoint[9][0] = p4 + (-a-m) * fcos + (-b+4*n+10) * fsin;
	ToolPoint[9][1] = q4 - (-a-m) * fsin + (-b+4*n+10) * fcos;

	ToolPoint[10][0] = p4 + (-a-2*m) * fcos + (-b) * fsin;
	ToolPoint[10][1] = q4 - (-a-2*m) * fsin + (-b) * fcos;
	ToolPoint[11][0] = p4 + (-a-2*m) * fcos + (-b+n) * fsin;
	ToolPoint[11][1] = q4 - (-a-2*m) * fsin + (-b+n) * fcos;
	ToolPoint[12][0] = p4 + (-a-2*m) * fcos + (-b+2*n) * fsin;
	ToolPoint[12][1] = q4 - (-a-2*m) * fsin + (-b+2*n) * fcos;
	ToolPoint[13][0] = p4 + (-a-2*m) * fcos + (-b+3*n) * fsin;
	ToolPoint[13][1] = q4 - (-a-2*m) * fsin + (-b+3*n) * fcos;
	ToolPoint[14][0] = p4 + (-a-2*m) * fcos + (-b+4*n) * fsin;
	ToolPoint[14][1] = q4 - (-a-2*m) * fsin + (-b+4*n) * fcos;
	ToolPoint[15][0] = p4 + (-a-2*m) * fcos + (-b+5*n) * fsin;
	ToolPoint[15][1] = q4 - (-a-2*m) * fsin + (-b+5*n) * fcos;
	SensorPoint[0] = p4 + (-c) * fcos + (-d) * fsin;
	SensorPoint[1] = q4 - (-c) * fsin + (-d) * fcos; 

#ifdef _STANDARD_COORD_ 
	for (int i = 0; i<16; i++) {
		ToolPoint[i][0] *= -1.0;
		ToolPoint[i][1] *= -1.0;
	}
	SensorPoint[0] *= -1.0;
	SensorPoint[1] *= -1.0;
#endif 

	//////////////////////////////////////////////////////////////////////////
	// 데이터 저장 및 다운로드 
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL1][pa::AXIS_X] = ToolPoint[0][0];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL1][pa::AXIS_Y] = ToolPoint[0][1];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL2][pa::AXIS_X] = ToolPoint[1][0];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL2][pa::AXIS_Y] = ToolPoint[1][1];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL3][pa::AXIS_X] = ToolPoint[2][0];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL3][pa::AXIS_Y] = ToolPoint[2][1];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL4][pa::AXIS_X] = ToolPoint[3][0];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL4][pa::AXIS_Y] = ToolPoint[3][1];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL5][pa::AXIS_X] = ToolPoint[4][0];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL5][pa::AXIS_Y] = ToolPoint[4][1];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL6][pa::AXIS_X] = ToolPoint[5][0];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL6][pa::AXIS_Y] = ToolPoint[5][1];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL7][pa::AXIS_X] = ToolPoint[6][0];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL7][pa::AXIS_Y] = ToolPoint[6][1];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL8][pa::AXIS_X] = ToolPoint[7][0];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL8][pa::AXIS_Y] = ToolPoint[7][1];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL9][pa::AXIS_X] = ToolPoint[8][0];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL9][pa::AXIS_Y] = ToolPoint[8][1];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL10][pa::AXIS_X] = ToolPoint[9][0];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL10][pa::AXIS_Y] = ToolPoint[9][1];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL11][pa::AXIS_X] = ToolPoint[10][0];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL11][pa::AXIS_Y] = ToolPoint[10][1];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL12][pa::AXIS_X] = ToolPoint[11][0];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL12][pa::AXIS_Y] = ToolPoint[11][1];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL13][pa::AXIS_X] = ToolPoint[12][0];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL13][pa::AXIS_Y] = ToolPoint[12][1];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL14][pa::AXIS_X] = ToolPoint[13][0];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL14][pa::AXIS_Y] = ToolPoint[13][1];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL15][pa::AXIS_X] = ToolPoint[14][0];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL15][pa::AXIS_Y] = ToolPoint[14][1];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL16][pa::AXIS_X] = ToolPoint[15][0];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL16][pa::AXIS_Y] = ToolPoint[15][1];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_SENSING_UP][pa::AXIS_X] = SensorPoint[0];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_SENSING_UP][pa::AXIS_Y] = SensorPoint[1];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_SENSING_DN][pa::AXIS_X] = SensorPoint[0];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_SENSING_DN][pa::AXIS_Y] = SensorPoint[1];

	for (int i = 0; i<pa::TEACHING_POINT_NUM; i++)
	{
		pa::PAMotion->WTCP((pa::EN_TEACHING_POINT)i);
	}
}

