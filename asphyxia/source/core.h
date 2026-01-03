#pragma once

namespace CORE
{
	bool GetWorkingPath(wchar_t* wszDestination);

	inline void* hDll = nullptr;
	inline void* hProcess = nullptr;
}