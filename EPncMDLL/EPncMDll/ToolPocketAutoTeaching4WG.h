#pragma once
#include "ToolPocketAutoTeachingBase.h"

namespace pa
{
	class CToolPocketAutoTeaching4WG : public CToolPocketAutoTeachingBase
	{
	public:
		virtual void calc_pocket_position();

	public:
		CToolPocketAutoTeaching4WG(void);
		virtual ~CToolPocketAutoTeaching4WG(void);
	};
}
