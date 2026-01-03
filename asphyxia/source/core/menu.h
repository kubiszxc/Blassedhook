#pragma once

#include <vector>

#include "../common.h"

#include "../utilities/draw.h"

inline DWORD picker_flags = ImGuiColorEditFlags_NoSidePreview | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaPreview;

namespace MENU
{
	void Render();
	
	inline bool bMenuOpened = false;
	inline bool bMainActive = false;


	inline bool bSavedRelativeMode = true;
}