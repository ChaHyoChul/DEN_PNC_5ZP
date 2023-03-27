#pragma once

namespace pa 
{
	struct SToolPocketAutoTeachingParam 
	{
		enum EN_PARAM 
		{
			P1_XPOS = 0,
			P1_YPOS, 
			P1_ZPOS,

			P2_XPOS,
			P2_YPOS, 
			P2_ZPOS,

			P3_XPOS,
			P3_YPOS, 
			P3_ZPOS,

			TOOL_NO,
			TOOL_DIAMETER, 
			MEASURE_COUNT, 

			FIRST_POCKET_X_DIST,
			FIRST_POCKET_Y_DIST,
			POCKET_X_DIST,
			POCKET_Y_DIST,
			SENSOR_X_DIST,
			SENSOR_Y_DIST,

			FIRST_MAX_DISTANCE,
			SECOND_MEASURE_OFFSET,
			MOVESPEED_FOR_MEAS_POS,

			MEASURE_DIR_Y,	// Y축 측정 방향 

			NUM
		};

		double fParam[NUM];

		BOOL Load(CString strFilepath);

		SToolPocketAutoTeachingParam() 
		{
		//	memset((void*)this, 0, sizeof(SToolPocketAutoTeachingParam));
		}

		static CString STR_PARAM_NAME[NUM];
	};

	class CToolPocketAutoTeachingBase
	{
	protected:
		// 공유 메모리 선언 
		hcipc::CSharedMem *pShMem_;
		SToolPocketAutoTeachingParam* pToolPocketAutoTeachingParam_;

		int		nStepNo_;
		double	fMeasureResult_[3][2];	// 3점 측정위치 저장 
		char	szCommand_[128];
		double	fMeasurePoint_[2];		// 측정 위치를 저장해 놓는다 

	private:
		int nProgressRate_;
		BOOL create_shared_mem_object();
		BOOL load_parameter_data(CString strFilepath);
		BOOL move_pN_position(BOOL resetStep, int point);
		BOOL measure_position(BOOL resetStep, int point);

	public:
		virtual BOOL Initialize(CString strFilepath);

		void Destroy();

		virtual BOOL Run(BOOL bResetStep);

		SToolPocketAutoTeachingParam* GetParam() { return pToolPocketAutoTeachingParam_; }

		BOOL LoadParam(CString strFilepath, CString& strErrMsg);
		BOOL SaveParam(CString strFilepath, CString& strErrMsg);
		int GetProgressRate();

	public:
		CToolPocketAutoTeachingBase(void);
		virtual ~CToolPocketAutoTeachingBase(void);

	public:
		virtual void calc_pocket_position() = 0;
	};
}

