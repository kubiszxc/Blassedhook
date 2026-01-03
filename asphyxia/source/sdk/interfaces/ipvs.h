#pragma once

#include "../../utilities/memory.h"

class CPVS
{
public:
	void Set(bool bState)
	{
		MEM::CallVFunc<void*, 7U>(this, bState);
	}
};
