#include "hooks.h"
#include "variables.h"
#include "../sdk/interfaces/iswapchaindx11.h"
#include "../sdk/interfaces/iviewrender.h"
#include "../sdk/interfaces/cgameentitysystem.h"
#include "../sdk/interfaces/ccsgoinput.h"
#include "../sdk/interfaces/iinputsystem.h"
#include "../sdk/interfaces/iengineclient.h"
#include "../sdk/interfaces/inetworkclientservice.h"
#include "../sdk/interfaces/iglobalvars.h"
#include "../sdk/interfaces/imaterialsystem.h"
#include "../sdk/interfaces/cgametracemanager.h"
#include "../sdk/interfaces/ipvs.h"
#include "../sdk/datatypes/viewsetup.h"

#include "../sdk/entity.h"
#include "../utilities/memory.h"
#include "../utilities/draw.h"
#include "../features.h"
#include "interfaces.h"
#include "sdk.h"
#include "menu.h"
#include <imgui_impl_dx11.h>
#include <imgui_impl_win32.h>
#include <utilities/inputsystem.h>
#include <iostream>
#include <algorithm>
#include <DirectXMath.h>

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")
#define	FL_ONGROUND				(1 << 0)

bool H::Setup()
{
	if (MH_Initialize() != MH_OK)
	{
		L_PRINT(LOG_ERROR) << CS_XOR("failed to initialize minhook");
		return false;
	}

	L_PRINT(LOG_INFO) << CS_XOR("minhook initialization completed");

	if (!hkPresent.Create(MEM::FindPattern(GAMEOVERLAYRENDERER64_DLL, CS_XOR("48 89 5C 24 ? 48 89 6C 24 ? 56 57 41 54 41 56 41 57 48 83 EC ? 41 8B E8")), reinterpret_cast<void*>(&Present)))
		return false;

	L_PRINT(LOG_INFO) << CS_XOR("\"Present\" hook has been created");

	if (!hkGetMatrixForView.Create(MEM::FindPattern(CLIENT_DLL, CS_XOR("40 53 48 81 EC ? ? ? ? 49 8B C1")), reinterpret_cast<void*>(&GetMatrixForView)))
		return false;

	L_PRINT(LOG_INFO) << CS_XOR("\"GetMatrixForView\" hook has been created");

	if (!hkShowLegs.Create(MEM::FindPattern(CLIENT_DLL, CS_XOR("40 55 53 56 41 56 41 57 48 8D AC 24 ? ? ? ? 48 81 EC ? ? ? ? F2 0F 10 42")), reinterpret_cast<void*>(&ShowLegs)))
		return false;

	L_PRINT(LOG_INFO) << CS_XOR("\"ShowLegs\" hook has been created");

	if (!hkRenderSmoke.Create(MEM::FindPattern(CLIENT_DLL, CS_XOR("48 89 54 24 ? 55 41 54 48 8D AC 24")), reinterpret_cast<void*>(&RenderSmoke)))
		return false;

	L_PRINT(LOG_INFO) << CS_XOR("\"RenderSmoke\" hook has been created");

	if (!hkRenderFlashbang.Create(MEM::FindPattern(CLIENT_DLL, CS_XOR("85 D2 0F 88 ? ? ? ? 48 89 4C 24 ? 55")), reinterpret_cast<void*>(&RenderFlashbang)))
		return false;

	L_PRINT(LOG_INFO) << CS_XOR("\"RenderFlashbang\" hook has been created");

	if (!hkRenderDecals.Create(MEM::FindPattern(CLIENT_DLL, CS_XOR("48 89 5C 24 ? 55 56 57 41 56 41 57 48 83 EC ? 48 8D 05")), reinterpret_cast<void*>(&RenderDecals)))
		return false;

	L_PRINT(LOG_INFO) << CS_XOR("\"RenderDecals\" hook has been created");

	if (!hkScopeOverlay.Create(MEM::FindPattern(CLIENT_DLL, CS_XOR("48 8B C4 53 57 48 83 EC ? 48 8B FA")), reinterpret_cast<void*>(&ScopeOverlay)))
		return false;

	L_PRINT(LOG_INFO) << CS_XOR("\"ScopeOverlay\" hook has been created");

	if (!hkLighting.Create(MEM::FindPattern(SCENESYSTEM_DLL, CS_XOR("48 89 5C 24 ? 48 89 6C 24 ? 48 89 54 24")), reinterpret_cast<void*>(&Lighting)))
		return false;

	L_PRINT(LOG_INFO) << CS_XOR("\"Lightinghk\" hook has been created");

	if (!hkViewModelVector.Create(MEM::FindPattern(CLIENT_DLL, CS_XOR("40 55 53 56 41 56 41 57 48 8B ")), reinterpret_cast<void*>(&ViewModelVector)))
		return false;

	L_PRINT(LOG_INFO) << CS_XOR("\"ViewModelVector\" hook has been created");

	if (!hkSkyBoxObjectDrawArray.Create(MEM::FindPattern(SCENESYSTEM_DLL, CS_XOR("45 85 C9 0F 8E ? ? ? ? 4C 8B DC 55 41 56 49 8D AB ? ? ? ? 48 81 EC ? ? ? ? 49 63 C1 4C 8B F2 48 6B C8")), reinterpret_cast<void*>(&SkyBoxObjectDrawArray)))
		return false;

	L_PRINT(LOG_INFO) << CS_XOR("\"SkyBoxObject\" hook has been created");

	if (!hkCreateMove.Create(MEM::FindPattern(CLIENT_DLL, CS_XOR("48 8B C4 4C 89 40 ? 48 89 48 ? 55 53 41 54")), reinterpret_cast<void*>(&CreateMove)))
		return false;

	L_PRINT(LOG_INFO) << CS_XOR("\"CreateMove\" hook has been created");

	if (!hkMouseInputEnabled.Create(MEM::GetVFunc(I::Input, VTABLE::CLIENT::MOUSEINPUTENABLED), reinterpret_cast<void*>(&MouseInputEnabled)))
		return false;

	L_PRINT(LOG_INFO) << CS_XOR("\"MouseInputEnabled\" hook has been created");

	if (!hkFrameStageNotify.Create(MEM::GetVFunc(I::Client, VTABLE::CLIENT::FRAMESTAGENOTIFY), reinterpret_cast<void*>(&FrameStageNotify)))
		return false;

	L_PRINT(LOG_INFO) << CS_XOR("\"FrameStageNotify\" hook has been created");

	if (!hkLevelInit.Create(MEM::FindPattern(CLIENT_DLL, CS_XOR("40 55 56 41 56 48 8D 6C 24 ? 48 81 EC ? ? ? ? 48 8B 0D")), reinterpret_cast<void*>(&LevelInit)))
		return false;

	L_PRINT(LOG_INFO) << CS_XOR("\"LevelInit\" hook has been created");

	if (!hkLevelShutdown.Create(MEM::FindPattern(CLIENT_DLL, CS_XOR("48 83 EC ? 48 8B 0D ? ? ? ? 48 8D 15 ? ? ? ? 45 33 C9 45 33 C0 48 8B 01 FF 50 ? 48 85 C0 74 ? 48 8B 0D ? ? ? ? 48 8B D0 4C 8B 01 41 FF 50 ? 48 83 C4")), reinterpret_cast<void*>(&LevelShutdown)))
		return false;

	L_PRINT(LOG_INFO) << CS_XOR("\"LevelShutdown\" hook has been created");

	if (!hkOverrideView.Create(MEM::FindPattern(CLIENT_DLL, CS_XOR("48 89 5C 24 ? 48 89 6C 24 ? 48 89 74 24 ? 57 41 56 41 57 48 83 EC ? 48 8B FA E8")), reinterpret_cast<void*>(&OverrideView)))
		return false;

	L_PRINT(LOG_INFO) << CS_XOR("\"OverrideView\" hook has been created");

	if (!hkDrawObject.Create(MEM::FindPattern(SCENESYSTEM_DLL, CS_XOR("48 8B C4 53 57 41 54")), reinterpret_cast<void*>(&DrawObject)))
		return false;

	L_PRINT(LOG_INFO) << CS_XOR("\"DrawObject\" hook has been created");

	if (!hkIsRelativeMouseMode.Create(MEM::GetVFunc(I::InputSystem, VTABLE::INPUTSYSTEM::ISRELATIVEMOUSEMODE), reinterpret_cast<void*>(&IsRelativeMouseMode)))
		return false;

	L_PRINT(LOG_INFO) << CS_XOR("\"IsRelativeMouseMode\" hook has been created");

	return true;
}
constexpr float XM_PI = 3.141592654f;
constexpr float XMConvertToRadians(float fDegrees) noexcept { return fDegrees * (XM_PI / 180.0f); }
constexpr float XMConvertToDegrees(float fRadians) noexcept { return fRadians * (180.0f / XM_PI); }

