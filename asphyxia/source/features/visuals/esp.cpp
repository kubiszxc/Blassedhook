#include <vector>
#include <algorithm>

#include "../../sdk/entity.h"
#include "../../sdk/interfaces/cgameentitysystem.h"
#include "../../sdk/interfaces/iengineclient.h"
#include "../../sdk/interfaces/cgametracemanager.h"

#include "../../core/sdk.h"
#include "../../core/menu.h"
#include "../../core/variables.h"

#include "../../utilities/log.h"
#include "../../utilities/inputsystem.h"
#include "../../utilities/draw.h"

#include "../visuals.h"
#include "esp.h"
void test_crosshair() {
	ImGuiIO& io = ImGui::GetIO();
	ImDrawList* draw = ImGui::GetForegroundDrawList();

	ImVec2 center = ImVec2(
		io.DisplaySize.x * 0.5f,
		io.DisplaySize.y * 0.5f
	);

	float gap = 125.f;
	float size = 125.f;

	draw->AddLine({ center.x - size - gap, center.y },
		{ center.x - gap, center.y }, ImColor(255, 255, 255), 1.5f);

	draw->AddLine({ center.x + gap, center.y },
		{ center.x + size + gap, center.y }, ImColor(255, 255, 255), 1.5f);

	draw->AddLine({ center.x, center.y - size - gap },
		{ center.x, center.y - gap }, ImColor(255, 255, 255), 1.5f);

	draw->AddLine({ center.x, center.y + gap },
		{ center.x, center.y + size + gap }, ImColor(255, 255, 255), 1.5f);
}
enum e_bones {
	BONE_SPINE = 0x1,
	BONE_SPINE1 = 0x2,
	BONE_SPINE2 = 0x3,
	BONE_SPINE3 = 0x4,
	BONE_NECK = 0x5,
	BONE_HEAD = 0x6,
	BONE_LEFT_UPPER_ARM = 0x8,
	BONE_LEFT_LOWER_ARM = 0x9,
	BONE_LEFT_ARM = 0xA,
	BONE_RIGHT_UPPER_ARM = 0xD,
	BONE_RIGHT_LOWER_ARM = 0xE,
	BONE_RIGHT_ARM = 0xF,
	BONE_LEFT_UPPER_LEG = 0x16,
	BONE_LEFT_LOWER_LEG = 0x17,
	BONE_LEFT_ANKLE = 0x18,
	BONE_RIGHT_UPPER_LEG = 0x19,
	BONE_RIGHT_LOWER_LEG = 0x1A,
	BONE_RIGHT_ANKLE = 0x1B,
};

using namespace F::VISUALS;

bool GetEntityBoundingBox(C_CSPlayerPawn* pEntity, ImVec4* pVecOut)
{
	CCollisionProperty* pCollision = pEntity->GetCollision();
	if (pCollision == nullptr)
		return false;

	CGameSceneNode* pGameSceneNode = pEntity->GetGameSceneNode();
	if (pGameSceneNode == nullptr)
		return false;

	CTransform nodeToWorldTransform = pGameSceneNode->GetNodeToWorld();
	const Matrix3x4_t matTransform = nodeToWorldTransform.quatOrientation.ToMatrix(nodeToWorldTransform.vecPosition);

	const Vector_t vecMins = pCollision->GetMins();
	const Vector_t vecMaxs = pCollision->GetMaxs();

	pVecOut->x = pVecOut->y = std::numeric_limits<float>::max();
	pVecOut->z = pVecOut->w = -std::numeric_limits<float>::max();

	for (int i = 0; i < 8; ++i)
	{
		const Vector_t vecPoint{
			i & 1 ? vecMaxs.x : vecMins.x,
			i & 2 ? vecMaxs.y : vecMins.y,
			i & 4 ? vecMaxs.z : vecMins.z
		};

		ImVec2 vecScreen;
		if (!D::WorldToScreen(vecPoint.Transform(matTransform), &vecScreen))
			return false;

		pVecOut->x = MATH::Min(pVecOut->x, vecScreen.x);
		pVecOut->y = MATH::Min(pVecOut->y, vecScreen.y);
		pVecOut->z = MATH::Max(pVecOut->z, vecScreen.x);
		pVecOut->w = MATH::Max(pVecOut->w, vecScreen.y);
	}

	return true;
}

