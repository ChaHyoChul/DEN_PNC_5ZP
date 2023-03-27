#include "StdAfx.h"
#include "ToolPocketAutoTeaching5Z.h"

pa::CToolPocketAutoTeaching5Z::CToolPocketAutoTeaching5Z(void)
{
}

pa::CToolPocketAutoTeaching5Z::~CToolPocketAutoTeaching5Z(void)
{
}

void pa::CToolPocketAutoTeaching5Z::calc_pocket_position()
{
	SToolPocketAutoTeachingParam* p = pToolPocketAutoTeachingParam_;

#ifdef _STANDARD_COORD_
	fMeasureResult_[0][0] *= -1.0;
	fMeasureResult_[0][1] *= -1.0;
	fMeasureResult_[1][0] *= -1.0;
	fMeasureResult_[1][1] *= -1.0;
	fMeasureResult_[2][0] *= -1.0;
	fMeasureResult_[2][1] *= -1.0;
#endif 

	fMeasureResult_[0][0] -= p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_DIAMETER] / 2.0;
	fMeasureResult_[0][1] += p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_DIAMETER] / 2.0;

	fMeasureResult_[1][0] -= p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_DIAMETER] / 2.0;
	fMeasureResult_[1][1] += p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_DIAMETER] / 2.0;

	if (fabs(p->fParam[SToolPocketAutoTeachingParam::MEASURE_DIR_Y]) < 0.001) 
	{
		fMeasureResult_[2][0] -= p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_DIAMETER] / 2.0;
		fMeasureResult_[2][1] -= p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_DIAMETER] / 2.0;
	}
	else 
	{
		fMeasureResult_[2][0] -= p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_DIAMETER] / 2.0;
		fMeasureResult_[2][1] += p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_DIAMETER] / 2.0;
	}
// 	fMeasureResult_[2][1] += p->fParam[SAutoTeachToolPocketParam::PARAM_TOOL_DIAMETER] / 2.0;

	// 기준 위치 
	hc3dutil::CVector	vtrToolPos[8];
	hc3dutil::CVector	vtrSensor;
	double fToolPocket1PosX = p->fParam[SToolPocketAutoTeachingParam::FIRST_POCKET_X_DIST];
	double fToolPocket1PosY = p->fParam[SToolPocketAutoTeachingParam::FIRST_POCKET_Y_DIST];
	double fToolPocketDistX = p->fParam[SToolPocketAutoTeachingParam::POCKET_X_DIST];
	double fToolPocketDistY = p->fParam[SToolPocketAutoTeachingParam::POCKET_Y_DIST];

	for( int i = 0; i<4; i++ ) 
	{
		vtrToolPos[i+0].f_[0] = fToolPocket1PosX;
		vtrToolPos[i+0].f_[1] = fToolPocket1PosY + ( fToolPocketDistY * i );
		vtrToolPos[i+4].f_[0] = fToolPocket1PosX + ( fToolPocketDistX );
		vtrToolPos[i+4].f_[1] = fToolPocket1PosY + ( fToolPocketDistY * i );
	}
	vtrSensor.f_[0] = p->fParam[SAutoTeachToolPocketParam::PARAM_SENSOR_X_DIST];
	vtrSensor.f_[1] = p->fParam[SAutoTeachToolPocketParam::PARAM_SENSOR_Y_DIST];

	// tool pocket의 left-top 위치 저장 
	double fToolPocketLT[2] = { 0.0, 0.0 };	
	double fAngle = 0.0;

	if (calc_cross_point(fMeasureResult_[0], fMeasureResult_[1], fMeasureResult_[2], fToolPocketLT) == TRUE)
	{
		// 회전 변환을 한다 
		//	double fdX = ( F_MEASURE_RESULT[0][1] - F_MEASURE_RESULT[1][1] );
		//	double fdY = ( F_MEASURE_RESULT[0][0] - F_MEASURE_RESULT[1][0] );
		double fdX = ( fMeasureResult_[0][0] - fMeasureResult_[1][0] );
		double fdY = ( fMeasureResult_[0][1] - fMeasureResult_[1][1] );
		double fRadian = atan( fdX / fdY );
		fAngle  = hc3dutil::MAKE_ANGLE( fRadian );
		fAngle *= -1.0;	// 2016.07.18. 실측 결과와 달라, 측전 결과의 angle 값의 부호 반전 (테스트 해 봐야 함)
	}
	hc3dutil::CMatrix mRotateZ, mTransXY;
	hc3dutil::CMatrix::MATRIX_ROTATE_Z( &mRotateZ, fAngle );
	hc3dutil::CMatrix::MATRIX_TRANSLATE( &mTransXY, fToolPocketLT[0], fToolPocketLT[1], 0.0 );
	hc3dutil::CMatrix mat = mRotateZ;// * mTransXY;
	hc3dutil::CVector vtrOut;

	for( int i = 0; i<8; i++ ) 
	{
		hc3dutil::CMatrix::TRANSFORM( &vtrOut, &vtrToolPos[i], &mat );
		vtrToolPos[i] = vtrOut;
		vtrToolPos[i].f_[0] = fToolPocketLT[0] - vtrToolPos[i].f_[0];
		vtrToolPos[i].f_[1] = fToolPocketLT[1] + vtrToolPos[i].f_[1];
	}

	hc3dutil::CMatrix::TRANSFORM( &vtrOut, &vtrSensor, &mat );
	vtrSensor = vtrOut;
	vtrSensor.f_[0] = fToolPocketLT[0] - vtrSensor.f_[0];
	vtrSensor.f_[1] = fToolPocketLT[1] - vtrSensor.f_[1];

