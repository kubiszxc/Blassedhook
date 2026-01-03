#pragma once

#include "config.h"

using VisualOverlayBox_t = int;
enum EVisualOverlayBox : VisualOverlayBox_t
{
	VISUAL_OVERLAY_BOX_NONE = 0,
	VISUAL_OVERLAY_BOX_FULL,
	VISUAL_OVERLAY_BOX_CORNERS,
	VISUAL_OVERLAY_BOX_MAX
};
using Removals_t = int;
enum eRemovals_t : Removals_t
{
	REMOVE_SMOKE = 1 << 0,
	REMOVE_FLASHBANG = 1 << 1,
	REMOVE_DECALS = 1 << 2,
	REMOVE_LEGS = 1 << 3,

};
using Flags_t = int;
enum eFlags_t : Flags_t
{
	MONEY_VALUE = 1 << 0,
	IS_SCOPED = 1 << 1,
	IS_DEFUSING = 1 << 2,
	IS_FLASHED = 1 << 3,
	PING_VALUE = 1 << 4,
	
	
};

using VisualChamMaterial_t = int;
enum EVisualsChamMaterials : VisualChamMaterial_t
{
	VISUAL_MATERIAL_PRIMARY_WHITE = 0,
	VISUAL_MATERIAL_ILLUMINATE,
	VISUAL_MATERIAL_METTALICK,
	VISUAL_MATERIAL_MAX
};

using MiscDpiScale_t = int;
enum EMiscDpiScale : MiscDpiScale_t
{
	MISC_DPISCALE_DEFAULT = 0,
	MISC_DPISCALE_125,
	MISC_DPISCALE_150,
	MISC_DPISCALE_175,
	MISC_DPISCALE_200,
	MISC_DPISCALE_MAX
};

using MenuAddition_t = unsigned int;
enum EMenuAddition : MenuAddition_t
{
	MENU_ADDITION_NONE = 0U,
	MENU_ADDITION_DIM_BACKGROUND = 1 << 0,
	MENU_ADDITION_BACKGROUND_PARTICLE = 1 << 1,
	MENU_ADDITION_GLOW = 1 << 2,
	MENU_ADDITION_ALL = MENU_ADDITION_DIM_BACKGROUND | MENU_ADDITION_BACKGROUND_PARTICLE | MENU_ADDITION_GLOW
};

struct Variables_t
{
	C_ADD_VARIABLE(Color_t, m_colLighting, Color_t(255, 255, 255, 41));
	C_ADD_VARIABLE(bool, bEsp, false);
	C_ADD_VARIABLE(bool, bEspBox, false);
	C_ADD_VARIABLE(bool, bEspHealthBar, false);
	C_ADD_VARIABLE(bool, bEnableAspectratio, false);
	C_ADD_VARIABLE(int,  AspectRatioValue, 0);
	C_ADD_VARIABLE(bool, bEnableSkyboxChanger, true);
	C_ADD_VARIABLE(bool, bEnablePlayerName, true);
	C_ADD_VARIABLE(bool, bDrawChamsOnRagdoll, false);
	C_ADD_VARIABLE(bool, dRemoveScopeOverlay, false);
	C_ADD_VARIABLE(bool, dChangeViewModel, true);
	C_ADD_VARIABLE(bool, bRenderLocalPlayerChams, true);
	C_ADD_VARIABLE(bool, bVisualChamsWeapons, true);

	
	C_ADD_VARIABLE(bool, bEnableThirdPerson, false);
	C_ADD_VARIABLE(bool, bBhop, false);

	C_ADD_VARIABLE(bool, bEnableAimbot, true);

	C_ADD_VARIABLE(float, fViewModel_x, 0.f);
	C_ADD_VARIABLE(float, fViewModel_y, 0.f);
	C_ADD_VARIABLE(float, fViewModel_z, 0.f);

	C_ADD_VARIABLE(float, fFovAimbot, 30.f);

	C_ADD_VARIABLE(Color_t, colBox, Color_t(255, 255, 255));
	C_ADD_VARIABLE(Color_t, colHealthBar, Color_t(255, 255, 255));
	C_ADD_VARIABLE(Color_t, colSkybox, Color_t(255, 255, 255));

	C_ADD_VARIABLE(bool, bVisualChams, true);
	C_ADD_VARIABLE(int, nVisualChamMaterial, VISUAL_MATERIAL_PRIMARY_WHITE);
	C_ADD_VARIABLE(int, nRemovals, 0);
	C_ADD_VARIABLE(int, nFlags, 0);
	C_ADD_VARIABLE(bool, bVisualChamsIgnoreZ, true);
	C_ADD_VARIABLE(Color_t, colVisualChams, Color_t(0, 255, 0));
	C_ADD_VARIABLE(Color_t, colVisualChamsIgnoreZ, Color_t(255, 0, 0));

	C_ADD_VARIABLE(unsigned int, nMenuKey, VK_INSERT);
	C_ADD_VARIABLE(unsigned int, nPanicKey, VK_END);
	C_ADD_VARIABLE(unsigned int, nBindThirdperson, VK_MBUTTON);
	
	C_ADD_VARIABLE(int, nMenuScale, 100);
	C_ADD_VARIABLE(Color_t, colMenuBg, Color_t(5, 7, 15, 166));
	C_ADD_VARIABLE(Color_t, colMenuBorder, Color_t(18, 32, 56, 255));
	C_ADD_VARIABLE(Color_t, colMenuButton, Color_t(12, 18, 32, 179));
	C_ADD_VARIABLE(Color_t, colMenuButtonHover, Color_t(18, 28, 50, 255));
	C_ADD_VARIABLE(Color_t, colMenuButtonActive, Color_t(22, 33, 55, 255));
	
};

inline Variables_t Vars = {};