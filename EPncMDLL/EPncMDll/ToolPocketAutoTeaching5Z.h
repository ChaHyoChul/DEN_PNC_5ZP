#pragma once
#include "ToolPocketAutoTeachingBase.h"

namespace pa
{
	class CToolPocketAutoTeaching5Z : public CToolPocketAutoTeachingBase
	{
	private:
		BOOL calc_cross_point(double A1[2], double A2[2], double B1[2], double Ret[2]);

	public:
		virtual void calc_pocket_position();

	public:
		CToolPocketAutoTeaching5Z(void);
		virtual ~CToolPocketAutoTeaching5Z(void);
	};
}