HRESULT H::Present(IDXGISwapChain* swap_chain, unsigned int sync_interval, unsigned int flags)
{
	const auto oPresent = hkPresent.GetOriginal();

	if (!D::bInitialized) {
		if (D::Setup(swap_chain)) {
			Beep(1000, 200); 
		}
	}

	if (D::bInitialized) {
		F::OnPresent();
	}

	return oPresent(swap_chain, sync_interval, flags);
}

long H::WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if (D::OnWndProc(hWnd, uMsg, wParam, lParam))
		return 1L;

	return ::CallWindowProcW(IPT::pOldWndProc, hWnd, uMsg, wParam, lParam);
}

void H::Destroy()
{
	MH_DisableHook(MH_ALL_HOOKS);
	MH_RemoveHook(MH_ALL_HOOKS);

	MH_Uninitialize();
}

ViewMatrix_t* CS_FASTCALL H::GetMatrixForView(CRenderGameSystem* pRenderGameSystem, IViewRender* pViewRender, ViewMatrix_t* pOutWorldToView, ViewMatrix_t* pOutViewToProjection, ViewMatrix_t* pOutWorldToProjection, ViewMatrix_t* pOutWorldToPixels)
{
	const auto oGetMatrixForView = hkGetMatrixForView.GetOriginal();
	ViewMatrix_t* matResult = oGetMatrixForView(pRenderGameSystem, pViewRender, pOutWorldToView, pOutViewToProjection, pOutWorldToProjection, pOutWorldToPixels);

	SDK::ViewMatrix = *pOutWorldToProjection;
	SDK::CameraPosition = pViewRender->vecOrigin;

	return matResult;
}
void CS_FASTCALL H::ShowLegs(__int64* a1 , __int64* a2, __int64 a3, __int64 a4, __int64 a5)
{
	

	const auto oShowLegs = hkShowLegs.GetOriginal();

	
	if (C::Get<int>(Vars.nRemovals) & REMOVE_LEGS)
		return;


	oShowLegs(a1, a2, a3, a4, a5);
}
void CS_FASTCALL H::RenderSmoke(__int64 a1, __int64 a2, __int64 a3, __int64 a4, __int64 a5, unsigned int* a6)
{
	const auto oRenderSmoke = hkRenderSmoke.GetOriginal();


	if (C::Get<int>(Vars.nRemovals) & REMOVE_SMOKE)
		return;

	oRenderSmoke(a1, a2, a3, a4, a5, a6);
}
void CS_FASTCALL H::RenderFlashbang(__int64 a1, int a2, __int64* a3, __int64 a4, __m128* a5)
{
	const auto oRenderFlashbang = hkRenderFlashbang.GetOriginal();

	if (C::Get<int>(Vars.nRemovals) & REMOVE_FLASHBANG)
		return;

	oRenderFlashbang(a1, a2, a3, a4, a5);

}
void CS_FASTCALL H::RenderDecals(__int64 a1)
{
	const auto oRenderDecals = hkRenderDecals.GetOriginal();

	if (C::Get<int>(Vars.nRemovals) & REMOVE_DECALS)
		return;

	oRenderDecals(a1);
}