void ESP::Render(ImFont* font)
{
	ImGuiIO& io = ImGui::GetIO();
	ImVec2 center = ImVec2(
		io.DisplaySize.x * 0.5f,
		io.DisplaySize.y * 0.5f
	);

	if (!C_GET(bool, Vars.bEsp))
		return;
	ImGui::PushFont(font);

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

		int PlayerMoney = (pController->GetPlayerMoney()) ? pController->GetPlayerMoney()->m_iAccount() : 0;

		if (SDK::LocalPawn == nullptr)
			continue;

		if (pPawn->GetTeam() == SDK::LocalPawn->GetTeam())
			continue;

		if (pPawn->GetHealth() <= 0)
			continue;

		ImVec4 box;
		if (!GetEntityBoundingBox(pPawn, &box))
			continue;

		ImVec2 boxMin(box.x, box.y);
		ImVec2 boxMax(box.z, box.w);

		float width = box.z - box.x;
		float height = box.w - box.y;
		
		if(C_GET(bool, Vars.bEnablePlayerName)) {
			const char* pPlayerName = pController->GetPlayerName();
			if (pPlayerName != nullptr) {
				ImVec2 textSize = ImGui::CalcTextSize(pPlayerName);
				float centerX = boxMin.x + (width - textSize.x) * 0.5f;
				ImGui::GetBackgroundDrawList()->AddText(ImVec2(centerX, boxMin.y - 12.f), ImColor(255, 255, 255), pPlayerName);
			}
		}

		//if (C_GET(bool, Vars.bEnableAimbot)) ImGui::GetBackgroundDrawList()->AddCircle(center, C_GET(float, Vars.fFovAimbot * 2), ImColor(255, 255, 255));
		
		//draw flags (как в ESP Preview - с тенями и правильным форматированием)
		int flags = C::Get<int>(Vars.nFlags);
		float flag_offset = 2.f;
		
		if ((flags & MONEY_VALUE) != 0) {
			std::string moneyText = "$" + std::to_string(PlayerMoney);
			ImVec2 flagPos(boxMax.x + 3.f, boxMin.y + flag_offset);
			// Черная тень
			ImGui::GetBackgroundDrawList()->AddText(ImVec2(flagPos.x + 1, flagPos.y + 1), ImColor(0, 0, 0, 255), moneyText.c_str());
			// Основной текст (зеленый)
			ImGui::GetBackgroundDrawList()->AddText(flagPos, ImColor(3, 255, 0, 255), moneyText.c_str());
			flag_offset += 12.f;
		}
		
		if ((flags & IS_SCOPED) != 0 && pPawn->IsScoped()) {
			const char* flagText = "scoped";
			ImVec2 flagPos(boxMax.x + 3.f, boxMin.y + flag_offset);
			// Черная тень
			ImGui::GetBackgroundDrawList()->AddText(ImVec2(flagPos.x + 1, flagPos.y + 1), ImColor(0, 0, 0, 255), flagText);
			// Основной текст (белый)
			ImGui::GetBackgroundDrawList()->AddText(flagPos, ImColor(255, 255, 255, 255), flagText);
			flag_offset += 12.f;
		}

		if ((flags & IS_DEFUSING) != 0 && pPawn->IsDefusing()) {
			const char* flagText = "defusing";
			ImVec2 flagPos(boxMax.x + 3.f, boxMin.y + flag_offset);
			// Черная тень
			ImGui::GetBackgroundDrawList()->AddText(ImVec2(flagPos.x + 1, flagPos.y + 1), ImColor(0, 0, 0, 255), flagText);
			// Основной текст (белый)
			ImGui::GetBackgroundDrawList()->AddText(flagPos, ImColor(255, 255, 255, 255), flagText);
			flag_offset += 12.f;
		}
		
		if ((flags & IS_FLASHED) != 0 && pPawn->GetFlashDuration() > 0.f) {
			const char* flagText = "flashed";
			ImVec2 flagPos(boxMax.x + 3.f, boxMin.y + flag_offset);
			// Черная тень
			ImGui::GetBackgroundDrawList()->AddText(ImVec2(flagPos.x + 1, flagPos.y + 1), ImColor(0, 0, 0, 255), flagText);
			// Основной текст (белый)
			ImGui::GetBackgroundDrawList()->AddText(flagPos, ImColor(255, 255, 255, 255), flagText);
			flag_offset += 12.f;
		}
		
		if ((flags & PING_VALUE) != 0) {
			std::string pingText = std::to_string(pController->GetPing()) + "ms";
			ImVec2 flagPos(boxMax.x + 3.f, boxMin.y + flag_offset);
			// Черная тень
			ImGui::GetBackgroundDrawList()->AddText(ImVec2(flagPos.x + 1, flagPos.y + 1), ImColor(0, 0, 0, 255), pingText.c_str());
			// Основной текст (белый)
			ImGui::GetBackgroundDrawList()->AddText(flagPos, ImColor(255, 255, 255, 255), pingText.c_str());
		}
		
		
		
		

		if (C_GET(bool, Vars.bEspBox))
		{
			ImGui::GetBackgroundDrawList()->AddRect(ImVec2(box.x, box.y) + ImVec2(1, 1), ImVec2(box.z, box.w) - ImVec2(1, 1), ImColor(0, 0, 0, 255));
			ImGui::GetBackgroundDrawList()->AddRect(ImVec2(box.x, box.y), ImVec2(box.z, box.w), ImColor(ImVec4(C_GET(Color_t, Vars.colBox).r, C_GET(Color_t, Vars.colBox).g, C_GET(Color_t, Vars.colBox).b, C_GET(Color_t, Vars.colBox).a)));
			ImGui::GetBackgroundDrawList()->AddRect(ImVec2(box.x, box.y) - ImVec2(1, 1), ImVec2(box.z, box.w) + ImVec2(1, 1), ImColor(0, 0, 0, 255));
		}

		if (C_GET(bool, Vars.bEspHealthBar))
		{
			const int maxHealth = std::max(1, pPawn->GetMaxHealth());
			const int health = std::clamp(pPawn->GetHealth(), 0, maxHealth);

			const float barHeight = boxMax.y - boxMin.y;
			const float healthFrac = (float)health / (float)maxHealth;
			const float filledHeight = barHeight * healthFrac;

			const float barX = boxMin.x - 6.0f;
			const float barW = 2.0f;

			ImVec2 bgMin(barX - 1.0f, boxMin.y - 1.0f);
			ImVec2 bgMax(barX + barW + 1.0f, boxMax.y + 1.0f);

			ImVec2 fillMin(barX, boxMax.y - filledHeight);
			ImVec2 fillMax(barX + barW, boxMax.y);

			ImGui::GetBackgroundDrawList()->AddRectFilled(bgMin, bgMax, IM_COL32(0, 0, 0, 255));
			ImGui::GetBackgroundDrawList()->AddRectFilled(fillMin, fillMax, IM_COL32(C_GET(Color_t, Vars.colHealthBar).r, C_GET(Color_t, Vars.colHealthBar).g, C_GET(Color_t, Vars.colHealthBar).b, C_GET(Color_t, Vars.colHealthBar).a));
			
			// Draw health text on bar - на уровне текущего HP (как в превью)
			std::string healthText = std::to_string(health);
			ImVec2 healthTextSize = ImGui::CalcTextSize(healthText.c_str());
			float healthTextX = barX - healthTextSize.x - 3.0f;
			// Размещаем текст на уровне текущего HP (fillMax.y - это низ заполненной части бара, это и есть уровень HP)
			float healthTextY = fillMax.y - healthTextSize.y;
			// Ограничиваем, чтобы текст не выходил за границы бара
			healthTextY = std::max(boxMin.y, std::min(healthTextY, boxMax.y - healthTextSize.y));
			ImGui::GetBackgroundDrawList()->AddText(ImVec2(healthTextX, healthTextY), ImColor(255, 255, 255), healthText.c_str());
		}
	}
	if (C_GET(bool, Vars.dRemoveScopeOverlay) && SDK::LocalPawn != nullptr && SDK::LocalPawn->IsScoped() && I::Engine->IsConnected() && I::Engine->IsInGame()) test_crosshair();



	ImGui::PopFont();
}