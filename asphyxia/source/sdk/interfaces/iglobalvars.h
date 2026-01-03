#pragma once

#include "../../utilities/memory.h"

class IGlobalVars
{
public:
	float flRealTime;   
	int32_t nFrameCount;
	float flFrameTime;  
	float flFrameTime2; 
	int32_t nMaxClients;
	MEM_PAD(0x1C);
	float flFrameTime3;  
	float flCurrentTime; 
	float flCurrentTime2;
	MEM_PAD(0xC);
	int32_t nTickCount;
};
