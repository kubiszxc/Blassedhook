#pragma once

#include <d3d11.h>

#include "../common.h"

#include "../sdk/datatypes/color.h"
#include "../sdk/datatypes/vector.h"

#include "../../dependencies/imgui/imgui.h"
#include "../../dependencies/imgui/imgui_internal.h"

namespace ImGui
{
	bool ColorEdit4(const char* szLabel, Color_t* pColor, ImGuiColorEditFlags flags = ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoSidePreview | ImGuiColorEditFlags_DisplayHex | ImGuiColorEditFlags_AlphaBar);
}

namespace D
{
	bool Setup(IDXGISwapChain* pSwapChain);
	void Destroy();

	void NewFrame();
	void Render();

	bool OnWndProc(HWND, UINT, WPARAM, LPARAM);

	bool WorldToScreen(const Vector_t& vecOrigin, ImVec2* pvecScreen);

	inline bool bInitialized = false;
	inline ID3D11Device* pDevice = nullptr;
	inline ID3D11DeviceContext* pContext = nullptr;
	inline ID3D11RenderTargetView* pRenderTarget = nullptr;
	inline HWND hWindow = nullptr;
}