#pragma once

#include "../sdk/datatypes/matrix.h"
#include "../sdk/datatypes/color.h"
#include "../sdk/datatypes/usercmd.h"

#define MAX_COORD_FLOAT 16'384.f
#define MIN_COORD_FLOAT (-MAX_COORD_FLOAT)
#define METERS_PER_INCH 0.0254f

class CCSPlayerController;
class C_CSPlayerPawn;

namespace SDK
{
	bool Setup();

	inline ViewMatrix_t ViewMatrix = ViewMatrix_t();
	inline Vector_t CameraPosition = Vector_t();
	inline CCSPlayerController* LocalController = nullptr;
	inline C_CSPlayerPawn* LocalPawn = nullptr;
	inline CUserCmd* Cmd = nullptr;

	inline void(CS_CDECL* fnConColorMsg)(const Color_t&, const char*, ...) = nullptr;
}