void CS_FASTCALL H::ScopeOverlay(__int64 a1, __int64 a2)
{
	static auto oScopeOverlay = hkScopeOverlay.GetOriginal();

	if(C_GET(bool, Vars.dRemoveScopeOverlay))
	return;


	oScopeOverlay(a1, a2);
}


void CS_FASTCALL H::Lighting(void* pLightBinnerGPU, CAggregateSceneObject* pAggregateSceneObject, void* pUnk)
{
	const auto oLighting = hkLighting.GetOriginal();

	if (!pAggregateSceneObject)
		oLighting(pLightBinnerGPU, pAggregateSceneObject, pUnk);

	Color_t color = C_GET(Color_t, Vars.m_colLighting);

	reinterpret_cast<CAggregateSceneObject*>(pAggregateSceneObject)->red = (color.r / 255.f) * (color.a / 64.f);
	reinterpret_cast<CAggregateSceneObject*>(pAggregateSceneObject)->green = (color.g / 255.f) * (color.a / 64.f);
	reinterpret_cast<CAggregateSceneObject*>(pAggregateSceneObject)->blue = (color.b / 255.f) * (color.a / 64.f);
	 
	oLighting(pLightBinnerGPU, pAggregateSceneObject, pUnk);

}
void CS_FASTCALL H::ViewModelVector(__int64 a1, Vector_t viewmodel, float* a3)
{
	const auto oViewModelVector = hkViewModelVector.GetOriginal();

	if (C_GET(bool, Vars.dChangeViewModel)) {
		viewmodel.x = C_GET(float, Vars.fViewModel_x);
		viewmodel.y = C_GET(float, Vars.fViewModel_y);
		viewmodel.z = C_GET(float, Vars.fViewModel_z);
	}
	
	oViewModelVector(a1, viewmodel, a3);

}
void CS_FASTCALL H::SkyBoxObjectDrawArray(__int64 this_ptr, __int64 render, __int64 primitive, int nCount, int RenderFlag, __int64 view_info, __int64 render_stats)
{
	const auto oSkyBoxObjectDrawArray = hkSkyBoxObjectDrawArray.GetOriginal();

	if (!I::Engine->IsConnected() ||
		!I::Engine->IsInGame())
		oSkyBoxObjectDrawArray(this_ptr, render, primitive, nCount, RenderFlag, view_info, render_stats);


	if (nCount > 0) {
		uintptr_t skybox_data_addr = 0x68 * (nCount)+(primitive)-0x50;
		auto SkyBoxData = *(CSkyBoxObjectDesc**)(skybox_data_addr);

		if (SkyBoxData) {
			if (C_GET(bool, Vars.bEnableSkyboxChanger)) {

				
			Color_t c = C_GET(Color_t, Vars.colSkybox);
			Vector_t skycol = Vector_t(
				static_cast<float>(c.r) / 255.f,
				static_cast<float>(c.g) / 255.f,
				static_cast<float>(c.b) / 255.f
			);
			*(Vector_t*)((__int64)SkyBoxData + 0x128) = skycol;



			}
			else {
				*(Vector_t*)((__int64)SkyBoxData + 0x128) = { 1.f , 1.f, 1.f };
			}


		}





	}
	oSkyBoxObjectDrawArray(this_ptr, render, primitive, nCount, RenderFlag, view_info, render_stats);

}
inline float GetDistance(const Vector_t& a, const Vector_t& b)
{
	return (a - b).Length();
}
inline float GetFov(const QAngle_t& viewAngles, const QAngle_t& aimAngles)
{
	QAngle_t delta = aimAngles - viewAngles;

	delta.x = std::remainderf(delta.x, 360.f);
	delta.y = std::remainderf(delta.y, 360.f);

	return std::sqrt(delta.x * delta.x + delta.y * delta.y);
}
constexpr float MAX_DISTANCE = 99999.f; 
   