#ifdef _STANDARD_COORD_ 
	for (int i = 0; i<8; i++) {
		vtrToolPos[i].f_[0] *= -1.0;
		vtrToolPos[i].f_[1] *= -1.0;
	}
	vtrSensor.f_[0] *= -1.0;
	vtrSensor.f_[1] *= -1.0;
#endif 

	//////////////////////////////////////////////////////////////////////////
	// 데이터 저장 및 다운로드. 디버깅 후 주석문 푼다  
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL1][pa::AXIS_X] = vtrToolPos[0].f_[0];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL1][pa::AXIS_Y] = vtrToolPos[0].f_[1];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL2][pa::AXIS_X] = vtrToolPos[1].f_[0];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL2][pa::AXIS_Y] = vtrToolPos[1].f_[1];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL3][pa::AXIS_X] = vtrToolPos[2].f_[0];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL3][pa::AXIS_Y] = vtrToolPos[2].f_[1];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL4][pa::AXIS_X] = vtrToolPos[3].f_[0];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL4][pa::AXIS_Y] = vtrToolPos[3].f_[1];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL5][pa::AXIS_X] = vtrToolPos[4].f_[0];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL5][pa::AXIS_Y] = vtrToolPos[4].f_[1];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL6][pa::AXIS_X] = vtrToolPos[5].f_[0];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL6][pa::AXIS_Y] = vtrToolPos[5].f_[1];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL7][pa::AXIS_X] = vtrToolPos[6].f_[0];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL7][pa::AXIS_Y] = vtrToolPos[6].f_[1];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL8][pa::AXIS_X] = vtrToolPos[7].f_[0];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_TOOL8][pa::AXIS_Y] = vtrToolPos[7].f_[1];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_SENSING_UP][pa::AXIS_X] = vtrSensor.f_[0];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_SENSING_UP][pa::AXIS_Y] = vtrSensor.f_[1];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_SENSING_DN][pa::AXIS_X] = vtrSensor.f_[0];
	pa::PConfig->pConfig_->fTeachingPoint[pa::TEACHING_POINT_SENSING_DN][pa::AXIS_Y] = vtrSensor.f_[1];

	//////////////////////////////////////////////////////////////////////////
	//
	for (int i = 0; i<pa::TEACHING_POINT_NUM; i++)
	{
		pa::PAMotion->WTCP( (pa::EN_TEACHING_POINT)i );
	}
	//////////////////////////////////////////////////////////////////////////
}	

BOOL pa::CToolPocketAutoTeaching5Z::calc_cross_point( double A1[2], double A2[2], double B1[2], double Ret[2] )
{
	double B2[2] = { 0.0, 0.0 };
	double m = ( A1[0] - A2[0] ) / ( A1[1] - A2[1] );
	double dx= 10.0;

	B2[0] = B1[0] + dx;
	B2[1] = m * ( B1[0] + dx ) + ( B1[1] - m * B1[0] );

	//////////////////////////////////////////////////////////////////////////

	double t;
	double s;
	double under = (B2[1] - B1[1]) * (A2[0] - A1[0]) - (B2[0] - B1[0]) * (A2[1] - A1[1]);

	if( under == 0.0 ) return FALSE;

	double _t = (B2[0] - B1[0]) * (A1[1] - B1[1]) - (B2[1] - B1[1]) * (A1[0] - B1[0]);
	double _s = (A2[0] - A1[0]) * (A1[1] - B1[1]) - (A2[1] - A1[1]) * (A1[0] - B1[0]);

	t = _t / under;
	s = _s / under;

	// 두선분일 경우, 아래 조건을 포함한다 
	// 직선이기 때문에 아래 조건을 포함하지 않는다 
	// 	if( t<0.0 || t>0.0 || s<0.0 || s>1.0 ) return false;
	if( _t==0.0 && _s==0.0 ) return FALSE;

	Ret[0] = A1[0] + t * (A2[0] - A1[0]);
	Ret[1] = A1[1] + t * (A2[1] - A1[1]);

	return TRUE;
}

