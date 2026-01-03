#pragma once

#include "../../utilities/memory.h"

enum EClientFrameStage : int
{
	FRAME_UNDEFINED = -1,
	FRAME_START,
	FRAME_NET_UPDATE_START,
	FRAME_NET_UPDATE_POSTDATAUPDATE_START,
	FRAME_NET_UPDATE_POSTDATAUPDATE_END,
	FRAME_NET_UPDATE_END,
	FRAME_RENDER_START,
	FRAME_RENDER_END,
	FRAME_NET_FULL_FRAME_UPDATE_ON_REMOVE
};

class IEngineClient
{
public:
	int GetMaxClients()
	{
		return MEM::CallVFunc<int, 34U>(this);
	}

	bool IsInGame()
	{
		return MEM::CallVFunc<bool, 35U>(this);
	}

	bool IsConnected()
	{
		return MEM::CallVFunc<bool, 36U>(this);
	}

	int GetLocalPlayer()
	{
		int nIndex = -1;

		MEM::CallVFunc<void, 53U>(this, std::ref(nIndex), 0);

		return nIndex + 1;
	}

	const char* GetLevelName()
	{
		return MEM::CallVFunc<const char*, 58U>(this);
	}

	const char* GetLevelNameShort()
	{
		return MEM::CallVFunc<const char*, 59U>(this);
	}

	const char* GetProductVersionString()
	{
		return MEM::CallVFunc<const char*, 84U>(this);
	}
};