bool CS_FASTCALL H::CreateMove(CCSGOInput* pInput, int nSlot, CUserCmd* cmd)
{

	const auto oCreateMove = hkCreateMove.GetOriginal();
	const bool bResult = oCreateMove(pInput, nSlot, cmd);

	if (!I::Engine->IsConnected() || !I::Engine->IsInGame())
		return bResult;

	SDK::Cmd = cmd;
	if (SDK::Cmd == nullptr)
		return bResult;

	CBaseUserCmdPB* pBaseCmd = SDK::Cmd->csgoUserCmd.pBaseCmd;
	if (pBaseCmd == nullptr)
		return bResult;

	
	SDK::LocalController = CCSPlayerController::GetLocalPlayerController();
	if (SDK::LocalController == nullptr)
		return bResult;

	SDK::LocalPawn = I::GameResourceService->pGameEntitySystem->Get<C_CSPlayerPawn>(SDK::LocalController->GetPawnHandle());
	if (SDK::LocalPawn == nullptr)
		return bResult;

	if (SDK::LocalPawn->GetFlags() & FL_ONGROUND) {
		cmd->nButtons.nValue &= ~IN_JUMP;
	}

	
	

	
	Vector_t LocalEye = SDK::LocalPawn->GetEyePosition();
	if (!LocalEye.IsValid())
		return bResult;


	

	QAngle_t test;


	
	
	if (C_GET(bool, Vars.bEnableAimbot)) {
		if (cmd->nButtons.nValue & IN_ATTACK) {
			const int nHighestIndex = I::GameResourceService->pGameEntitySystem->GetHighestEntityIndex();
			for (int nIndex = 1; nIndex <= nHighestIndex; nIndex++)
			{
				C_BaseEntity* pEntity = I::GameResourceService->pGameEntitySystem->Get(nIndex);
				if (pEntity == nullptr)
					continue;

				SchemaClassInfoData_t* pClassInfo = nullptr;
				pEntity->GetSchemaClassInfo(&pClassInfo);
				if (pClassInfo == nullptr)
					continue;

				const FNV1A_t uHashedName = FNV1A::Hash(pClassInfo->szName);
				if (uHashedName != FNV1A::HashConst("CCSPlayerController"))
					continue;

				CCSPlayerController* pController = reinterpret_cast<CCSPlayerController*>(pEntity);
				if (!pController)
					continue;

				C_CSPlayerPawn* pPawn = reinterpret_cast<C_CSPlayerPawn*>(I::GameResourceService->pGameEntitySystem->Get(pController->GetPlayerPawnHandle().GetEntryIndex()));
				if (!pPawn)
					continue;


				if (pPawn->GetTeam() == SDK::LocalPawn->GetTeam())
					continue;

				if (pPawn->GetHealth() <= 0)
					continue;



				Vector_t EntityEye =
					pPawn->GetEyePosition();
				if (!EntityEye.IsValid())
					continue;


				float flDistance = GetDistance(LocalEye, EntityEye);
				if (flDistance > MAX_DISTANCE)
					continue;




				//cmd->csgoUserCmd.pBaseCmd->pViewAngles->angValue.x += 52.f;

				QAngle_t test{};
				QAngle_t Angle = test.CalcAngle(LocalEye, EntityEye);

				float flFov = GetFov(cmd->csgoUserCmd.pBaseCmd->pViewAngles->angValue, Angle);
				if (flFov > C_GET(float, Vars.fFovAimbot))
					continue;

				I::Input->SetViewAngle(Angle);

			}
		}
	}
	
	return bResult;
}

