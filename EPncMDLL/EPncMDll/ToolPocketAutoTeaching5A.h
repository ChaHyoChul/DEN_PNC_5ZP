#pragma once
#include "ToolPocketAutoTeachingBase.h"

namespace pa
{
	class CToolPocketAutoTeaching5A : public CToolPocketAutoTeachingBase
	{
	public:
		virtual void calc_pocket_position();

	public:
		CToolPocketAutoTeaching5A(void);
		virtual ~CToolPocketAutoTeaching5A(void);
	};
}
