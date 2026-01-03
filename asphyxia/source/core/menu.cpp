#include "menu.h"

#include "variables.h"

#include "interfaces.h"
#include "../sdk/interfaces/iengineclient.h"
#include "../sdk/interfaces/inetworkclientservice.h"
#include "../sdk/interfaces/iglobalvars.h"
#include "../sdk/interfaces/ienginecvar.h"
#include "menu_custom.h"
#include "../utilities/inputsystem.h"
#include <cstdio>
#include <string>
#include <windows.h>

static const char* GetKeyName(unsigned int vk)
{
	if (vk >= 'A' && vk <= 'Z')
		return &"ABCDEFGHIJKLMNOPQRSTUVWXYZ"[vk - 'A'];
	if (vk >= '0' && vk <= '9')
		return &"0123456789"[vk - '0'];
	if (vk == VK_SPACE) return "SPACE";
	if (vk == VK_LBUTTON) return "LMB";
	if (vk == VK_RBUTTON) return "RMB";
	if (vk == VK_MBUTTON) return "MMB";
	if (vk == VK_XBUTTON1) return "X1";
	if (vk == VK_XBUTTON2) return "X2";
	if (vk == VK_INSERT) return "INS";
	if (vk == VK_DELETE) return "DEL";
	if (vk == VK_HOME) return "HOME";
	if (vk == VK_END) return "END";
	if (vk == VK_PRIOR) return "PGUP";
	if (vk == VK_NEXT) return "PGDN";
	return "?";
}

static bool KeyButton(const char* label, unsigned int* key, bool allowMouseButtons = false)
{
	bool pressed = false;
	char buf[64];
	sprintf_s(buf, "%s [%s]", label, GetKeyName(*key));
	
	if (ImGui::Button(buf, ImVec2(150, 0)))
	{
		pressed = true;
	}
	
	if (pressed)
	{
		ImGui::OpenPopup("##keybind");
	}
	
	if (ImGui::BeginPopup("##keybind"))
	{
		ImGui::Text("Press any key...");
		for (int i = 0; i < 256; i++)
		{
			// Запрещаем кнопки мыши если allowMouseButtons = false
			if (!allowMouseButtons && (i == VK_LBUTTON || i == VK_RBUTTON || i == VK_MBUTTON || i == VK_XBUTTON1 || i == VK_XBUTTON2))
				continue;
			if (GetAsyncKeyState(i) & 0x8000)
			{
				*key = i;
				ImGui::CloseCurrentPopup();
				break;
			}
		}
		ImGui::EndPopup();
	}
	
	return pressed;
}

