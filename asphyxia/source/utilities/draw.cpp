#include "draw.h"

#include "../core/variables.h"
#include "../core/sdk.h"

#include "math.h"
#include "crt.h"
#include "easing.h"

#include "../../dependencies/imgui/imgui_impl_dx11.h"
#include "../../dependencies/imgui/imgui_impl_win32.h"

#include "../../resources/fa_solid_900.h"
#include "../../resources/font_awesome_5.h"

#include "sdk/entity.h"


#include "../core/interfaces.h"
#include "../sdk/interfaces/iinputsystem.h"
#include "../sdk/interfaces/cgameentitysystem.h"
#include "../core/menu.h"

#include "../core/hooks.h"
#include "inputsystem.h"

bool D::Setup(IDXGISwapChain* pSwapChain)
{
    if (bInitialized) return true;

    if (FAILED(pSwapChain->GetDevice(__uuidof(ID3D11Device), (void**)&pDevice)))
        return false;

    pDevice->GetImmediateContext(&pContext);

    DXGI_SWAP_CHAIN_DESC desc;
    pSwapChain->GetDesc(&desc);
    hWindow = desc.OutputWindow;

    ID3D11Texture2D* pBackBuffer = nullptr;
    pSwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&pBackBuffer);
    if (pBackBuffer) {
        pDevice->CreateRenderTargetView(pBackBuffer, NULL, &pRenderTarget);
        pBackBuffer->Release();
    }

    if (!pRenderTarget) return false;

    ImGui::CreateContext();
    ImGui_ImplWin32_Init(hWindow);
    ImGui_ImplDX11_Init(pDevice, pContext);

    ImGui::GetIO().Fonts->AddFontDefault();
    ImGui::GetIO().Fonts->Build();
   

    bInitialized = true;
    return true;
}

void D::NewFrame()
{
    ImGuiIO& io = ImGui::GetIO();

    io.MouseDrawCursor = MENU::bMenuOpened;   
    io.ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;

    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();
    
}

void D::Render()
{
    ImGui::Render();
    
    pContext->OMSetRenderTargets(1, &pRenderTarget, NULL);
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
}

void D::Destroy()
{
    if (!bInitialized) return;

    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

    if (pRenderTarget) { pRenderTarget->Release(); pRenderTarget = nullptr; }
    if (pContext) { pContext->Release(); pContext = nullptr; }
    if (pDevice) { pDevice->Release(); pDevice = nullptr; }

    bInitialized = false;
}

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
bool D::OnWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    if (!bInitialized)
        return false; 
    IPT::OnWndProc(hWnd, uMsg, wParam, lParam); 

    if (IPT::IsKeyReleased(C_GET(unsigned int, Vars.nMenuKey)) & 1)
    {

        MENU::bMenuOpened = !MENU::bMenuOpened;


        const auto oIsRelativeMouseMode = H::hkIsRelativeMouseMode.GetOriginal();
        oIsRelativeMouseMode(I::InputSystem, MENU::bMenuOpened ? false : MENU::bMainActive);
    }

    return ImGui_ImplWin32_WndProcHandler(hWnd, uMsg, wParam, lParam) || MENU::bMenuOpened;
}
bool D::WorldToScreen(const Vector_t& vecOrigin, ImVec2* pvecScreen)
{
	const float flWidth = SDK::ViewMatrix[3][0] * vecOrigin.x + SDK::ViewMatrix[3][1] * vecOrigin.y + SDK::ViewMatrix[3][2] * vecOrigin.z + SDK::ViewMatrix[3][3];

	if (flWidth < 0.001f)
		return false;

	const float flInverse = 1.0f / flWidth;
	pvecScreen->x = (SDK::ViewMatrix[0][0] * vecOrigin.x + SDK::ViewMatrix[0][1] * vecOrigin.y + SDK::ViewMatrix[0][2] * vecOrigin.z + SDK::ViewMatrix[0][3]) * flInverse;
	pvecScreen->y = (SDK::ViewMatrix[1][0] * vecOrigin.x + SDK::ViewMatrix[1][1] * vecOrigin.y + SDK::ViewMatrix[1][2] * vecOrigin.z + SDK::ViewMatrix[1][3]) * flInverse;

	const ImVec2 vecDisplaySize = ImGui::GetIO().DisplaySize;
	pvecScreen->x = (vecDisplaySize.x * 0.5f) + (pvecScreen->x * vecDisplaySize.x) * 0.5f;
	pvecScreen->y = (vecDisplaySize.y * 0.5f) - (pvecScreen->y * vecDisplaySize.y) * 0.5f;
	return true;
}

bool ImGui::ColorEdit4(const char* szLabel, Color_t* pColor, ImGuiColorEditFlags flags)
{
    float arrColor[4];
    pColor->BaseAlpha(arrColor);

    if (ColorEdit4(szLabel, &arrColor[0], flags))
    {
        *pColor = Color_t::FromBase4(arrColor);
        return true;
    }

    return false;
}