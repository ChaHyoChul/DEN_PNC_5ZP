#pragma once
#include "ToolPocketAutoTeachingBase.h"

namespace pa
{
	class CToolPocketAutoTeaching5W : public CToolPocketAutoTeachingBase
	{
	public: 
		virtual void calc_pocket_position();

	public:
		CToolPocketAutoTeaching5W(void);
		~CToolPocketAutoTeaching5W(void);
	};
}
