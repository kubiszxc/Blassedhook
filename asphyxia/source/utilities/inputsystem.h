#pragma once
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include "../common.h"
#include "../core/config.h"

namespace IPT
{
	using KeyState_t = std::uint8_t;

	enum EKeyState : KeyState_t
	{
		KEY_STATE_NONE,
		KEY_STATE_DOWN,
		KEY_STATE_UP,
		KEY_STATE_RELEASED
	};

	inline HWND hWindow = nullptr;
	inline WNDPROC pOldWndProc = nullptr;
	inline KeyState_t arrKeyState[256] = {};

	bool Setup();
	void Destroy();
	bool OnWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
	bool GetBindState(KeyBind_t& keyBind);

	bool IsHovered(const ImVec2& vecPosition, const ImVec2& vecSize);

	CS_INLINE bool IsKeyDown(const std::uint32_t uButtonCode)
	{
		return arrKeyState[uButtonCode] == KEY_STATE_DOWN;
	}

	CS_INLINE bool IsKeyReleased(const std::uint32_t uButtonCode)
	{
		if (arrKeyState[uButtonCode] == KEY_STATE_RELEASED)
		{
			arrKeyState[uButtonCode] = KEY_STATE_UP;
			return true;
		}

		return false;
	}
}