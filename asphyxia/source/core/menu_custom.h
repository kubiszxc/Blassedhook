#pragma once
#include <imgui.h>
#include <string>

namespace custom {
    bool MultiCombo(
        const char* label,
        int* current_flags,
        const char* const items[],
        const int* flags,
        size_t items_count
    )
    {
        std::string preview;

        for (int i = 0; i < items_count; i++)
        {
            if (*current_flags & flags[i])
            {
                if (!preview.empty())
                    preview += ", ";

                preview += items[i];
            }
        }

        if (preview.empty())
            preview = "...";

        bool changed = false;

        if (ImGui::BeginCombo(label, preview.c_str()))
        {
            for (int i = 0; i < items_count; i++)
            {
                bool selected = (*current_flags & flags[i]) != 0;

                if (ImGui::Selectable(items[i], selected, ImGuiSelectableFlags_DontClosePopups))
                {
                    *current_flags ^= flags[i];
                    changed = true;
                }
            }

            ImGui::EndCombo();
        }

        return changed;
    }
    static const char* RemovalsNames[] =
    {
        "Smoke",
        "Flashbang",
        "Decals",
        "Legs"
    };

    static const int RemovalsFlags[] =
    {
        REMOVE_SMOKE,
        REMOVE_FLASHBANG,
        REMOVE_DECALS,
        REMOVE_LEGS
    };
    static const char* FlagsNames[] =
    {
        "money",
        "scoped",
        "defusing",
        "flashed",
        "ping"
        
        
    };

    static const int Flags[] =
    {
        MONEY_VALUE,
        IS_SCOPED,
        IS_DEFUSING,
        IS_FLASHED,
        PING_VALUE
        
    };
    void Theme() {
        ImGuiStyle& style = ImGui::GetStyle();
        ImVec4* colors = style.Colors;


        colors[ImGuiCol_Text] = ImVec4(0.90f, 0.92f, 1.00f, 1.00f);
        colors[ImGuiCol_TextDisabled] = ImVec4(0.50f, 0.55f, 0.70f, 1.00f);

        colors[ImGuiCol_WindowBg] = ImVec4(0.05f, 0.07f, 0.15f, 0.65f);

        colors[ImGuiCol_ChildBg] = ImVec4(0.06f, 0.09f, 0.18f, 0.5f);

        colors[ImGuiCol_PopupBg] = ImVec4(0.07f, 0.10f, 0.20f, 1.00f);


        colors[ImGuiCol_Border] = ImVec4(0.12f, 0.20f, 0.35f, 1.00f);
        colors[ImGuiCol_BorderShadow] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);


        colors[ImGuiCol_FrameBg] = ImVec4(0.10f, 0.15f, 0.28f, 1.00f);
        colors[ImGuiCol_FrameBgHovered] = ImVec4(0.14f, 0.22f, 0.40f, 1.00f);
        colors[ImGuiCol_FrameBgActive] = ImVec4(0.18f, 0.28f, 0.48f, 1.00f);


        colors[ImGuiCol_Tab] = ImVec4(0.08f, 0.12f, 0.22f, 1.00f);
        colors[ImGuiCol_TabHovered] = ImVec4(0.20f, 0.35f, 0.65f, 1.00f);
        colors[ImGuiCol_TabActive] = ImVec4(0.15f, 0.25f, 0.45f, 1.00f);
        colors[ImGuiCol_TabUnfocused] = ImVec4(0.07f, 0.10f, 0.18f, 1.00f);
        colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.10f, 0.15f, 0.28f, 1.00f);


        colors[ImGuiCol_Button] = ImVec4(0.12f, 0.18f, 0.32f, .70f);
        colors[ImGuiCol_ButtonHovered] = ImVec4(0.18f, 0.28f, 0.50f, 1.00f);
        colors[ImGuiCol_ButtonActive] = ImVec4(0.22f, 0.33f, 0.55f, 1.00f);


        colors[ImGuiCol_SliderGrab] = ImVec4(0.30f, 0.50f, 0.90f, 1.00f);
        colors[ImGuiCol_SliderGrabActive] = ImVec4(0.35f, 0.58f, 1.00f, 1.00f);


        colors[ImGuiCol_ScrollbarBg] = ImVec4(0.05f, 0.07f, 0.15f, 1.00f);
        colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.12f, 0.20f, 0.35f, 1.00f);
        colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.16f, 0.26f, 0.45f, 1.00f);
        colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.20f, 0.33f, 0.55f, 1.00f);


        colors[ImGuiCol_TitleBg] = ImVec4(0.08f, 0.12f, 0.22f, 1.00f);
        colors[ImGuiCol_TitleBgActive] = ImVec4(0.12f, 0.20f, 0.38f, 1.00f);
        colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.04f, 0.06f, 0.12f, 1.00f);


        colors[ImGuiCol_Header] = ImVec4(0.12f, 0.18f, 0.32f, 1.00f);
        colors[ImGuiCol_HeaderHovered] = ImVec4(0.18f, 0.28f, 0.50f, 1.00f);
        colors[ImGuiCol_HeaderActive] = ImVec4(0.22f, 0.33f, 0.55f, 1.00f);

        colors[ImGuiCol_Separator] = ImVec4(0.14f, 0.20f, 0.32f, 1.00f);
        colors[ImGuiCol_SeparatorHovered] = ImVec4(0.18f, 0.26f, 0.45f, 1.00f);
        colors[ImGuiCol_SeparatorActive] = ImVec4(0.22f, 0.33f, 0.55f, 1.00f);


        style.WindowRounding = 10.0f;
        style.FrameRounding = 5.0f;
        style.PopupRounding = 5.0f;
        style.ScrollbarRounding = 4.0f;
        style.GrabRounding = 5.0f;
        style.ChildRounding = 13.f;


    }
}