void MENU::Render()
{
    auto& col = C_GET(Color_t, Vars.m_colLighting);

    float base[4];
    col.BaseAlpha(base);

    auto& colSkyBox = C_GET(Color_t, Vars.colSkybox);

    float baseSkyBox[4];
    colSkyBox.BaseAlpha(baseSkyBox);

    if (!bMenuOpened)
        return;

    // Применяем тему с настройками цвета
    ImGuiStyle& style = ImGui::GetStyle();
    ImVec4* colors = style.Colors;
    
    float menuScale = C_GET(int, Vars.nMenuScale) / 100.f;
    
    // Применяем цвета меню
    Color_t colMenuBg = C_GET(Color_t, Vars.colMenuBg);
    Color_t colMenuBorder = C_GET(Color_t, Vars.colMenuBorder);
    Color_t colMenuButton = C_GET(Color_t, Vars.colMenuButton);
    Color_t colMenuButtonHover = C_GET(Color_t, Vars.colMenuButtonHover);
    Color_t colMenuButtonActive = C_GET(Color_t, Vars.colMenuButtonActive);
    
    colors[ImGuiCol_WindowBg] = ImVec4(colMenuBg.r / 255.f, colMenuBg.g / 255.f, colMenuBg.b / 255.f, colMenuBg.a / 255.f);
    colors[ImGuiCol_Border] = ImVec4(colMenuBorder.r / 255.f, colMenuBorder.g / 255.f, colMenuBorder.b / 255.f, colMenuBorder.a / 255.f);
    colors[ImGuiCol_Button] = ImVec4(colMenuButton.r / 255.f, colMenuButton.g / 255.f, colMenuButton.b / 255.f, colMenuButton.a / 255.f);
    colors[ImGuiCol_ButtonHovered] = ImVec4(colMenuButtonHover.r / 255.f, colMenuButtonHover.g / 255.f, colMenuButtonHover.b / 255.f, colMenuButtonHover.a / 255.f);
    colors[ImGuiCol_ButtonActive] = ImVec4(colMenuButtonActive.r / 255.f, colMenuButtonActive.g / 255.f, colMenuButtonActive.b / 255.f, colMenuButtonActive.a / 255.f);
    
    // Применяем масштаб
    style.ScaleAllSizes(menuScale);
    
    ImGui::SetNextWindowSize(ImVec2(800 * menuScale, 560 * menuScale), ImGuiCond_FirstUseEver);
    ImGui::Begin("BLASSEDHOOK", nullptr, ImGuiWindowFlags_NoCollapse);
    {
        static int selectedTab = 0;
        const char* tabs[] = { "Aimbot", "ESP", "Misc", "Menu", "Info" };
        
        // Tab buttons слева (вертикально) - растягиваются на весь уровень
        float windowHeight = ImGui::GetWindowHeight();
        ImGui::BeginChild("##tabs", ImVec2(100 * menuScale, windowHeight - 40 * menuScale), false);
        for (int i = 0; i < IM_ARRAYSIZE(tabs); i++)
        {
            float buttonHeight = (windowHeight - 40 * menuScale) / IM_ARRAYSIZE(tabs);
            if (ImGui::Button(tabs[i], ImVec2(90 * menuScale, buttonHeight - 5 * menuScale)))
                selectedTab = i;
        }
        ImGui::EndChild();
        
        ImGui::SameLine();
        
        // Контент и ESP preview
        ImGui::BeginGroup();
        ImGui::BeginChild("##content", ImVec2(-250 * menuScale, 0), false);
        
        // Aimbot Tab
        if (selectedTab == 0)
        {
            ImGui::Checkbox("Enable Aimbot (M1)", &C_GET(bool, Vars.bEnableAimbot));

            if (C_GET(bool, Vars.bEnableAimbot)) {
                ImGui::SliderFloat("FOV AIMBOT", &C_GET(float, Vars.fFovAimbot), 1.f, 70.f);
            }
        }
        
        // ESP Tab
        if (selectedTab == 1)
        {
            ImGui::Checkbox("Enable Esp", &C_GET(bool, Vars.bEsp));
            if (C_GET(bool, Vars.bEsp))
            {
                ImGui::Checkbox("Box", &C_GET(bool, Vars.bEspBox));
                ImGui::Checkbox("Health Bar", &C_GET(bool, Vars.bEspHealthBar));
                ImGui::Checkbox("Player Name", &C_GET(bool, Vars.bEnablePlayerName));

                ImGui::Separator();

                ImGui::Checkbox("Draw Chams on Ragdoll", &C_GET(bool, Vars.bDrawChamsOnRagdoll));

                ImGui::Checkbox("Visible Chams", &C_GET(bool, Vars.bVisualChams));
                if (C_GET(bool, Vars.bVisualChams))
                    ImGui::ColorEdit4("Visible Color", &C_GET(Color_t, Vars.colVisualChams), picker_flags);

                ImGui::Checkbox("Invisible Chams", &C_GET(bool, Vars.bVisualChamsIgnoreZ));
                if (C_GET(bool, Vars.bVisualChamsIgnoreZ))
                    ImGui::ColorEdit4("Invisible Color", &C_GET(Color_t, Vars.colVisualChamsIgnoreZ), picker_flags);

                ImGui::Combo("Chams Material", &C_GET(int, Vars.nVisualChamMaterial), CS_XOR("Flat\0Glow\0Metallick\0"));

                ImGui::Separator();

                if (C_GET(bool, Vars.bEspBox))
                    ImGui::ColorEdit4("Box Color", &C_GET(Color_t, Vars.colBox), picker_flags);

                if (C_GET(bool, Vars.bEspHealthBar))
                    ImGui::ColorEdit4("Health Bar Color", &C_GET(Color_t, Vars.colHealthBar), picker_flags);
            }
            
            ImGui::Separator();
            
            int& flags = C::Get<int>(Vars.nFlags);
            custom::MultiCombo("Player Flags", &flags, custom::FlagsNames, custom::Flags, IM_ARRAYSIZE(custom::FlagsNames));
        }
        
        // Misc Tab
        if (selectedTab == 2)
        {
            
            ImGui::Separator();
            
            ImGui::Checkbox("Enable ThirdPerson", &C_GET(bool, Vars.bEnableThirdPerson));
            if (C_GET(bool, Vars.bEnableThirdPerson)) {
                KeyButton("ThirdPerson Bind", &C_GET(unsigned int, Vars.nBindThirdperson), true);
            }
            

            ImGui::Checkbox("Remove Scope Overlay", &C_GET(bool, Vars.dRemoveScopeOverlay));

            ImGui::Separator();
           
            ImGui::Checkbox("Change ViewModel", &C_GET(bool, Vars.dChangeViewModel));
            if (C_GET(bool, Vars.dChangeViewModel)) {
                ImGui::SliderFloat("X", &C_GET(float, Vars.fViewModel_x), -15, 25.f);
                ImGui::SliderFloat("Y", &C_GET(float, Vars.fViewModel_y), -15, 25.f);
                ImGui::SliderFloat("Z", &C_GET(float, Vars.fViewModel_z), -15.1, 25.f);
            }

            ImGui::Separator();

            if (ImGui::ColorEdit4("Lighting Color", base))
            {
                col = Color_t::FromBase4(base);
            }
            if (ImGui::ColorEdit4("SkyBox Color", baseSkyBox))
            {
                colSkyBox = Color_t::FromBase4(baseSkyBox);
            }

            ImGui::Separator();
            
            int& removals = C::Get<int>(Vars.nRemovals);
            custom::MultiCombo("Removals", &removals, custom::RemovalsNames, custom::RemovalsFlags, IM_ARRAYSIZE(custom::RemovalsNames));
        }
        
        // Menu Tab
        if (selectedTab == 3)
        {
            ImGui::Text("Menu Settings");
            ImGui::Separator();
            
            // Размер меню
            const char* scaleItems[] = { "100%", "125%", "150%", "175%", "200%" };
            int scaleValues[] = { 100, 125, 150, 175, 200 };
            int currentScale = C_GET(int, Vars.nMenuScale);
            int currentScaleIndex = 0;
            for (int i = 0; i < 5; i++) {
                if (scaleValues[i] == currentScale) {
                    currentScaleIndex = i;
                    break;
                }
            }
            if (ImGui::Combo("Menu Scale", &currentScaleIndex, scaleItems, 5)) {
                C::Get<int>(Vars.nMenuScale) = scaleValues[currentScaleIndex];
            }

            ImGui::Separator();

            // Цвета меню
            ImGui::Text("Menu Colors");
            float menuBg[4];
            Color_t colMenuBg = C_GET(Color_t, Vars.colMenuBg);
            menuBg[0] = colMenuBg.r / 255.f;
            menuBg[1] = colMenuBg.g / 255.f;
            menuBg[2] = colMenuBg.b / 255.f;
            menuBg[3] = colMenuBg.a / 255.f;
            if (ImGui::ColorEdit4("Background Color", menuBg)) {
                C::Get<Color_t>(Vars.colMenuBg) = Color_t((int)(menuBg[0] * 255), (int)(menuBg[1] * 255), (int)(menuBg[2] * 255), (int)(menuBg[3] * 255));
            }
            
            float menuBorder[4];
            Color_t colMenuBorder = C_GET(Color_t, Vars.colMenuBorder);
            menuBorder[0] = colMenuBorder.r / 255.f;
            menuBorder[1] = colMenuBorder.g / 255.f;
            menuBorder[2] = colMenuBorder.b / 255.f;
            menuBorder[3] = colMenuBorder.a / 255.f;
            if (ImGui::ColorEdit4("Border Color", menuBorder)) {
                C::Get<Color_t>(Vars.colMenuBorder) = Color_t((int)(menuBorder[0] * 255), (int)(menuBorder[1] * 255), (int)(menuBorder[2] * 255), (int)(menuBorder[3] * 255));
            }
            
            float menuButton[4];
            Color_t colMenuButton = C_GET(Color_t, Vars.colMenuButton);
            menuButton[0] = colMenuButton.r / 255.f;
            menuButton[1] = colMenuButton.g / 255.f;
            menuButton[2] = colMenuButton.b / 255.f;
            menuButton[3] = colMenuButton.a / 255.f;
            if (ImGui::ColorEdit4("Button Color", menuButton)) {
                C::Get<Color_t>(Vars.colMenuButton) = Color_t((int)(menuButton[0] * 255), (int)(menuButton[1] * 255), (int)(menuButton[2] * 255), (int)(menuButton[3] * 255));
            }
            
            float menuButtonHover[4];
            Color_t colMenuButtonHover = C_GET(Color_t, Vars.colMenuButtonHover);
            menuButtonHover[0] = colMenuButtonHover.r / 255.f;
            menuButtonHover[1] = colMenuButtonHover.g / 255.f;
            menuButtonHover[2] = colMenuButtonHover.b / 255.f;
            menuButtonHover[3] = colMenuButtonHover.a / 255.f;
            if (ImGui::ColorEdit4("Button Hover Color", menuButtonHover)) {
                C::Get<Color_t>(Vars.colMenuButtonHover) = Color_t((int)(menuButtonHover[0] * 255), (int)(menuButtonHover[1] * 255), (int)(menuButtonHover[2] * 255), (int)(menuButtonHover[3] * 255));
            }
            
            float menuButtonActive[4];
            Color_t colMenuButtonActive = C_GET(Color_t, Vars.colMenuButtonActive);
            menuButtonActive[0] = colMenuButtonActive.r / 255.f;
            menuButtonActive[1] = colMenuButtonActive.g / 255.f;
            menuButtonActive[2] = colMenuButtonActive.b / 255.f;
            menuButtonActive[3] = colMenuButtonActive.a / 255.f;
            if (ImGui::ColorEdit4("Button Active Color", menuButtonActive)) {
                C::Get<Color_t>(Vars.colMenuButtonActive) = Color_t((int)(menuButtonActive[0] * 255), (int)(menuButtonActive[1] * 255), (int)(menuButtonActive[2] * 255), (int)(menuButtonActive[3] * 255));
            }

            ImGui::Separator();
            ImGui::Text("Theme System");
            
            // Копирование темы
            if (ImGui::Button("Copy Theme", ImVec2(150 * menuScale, 0))) {
                char themeData[4096];
                Color_t colMenuBg = C_GET(Color_t, Vars.colMenuBg);
                Color_t colMenuBorder = C_GET(Color_t, Vars.colMenuBorder);
                Color_t colMenuButton = C_GET(Color_t, Vars.colMenuButton);
                Color_t colMenuButtonHover = C_GET(Color_t, Vars.colMenuButtonHover);
                Color_t colMenuButtonActive = C_GET(Color_t, Vars.colMenuButtonActive);
                sprintf_s(themeData, "%d|%d,%d,%d,%d|%d,%d,%d,%d|%d,%d,%d,%d|%d,%d,%d,%d|%d,%d,%d,%d",
                    C_GET(int, Vars.nMenuScale),
                    colMenuBg.r, colMenuBg.g, colMenuBg.b, colMenuBg.a,
                    colMenuBorder.r, colMenuBorder.g, colMenuBorder.b, colMenuBorder.a,
                    colMenuButton.r, colMenuButton.g, colMenuButton.b, colMenuButton.a,
                    colMenuButtonHover.r, colMenuButtonHover.g, colMenuButtonHover.b, colMenuButtonHover.a,
                    colMenuButtonActive.r, colMenuButtonActive.g, colMenuButtonActive.b, colMenuButtonActive.a);
                
                if (OpenClipboard(NULL)) {
                    EmptyClipboard();
                    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, strlen(themeData) + 1);
                    if (hMem) {
                        memcpy(GlobalLock(hMem), themeData, strlen(themeData) + 1);
                        GlobalUnlock(hMem);
                        SetClipboardData(CF_TEXT, hMem);
                    }
                    CloseClipboard();
                }
            }
            
            ImGui::SameLine();
            
            // Вставка темы
            if (ImGui::Button("Paste Theme", ImVec2(150 * menuScale, 0))) {
                if (OpenClipboard(NULL)) {
                    HANDLE hData = GetClipboardData(CF_TEXT);
                    if (hData) {
                        char* pszText = static_cast<char*>(GlobalLock(hData));
                        if (pszText) {
                            int scale, r1, g1, b1, a1, r2, g2, b2, a2, r3, g3, b3, a3, r4, g4, b4, a4, r5, g5, b5, a5;
                            if (sscanf_s(pszText, "%d|%d,%d,%d,%d|%d,%d,%d,%d|%d,%d,%d,%d|%d,%d,%d,%d|%d,%d,%d,%d",
                                &scale, &r1, &g1, &b1, &a1, &r2, &g2, &b2, &a2, &r3, &g3, &b3, &a3, &r4, &g4, &b4, &a4, &r5, &g5, &b5, &a5) == 21) {
                                C::Get<int>(Vars.nMenuScale) = scale;
                                C::Get<Color_t>(Vars.colMenuBg) = Color_t(r1, g1, b1, a1);
                                C::Get<Color_t>(Vars.colMenuBorder) = Color_t(r2, g2, b2, a2);
                                C::Get<Color_t>(Vars.colMenuButton) = Color_t(r3, g3, b3, a3);
                                C::Get<Color_t>(Vars.colMenuButtonHover) = Color_t(r4, g4, b4, a4);
                                C::Get<Color_t>(Vars.colMenuButtonActive) = Color_t(r5, g5, b5, a5);
                            }
                            GlobalUnlock(hData);
                        }
                    }
                    CloseClipboard();
                }
            }
        }
        
        // Info Tab
        if (selectedTab == 4)
        {
            ImGui::Text("Version: 1.0 (BETA)");
            ImGui::Separator();
            ImGui::Text("Coders: kubisshvh");
            ImGui::Separator();
            ImGui::Text("Update Date: 03.01.2026");
        }

        ImGui::EndChild();

        ImGui::SameLine();

        // ESP Preview справа (только в вкладке ESP)
        if (selectedTab == 1) {
            ImGui::BeginChild("##esppreview", ImVec2(240 * menuScale, 0), true);
            {
                ImGui::Text("ESP Preview");
                ImGui::Separator();

                ImDrawList* drawList = ImGui::GetWindowDrawList();
                ImVec2 previewPos = ImGui::GetCursorScreenPos();
                float previewWidth = 200.f * menuScale;
                float previewHeight = 350.f * menuScale;
                
                // Фон для превью (темный)
                ImVec2 previewBgMin(previewPos.x + 10 * menuScale, previewPos.y + 10 * menuScale);
                ImVec2 previewBgMax(previewPos.x + 10 * menuScale + previewWidth, previewPos.y + 10 * menuScale + previewHeight);
                drawList->AddRectFilled(previewBgMin, previewBgMax, IM_COL32(15, 15, 15, 255));
                drawList->AddRect(previewBgMin, previewBgMax, IM_COL32(40, 40, 40, 255), 0, 0, 1.f * menuScale);
                
                float boxX = previewPos.x + 60 * menuScale;
                float boxY = previewPos.y + 50 * menuScale;
                float boxW = 80 * menuScale;
                float boxH = 200 * menuScale;
                
                ImVec2 boxMin(boxX, boxY);
                ImVec2 boxMax(boxX + boxW, boxY + boxH);
                
                // Box с обводкой (точно как в игре - три обводки)
                if (C_GET(bool, Vars.bEspBox)) {
                    Color_t colBox = C_GET(Color_t, Vars.colBox);
                    // Внешняя обводка (черная)
                    drawList->AddRect(ImVec2(boxMin.x - 1, boxMin.y - 1), ImVec2(boxMax.x + 1, boxMax.y + 1), IM_COL32(0, 0, 0, 255), 0, 0, 1.f);
                    // Основной бокс
                    drawList->AddRect(boxMin, boxMax, IM_COL32(colBox.r, colBox.g, colBox.b, colBox.a), 0, 0, 1.f);
                    // Внутренняя обводка (черная)
                    drawList->AddRect(ImVec2(boxMin.x + 1, boxMin.y + 1), ImVec2(boxMax.x - 1, boxMax.y - 1), IM_COL32(0, 0, 0, 255), 0, 0, 1.f);
                }
                
                // Health Bar (точно как в игре)
                if (C_GET(bool, Vars.bEspHealthBar)) {
                    const float barX = boxMin.x - 6.0f * menuScale;
                    const float barW = 2.0f * menuScale;
                    
                    ImVec2 bgMin(barX - 1.0f * menuScale, boxMin.y - 1.0f * menuScale);
                    ImVec2 bgMax(barX + barW + 1.0f * menuScale, boxMax.y + 1.0f * menuScale);
                    
                    // HP 50%
                    float healthFrac = 0.5f;
                    float filledHeight = boxH * healthFrac;
                    ImVec2 fillMin(barX, boxMax.y - filledHeight);
                    ImVec2 fillMax(barX + barW, boxMax.y);
                    
                    // Фон бара (черный)
                    drawList->AddRectFilled(bgMin, bgMax, IM_COL32(0, 0, 0, 255));
                    // Заполненная часть
                    Color_t colHealthBar = C_GET(Color_t, Vars.colHealthBar);
                    drawList->AddRectFilled(fillMin, fillMax, IM_COL32(colHealthBar.r, colHealthBar.g, colHealthBar.b, colHealthBar.a));
                    
                    // HP текст на уровне бара (точно как в игре)
                    std::string healthText = "50";
                    ImVec2 healthTextSize = ImGui::CalcTextSize(healthText.c_str());
                    float healthTextX = barX - healthTextSize.x - 3.0f * menuScale;
                    float healthTextY = fillMax.y - healthTextSize.y;
                    // Ограничиваем чтобы не выходил за границы
                    healthTextY = std::max(boxMin.y, std::min(healthTextY, boxMax.y - healthTextSize.y));
                    drawList->AddText(ImVec2(healthTextX, healthTextY), IM_COL32(255, 255, 255, 255), healthText.c_str());
                }
                
                // Player Name (по центру, точно как в игре)
                if (C_GET(bool, Vars.bEnablePlayerName)) {
                    const char* nameText = "Player Name";
                    ImVec2 nameTextSize = ImGui::CalcTextSize(nameText);
                    float nameX = boxMin.x + (boxW - nameTextSize.x) * 0.5f;
                    ImVec2 namePos(nameX, boxMin.y - 12.f * menuScale);
                    drawList->AddText(namePos, IM_COL32(255, 255, 255, 255), nameText);
                }
                
                // Флаги (справа от бокса, точно как в игре)
                int flags = C::Get<int>(Vars.nFlags);
                float flag_offset = 2.f * menuScale;
                
                if (flags & MONEY_VALUE) {
                    const char* flagText = "$5000";
                    ImVec2 flagPos(boxMax.x + 3.f * menuScale, boxMin.y + flag_offset);
                    // Черная тень
                    drawList->AddText(ImVec2(flagPos.x + 1, flagPos.y + 1), IM_COL32(0, 0, 0, 255), flagText);
                    // Основной текст (зеленый)
                    drawList->AddText(flagPos, IM_COL32(3, 255, 0, 255), flagText);
                    flag_offset += 12.f * menuScale;
                }
                if (flags & IS_SCOPED) {
                    const char* flagText = "scoped";
                    ImVec2 flagPos(boxMax.x + 3.f * menuScale, boxMin.y + flag_offset);
                    // Черная тень
                    drawList->AddText(ImVec2(flagPos.x + 1, flagPos.y + 1), IM_COL32(0, 0, 0, 255), flagText);
                    // Основной текст (белый)
                    drawList->AddText(flagPos, IM_COL32(255, 255, 255, 255), flagText);
                    flag_offset += 12.f * menuScale;
                }
                if (flags & IS_DEFUSING) {
                    const char* flagText = "defusing";
                    ImVec2 flagPos(boxMax.x + 3.f * menuScale, boxMin.y + flag_offset);
                    // Черная тень
                    drawList->AddText(ImVec2(flagPos.x + 1, flagPos.y + 1), IM_COL32(0, 0, 0, 255), flagText);
                    // Основной текст (белый)
                    drawList->AddText(flagPos, IM_COL32(255, 255, 255, 255), flagText);
                    flag_offset += 12.f * menuScale;
                }
                if (flags & IS_FLASHED) {
                    const char* flagText = "flashed";
                    ImVec2 flagPos(boxMax.x + 3.f * menuScale, boxMin.y + flag_offset);
                    // Черная тень
                    drawList->AddText(ImVec2(flagPos.x + 1, flagPos.y + 1), IM_COL32(0, 0, 0, 255), flagText);
                    // Основной текст (белый)
                    drawList->AddText(flagPos, IM_COL32(255, 255, 255, 255), flagText);
                    flag_offset += 12.f * menuScale;
                }
                if (flags & PING_VALUE) {
                    const char* flagText = "50ms";
                    ImVec2 flagPos(boxMax.x + 3.f * menuScale, boxMin.y + flag_offset);
                    // Черная тень
                    drawList->AddText(ImVec2(flagPos.x + 1, flagPos.y + 1), IM_COL32(0, 0, 0, 255), flagText);
                    // Основной текст (белый)
                    drawList->AddText(flagPos, IM_COL32(255, 255, 255, 255), flagText);
                }
            }
            ImGui::EndChild();
        } else {
            // Пустое место если не ESP вкладка
            ImGui::BeginChild("##esppreview", ImVec2(240 * menuScale, 0), true);
            ImGui::EndChild();
        }
        ImGui::EndGroup();
        
        // Индикатор растягивания (треугольник/стрелка в правом нижнем углу)
        ImVec2 windowPos = ImGui::GetWindowPos();
        ImVec2 windowSize = ImGui::GetWindowSize();
        ImDrawList* drawList = ImGui::GetWindowDrawList();
        ImVec2 resizeIndicatorPos(windowPos.x + windowSize.x - 20 * menuScale, windowPos.y + windowSize.y - 20 * menuScale);
        
        // Рисуем треугольник
        ImVec2 p1(resizeIndicatorPos.x, resizeIndicatorPos.y + 15 * menuScale);
        ImVec2 p2(resizeIndicatorPos.x + 15 * menuScale, resizeIndicatorPos.y + 15 * menuScale);
        ImVec2 p3(resizeIndicatorPos.x + 15 * menuScale, resizeIndicatorPos.y);
        drawList->AddTriangleFilled(p1, p2, p3, IM_COL32(150, 150, 150, 200));
    }
    ImGui::End();
    
    // Восстанавливаем масштаб
    style.ScaleAllSizes(1.f / menuScale);
}
