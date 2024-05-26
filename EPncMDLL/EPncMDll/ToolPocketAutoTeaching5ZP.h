#pragma once

namespace pa
{
	class CToolPocketAutoTeaching5ZP : public CToolPocketAutoTeachingBase 
	{
	public:
		virtual void calc_pocket_position();

	public:
		CToolPocketAutoTeaching5ZP(void);
		~CToolPocketAutoTeaching5ZP(void);
	};
}