bool CS_FASTCALL H::MouseInputEnabled(void* pThisptr)
{
	const auto oMouseInputEnabled = hkMouseInputEnabled.GetOriginal();
	
	if (MENU::bMenuOpened)
		return false;

	return oMouseInputEnabled(pThisptr);
}

void CS_FASTCALL H::FrameStageNotify(void* rcx, int nFrameStage)
{
	const auto oFrameStageNotify = hkFrameStageNotify.GetOriginal();
	F::OnFrameStageNotify(nFrameStage);

	return oFrameStageNotify(rcx, nFrameStage);
}

__int64* CS_FASTCALL H::LevelInit(void* pClientModeShared, const char* szNewMap)
{
	const auto oLevelInit = hkLevelInit.GetOriginal();

	if (I::GlobalVars == nullptr)
		I::GlobalVars = *reinterpret_cast<IGlobalVars**>(MEM::ResolveRelativeAddress(MEM::FindPattern(CLIENT_DLL, CS_XOR("48 89 15 ? ? ? ? 48 89 42")), 0x3, 0x7));

	I::PVS->Set(false);

	return oLevelInit(pClientModeShared, szNewMap);
}

__int64 CS_FASTCALL H::LevelShutdown(void* pClientModeShared)
{
	const auto oLevelShutdown = hkLevelShutdown.GetOriginal();
	I::GlobalVars = nullptr;

	return oLevelShutdown(pClientModeShared);
}
Vector_t CalculateCameraPosition(Vector_t anchorPos, float distance, QAngle_t viewAngles)
{
	float yaw = XMConvertToRadians(viewAngles.y);
	float pitch = XMConvertToRadians(viewAngles.x);

	float x = anchorPos.x + distance * cosf(yaw) * cosf(pitch);
	float y = anchorPos.y + distance * sinf(yaw) * cosf(pitch);
	float z = anchorPos.z + distance * sinf(pitch);

	return Vector_t{ x, y, z };
}
void CS_FASTCALL H::OverrideView(void* pClientModeCSNormal, CViewSetup* pSetup)
{


	const auto oOverrideView = hkOverrideView.GetOriginal();

	if (!I::Engine->IsConnected() || !I::Engine->IsInGame())
		return oOverrideView(pClientModeCSNormal, pSetup);

	SDK::LocalController = CCSPlayerController::GetLocalPlayerController();
	if (SDK::LocalController == nullptr)
		return oOverrideView(pClientModeCSNormal, pSetup);

	SDK::LocalPawn = I::GameResourceService->pGameEntitySystem->Get<C_CSPlayerPawn>(SDK::LocalController->GetPawnHandle());
	if (SDK::LocalPawn == nullptr)
		return oOverrideView(pClientModeCSNormal, pSetup);

	//aspect ratio
/*
	static float flOriginalAspectRatio = pSetup->flAspectRatio;


	int iAspectRatioValue = C_GET(float, Vars.AspectRatioValue);
	if (iAspectRatioValue != 0)
	{
		pSetup->flAspectRatio = static_cast<float>(iAspectRatioValue) / 10.f;
		pSetup->m_some_flags |= 2;
	}
	else
	{
		pSetup->flAspectRatio = flOriginalAspectRatio;
		pSetup->m_some_flags &= ~2;
	}
	*/

	// thirdperson 
	static bool bThirdPersonActive = false;
	static bool bLastBindState = false;
	if (C_GET(bool, Vars.bEnableThirdPerson)) {
		unsigned int bindKey = C_GET(unsigned int, Vars.nBindThirdperson);
		bool bCurrentBindState = (GetAsyncKeyState(bindKey) & 0x8000) != 0;
		if (bCurrentBindState && !bLastBindState) {
			bThirdPersonActive = !bThirdPersonActive;
		}
		bLastBindState = bCurrentBindState;
		
		if (bThirdPersonActive) {
			Vector_t vecFinalEyePos = SDK::LocalPawn->GetEyePosition();
			if (!vecFinalEyePos.IsValid())
				return oOverrideView(pClientModeCSNormal, pSetup);

			QAngle_t angAdjustedCameraViewAngle = I::Input->GetViewAngles();/*Interfaces::m_pInput->m_CurrentMoveData.m_vecViewAngle;*/
			angAdjustedCameraViewAngle.x = -angAdjustedCameraViewAngle.x;
			pSetup->vecOrigin = CalculateCameraPosition(vecFinalEyePos, -(float)165.f, angAdjustedCameraViewAngle); // calculates the camera position based on the view angles, distance and anchor point

			Ray_t ray{};
			GameTrace_t trace{};
			TraceFilter_t filter{ 0x1C3003, SDK::LocalPawn, NULL, 7 };//4
			if (I::GameTraceManager->TraceShape(&ray, vecFinalEyePos, pSetup->vecOrigin, &filter, &trace)) {
				if (trace.DidHitWorld())
				{
					pSetup->vecOrigin = trace.m_vecPosition;
				}
			}

			QAngle_t psetup;
			pSetup->angView = psetup.CalcAngle(pSetup->vecOrigin, vecFinalEyePos).Normalize();
		}
	}
	oOverrideView(pClientModeCSNormal, pSetup);
}


