#pragma once

#include "../../utilities/memory.h"
#include "vector.h"
#include "qangle.h"

class CViewSetup
{
public:
	MEM_PAD(0x490);
	float flOrthoLeft; 
	float flOrthoTop;  
	float flOrthoRight;
	float flOrthoBottom; 
	MEM_PAD(0x38);
	float flFov; 
	float flFovViewmodel; 
	Vector_t vecOrigin; 
	MEM_PAD(0xC); 
	QAngle_t angView; 
	MEM_PAD(0x14); 
	float flAspectRatio; 
	std::uint8_t m_some_flags; //0x0595  
};