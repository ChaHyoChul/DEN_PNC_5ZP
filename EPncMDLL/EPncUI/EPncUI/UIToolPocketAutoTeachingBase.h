#pragma once

namespace pa
{
	struct SUIToolPocketAutoTeachingParam 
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

		double fParam[30];

		BOOL Load(CString strFilepath);
		BOOL Save(CString strFilepath);

		SUIToolPocketAutoTeachingParam() 
		{
			// memset((void*)this, 0, sizeof(SUIToolPocketAutoTeachingParam));
		}

		static CString STR_PARAM_NAME[NUM];
	};

	class CUIToolPocketAutoTeachingBase
	{
	protected:
		CString strFilepath_;
		hcipc::CSharedMem *pShMem_;
		SUIToolPocketAutoTeachingParam* pToolPocketAutoTeachingParam_;

	private:
		BOOL create_shared_mem_object(void);
		BOOL load_parameter_data(void);
		BOOL save_parameter_data(void);

	public:
		virtual BOOL Initialize(CString strFilepath);
		void Destroy(void);
		void SaveParamData(void);					// 파라메타 데이터를 파일에 저장한다 
		void LoadParamData(void);					// 파라메타 데이터를 파일에서 읽어온다 

		virtual int GetParamNum(void);				// 파라메타 개수를 리턴한다 
		virtual CString GetParamName(int index);	// 파라메타 이름을 리턴한다 
		virtual CString GetParamDataS(int index);	// 파라메타 데이터를 리턴한다 
		virtual double GetParamDataD(int index);	// 파라메타 데이터를 리턴한다 
		virtual double* GetParamPtr(int index);		// 파라메타 데이터의 주소를 리턴한다 
		virtual void SetParamDataD(int index, double fVal);	// 파라메타 데이터를 설정한다 

	public:
		virtual int GetToolNum(void) = 0 ;					// Tool 개수 리턴 
		virtual void InitToolPocketLayout(CRect rcWnd) = 0;	// Tool Pocket에서 Tool의 위치 계산 
		virtual CRect GetToolPos(int index) = 0;			// index 번째 툴 위치 리턴 
		virtual CRect GetToolSelPos(int index) = 0;
		virtual CRect GetToolErrorMegPos(int index) = 0;	// index 번째 툴의 에러 메시지 위치 리턴 
	
	public:
		CUIToolPocketAutoTeachingBase(void);
		virtual ~CUIToolPocketAutoTeachingBase(void);
	};

}
