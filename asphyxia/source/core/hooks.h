#pragma once

#include <d3d11.h>
#include <dxgi1_2.h>

#include "../utilities/detourhook.h"
#include "../sdk/datatypes/matrix.h"

#include <format>

namespace VTABLE
{
	namespace D3D
	{
		enum
		{
			PRESENT = 8U,
			RESIZEBUFFERS = 13U,
			RESIZEBUFFERS_CSTYLE = 39U,
		};
	}

	namespace DXGI
	{
		enum
		{
			CREATESWAPCHAIN = 10U,
		};
	}

	namespace CLIENT
	{
		enum
		{
			CREATEMOVE = 21U,
			MOUSEINPUTENABLED = 19U,
			FRAMESTAGENOTIFY = 36U,
		};
	}

	namespace INPUT
	{
		enum
		{
			VALID_VIEWANGLE = 7U,
		};
	}

	namespace INPUTSYSTEM
	{
		enum
		{
			ISRELATIVEMOUSEMODE = 76U,
		};
	}
}

class CRenderGameSystem;
class IViewRender;
class CCSGOInput;
class CViewSetup;
class CUserCmd;
class CMeshData;
class CSkyBoxObjectDesc;
class CAggregateSceneObject;
class c_aggregate_object_array;
class C_PostProcessingVolume;

namespace H
{
	bool Setup();
	void Destroy();

	HRESULT Present(IDXGISwapChain*, unsigned int, unsigned int);
	long CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
	ViewMatrix_t* CS_FASTCALL GetMatrixForView(CRenderGameSystem*, IViewRender*, ViewMatrix_t*, ViewMatrix_t*, ViewMatrix_t*, ViewMatrix_t*);
	
	void CS_FASTCALL SkyBoxObjectDrawArray(__int64, __int64, __int64, int, int, __int64, __int64 );
	void CS_FASTCALL ShowLegs(__int64*, __int64*, __int64, __int64, __int64);
	void CS_FASTCALL RenderSmoke(__int64, __int64, __int64, __int64, __int64, unsigned int*);
	void CS_FASTCALL RenderFlashbang(__int64, int, __int64*, __int64, __m128*);
	void CS_FASTCALL RenderDecals(__int64);
	void CS_FASTCALL ScopeOverlay(__int64, __int64);
	void CS_FASTCALL Lighting(void*, CAggregateSceneObject*, void*);
	void CS_FASTCALL DrawAggregateSceneObject(void*, void*, c_aggregate_object_array*);
	void CS_FASTCALL ViewModelVector(__int64, Vector_t, float*);
	bool CS_FASTCALL CreateMove(CCSGOInput*, int, CUserCmd*);
	bool CS_FASTCALL MouseInputEnabled(void*);
	
	void* IsRelativeMouseMode(void*, bool);
	void CS_FASTCALL FrameStageNotify(void*, int);
	void CS_FASTCALL OverrideView(void*, CViewSetup*);
	void CS_FASTCALL DrawObject(void*, void*, CMeshData*, int, void*, void*, void*, void*);

	__int64* CS_FASTCALL LevelInit(void*, const char*);
	__int64  CS_FASTCALL LevelShutdown(void*);

	inline CBaseHookObject<decltype(&GetMatrixForView)> hkGetMatrixForView = {};
	inline CBaseHookObject<decltype(&RenderSmoke)> hkRenderSmoke = {};
	inline CBaseHookObject<decltype(&RenderFlashbang)> hkRenderFlashbang = {};
	inline CBaseHookObject<decltype(&RenderDecals)> hkRenderDecals = {};
	inline CBaseHookObject<decltype(&ScopeOverlay)> hkScopeOverlay = {};
	inline CBaseHookObject<decltype(&DrawAggregateSceneObject)> hkDrawAggregateSceneObject = {};
	inline CBaseHookObject<decltype(&ViewModelVector)> hkViewModelVector = {};
	inline CBaseHookObject<decltype(&Lighting)> hkLighting = {};
	inline CBaseHookObject<decltype(&ShowLegs)> hkShowLegs = {};
	inline CBaseHookObject<decltype(&SkyBoxObjectDrawArray)> hkSkyBoxObjectDrawArray = {};
	inline CBaseHookObject<decltype(&CreateMove)> hkCreateMove = {};
	inline CBaseHookObject<decltype(&MouseInputEnabled)> hkMouseInputEnabled = {};
	inline CBaseHookObject<decltype(&IsRelativeMouseMode)> hkIsRelativeMouseMode = {};
	inline CBaseHookObject<decltype(&FrameStageNotify)> hkFrameStageNotify = {};
	inline CBaseHookObject<decltype(&LevelInit)> hkLevelInit = {};
	inline CBaseHookObject<decltype(&LevelShutdown)> hkLevelShutdown = {};
	inline CBaseHookObject<decltype(&OverrideView)> hkOverrideView = {};
	inline CBaseHookObject<decltype(&DrawObject)> hkDrawObject = {};
	inline CBaseHookObject<decltype(&Present)> hkPresent = {};

	inline ID3D11Device* Device = nullptr;
	inline ID3D11DeviceContext* DeviceContext = nullptr;
	inline HWND Window = nullptr;
}