void CS_FASTCALL H::DrawObject(void* pAnimatableSceneObjectDesc, void* pDx11, CMeshData* arrMeshDraw, int nDataCount, void* pSceneView, void* pSceneLayer, void* pUnk, void* pUnk2)
{
	const auto oDrawObject = hkDrawObject.GetOriginal();
	if (!I::Engine->IsConnected() || !I::Engine->IsInGame())
		return oDrawObject(pAnimatableSceneObjectDesc, pDx11, arrMeshDraw, nDataCount, pSceneView, pSceneLayer, pUnk, pUnk2);

	if (SDK::LocalController == nullptr || SDK::LocalPawn == nullptr)
		return oDrawObject(pAnimatableSceneObjectDesc, pDx11, arrMeshDraw, nDataCount, pSceneView, pSceneLayer, pUnk, pUnk2);

	if (!F::OnDrawObject(pAnimatableSceneObjectDesc, pDx11, arrMeshDraw, nDataCount, pSceneView, pSceneLayer, pUnk, pUnk2))
		oDrawObject(pAnimatableSceneObjectDesc, pDx11, arrMeshDraw, nDataCount, pSceneView, pSceneLayer, pUnk, pUnk2);
}

void* H::IsRelativeMouseMode(void* pThisptr, bool bActive)
{
	const auto oIsRelativeMouseMode = hkIsRelativeMouseMode.GetOriginal();

	
	MENU::bMainActive = bActive;

	
	if (MENU::bMenuOpened)
		return oIsRelativeMouseMode(pThisptr, false);

	
	return oIsRelativeMouseMode(pThisptr, bActive);
}