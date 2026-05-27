#include "gui.h"
#include <cstdio>
#include <string>

// ── Purple/Black Theme ──────────────────────────────────────
void gui::SetupStyle() {
    ImGuiStyle& s = ImGui::GetStyle();
    s.WindowRounding   = 8.0f;
    s.FrameRounding    = 4.0f;
    s.GrabRounding     = 4.0f;
    s.TabRounding      = 4.0f;
    s.ChildRounding    = 4.0f;
    s.PopupRounding    = 4.0f;
    s.ScrollbarRounding= 4.0f;
    s.WindowBorderSize = 1.0f;
    s.FrameBorderSize  = 0.0f;
    s.WindowPadding    = ImVec2(14, 14);
    s.FramePadding     = ImVec2(10, 6);
    s.ItemSpacing      = ImVec2(10, 8);
    s.ItemInnerSpacing = ImVec2(8, 4);
    s.TabBarBorderSize = 0.0f;

    ImVec4* c = s.Colors;
    // Backgrounds
    c[ImGuiCol_WindowBg]       = ImVec4(0.06f, 0.06f, 0.09f, 1.00f);
    c[ImGuiCol_ChildBg]        = ImVec4(0.08f, 0.08f, 0.12f, 1.00f);
    c[ImGuiCol_PopupBg]        = ImVec4(0.08f, 0.08f, 0.12f, 0.96f);
    // Borders
    c[ImGuiCol_Border]         = ImVec4(0.36f, 0.20f, 0.60f, 0.40f);
    c[ImGuiCol_BorderShadow]   = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
    // Frames
    c[ImGuiCol_FrameBg]        = ImVec4(0.12f, 0.10f, 0.18f, 1.00f);
    c[ImGuiCol_FrameBgHovered] = ImVec4(0.22f, 0.16f, 0.35f, 1.00f);
    c[ImGuiCol_FrameBgActive]  = ImVec4(0.30f, 0.20f, 0.50f, 1.00f);
    // Title
    c[ImGuiCol_TitleBg]        = ImVec4(0.05f, 0.04f, 0.08f, 1.00f);
    c[ImGuiCol_TitleBgActive]  = ImVec4(0.14f, 0.08f, 0.24f, 1.00f);
    c[ImGuiCol_TitleBgCollapsed]=ImVec4(0.05f, 0.04f, 0.08f, 0.60f);
    // Tabs
    c[ImGuiCol_Tab]            = ImVec4(0.14f, 0.10f, 0.22f, 1.00f);
    c[ImGuiCol_TabHovered]     = ImVec4(0.40f, 0.24f, 0.68f, 0.90f);
    c[ImGuiCol_TabSelected]    = ImVec4(0.50f, 0.28f, 0.80f, 1.00f);
    c[ImGuiCol_TabDimmed]      = ImVec4(0.10f, 0.08f, 0.16f, 1.00f);
    c[ImGuiCol_TabDimmedSelected]=ImVec4(0.30f, 0.18f, 0.50f, 1.00f);
    // Buttons
    c[ImGuiCol_Button]         = ImVec4(0.20f, 0.12f, 0.36f, 1.00f);
    c[ImGuiCol_ButtonHovered]  = ImVec4(0.36f, 0.22f, 0.60f, 1.00f);
    c[ImGuiCol_ButtonActive]   = ImVec4(0.50f, 0.30f, 0.80f, 1.00f);
    // Headers
    c[ImGuiCol_Header]         = ImVec4(0.20f, 0.12f, 0.36f, 0.80f);
    c[ImGuiCol_HeaderHovered]  = ImVec4(0.36f, 0.22f, 0.60f, 0.80f);
    c[ImGuiCol_HeaderActive]   = ImVec4(0.50f, 0.30f, 0.80f, 1.00f);
    // Slider
    c[ImGuiCol_SliderGrab]     = ImVec4(0.55f, 0.32f, 0.85f, 1.00f);
    c[ImGuiCol_SliderGrabActive]=ImVec4(0.70f, 0.45f, 1.00f, 1.00f);
    // Checkmark
    c[ImGuiCol_CheckMark]      = ImVec4(0.70f, 0.45f, 1.00f, 1.00f);
    // Scrollbar
    c[ImGuiCol_ScrollbarBg]    = ImVec4(0.04f, 0.04f, 0.06f, 0.60f);
    c[ImGuiCol_ScrollbarGrab]  = ImVec4(0.30f, 0.18f, 0.50f, 1.00f);
    c[ImGuiCol_ScrollbarGrabHovered]=ImVec4(0.40f, 0.24f, 0.68f, 1.00f);
    c[ImGuiCol_ScrollbarGrabActive] =ImVec4(0.50f, 0.30f, 0.80f, 1.00f);
    // Separator
    c[ImGuiCol_Separator]      = ImVec4(0.36f, 0.20f, 0.60f, 0.30f);
    c[ImGuiCol_SeparatorHovered]=ImVec4(0.50f, 0.30f, 0.80f, 0.60f);
    c[ImGuiCol_SeparatorActive]= ImVec4(0.60f, 0.40f, 0.90f, 1.00f);
    // Text
    c[ImGuiCol_Text]           = ImVec4(0.92f, 0.90f, 0.96f, 1.00f);
    c[ImGuiCol_TextDisabled]   = ImVec4(0.45f, 0.40f, 0.55f, 1.00f);
    // Resize grip
    c[ImGuiCol_ResizeGrip]     = ImVec4(0.36f, 0.20f, 0.60f, 0.25f);
    c[ImGuiCol_ResizeGripHovered]=ImVec4(0.50f, 0.30f, 0.80f, 0.60f);
    c[ImGuiCol_ResizeGripActive]= ImVec4(0.60f, 0.40f, 0.90f, 0.90f);
}

// ── Keybind Helpers ─────────────────────────────────────────
static bool g_waitingForKey = false;
static int* g_keybindTarget = nullptr;

const char* gui::GetKeybindName(int vk) {
    switch (vk) {
        case VK_LBUTTON:  return "LMB";
        case VK_RBUTTON:  return "RMB";
        case VK_MBUTTON:  return "MMB";
        case VK_XBUTTON1: return "Mouse4";
        case VK_XBUTTON2: return "Mouse5";
        case VK_SHIFT:    return "Shift";
        case VK_CONTROL:  return "Ctrl";
        case VK_MENU:     return "Alt";
        case VK_CAPITAL:  return "CapsLock";
        case VK_TAB:      return "Tab";
        case VK_SPACE:    return "Space";
        default:
            if (vk >= 0x30 && vk <= 0x39) { static char buf[2]; buf[0]='0'+vk-0x30; buf[1]=0; return buf; }
            if (vk >= 0x41 && vk <= 0x5A) { static char buf[2]; buf[0]='A'+vk-0x41; buf[1]=0; return buf; }
            if (vk >= VK_F1 && vk <= VK_F12) { static char buf[4]; snprintf(buf,4,"F%d",vk-VK_F1+1); return buf; }
            return "???";
    }
}

bool gui::KeybindButton(const char* label, int& keybind) {
    bool isThis = (g_waitingForKey && g_keybindTarget == &keybind);
    char btnLabel[128];
    snprintf(btnLabel, sizeof(btnLabel), "%s: [%s]##%s", label, isThis ? "..." : GetKeybindName(keybind), label);

    ImGui::PushStyleColor(ImGuiCol_Button, isThis ? ImVec4(0.6f,0.3f,0.9f,1) : ImVec4(0.2f,0.12f,0.36f,1));
    bool clicked = ImGui::Button(btnLabel, ImVec2(-1, 32));
    ImGui::PopStyleColor();

    if (clicked) { g_waitingForKey = true; g_keybindTarget = &keybind; }

    if (isThis) {
        for (int k = 1; k < 256; k++) {
            if (k == VK_ESCAPE) { if (GetAsyncKeyState(k) & 1) { g_waitingForKey = false; g_keybindTarget = nullptr; return false; } continue; }
            if (GetAsyncKeyState(k) & 1) { keybind = k; g_waitingForKey = false; g_keybindTarget = nullptr; return true; }
        }
    }
    return false;
}

// ── Status bar helper ───────────────────────────────────────
static void DrawStatusIndicator(bool on, const char* text) {
    ImVec4 col = on ? ImVec4(0.30f, 0.85f, 0.45f, 1.0f) : ImVec4(0.55f, 0.20f, 0.20f, 1.0f);
    ImGui::PushStyleColor(ImGuiCol_Text, col);
    ImGui::Bullet();
    ImGui::SameLine();
    ImGui::TextUnformatted(text);
    ImGui::PopStyleColor();
}

// ── Tabs ────────────────────────────────────────────────────
void gui::RenderAimbotTab(FeatureSettings& s) {
    ImGui::Spacing();
    // Enable toggle
    ImGui::PushStyleColor(ImGuiCol_FrameBg, s.aimbotEnabled ? ImVec4(0.25f,0.15f,0.45f,1) : ImVec4(0.12f,0.10f,0.18f,1));
    ImGui::Checkbox("Enable Aimbot", &s.aimbotEnabled);
    ImGui::PopStyleColor();

    ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();

    // Smoothness
    ImGui::Text("Smoothness");
    ImGui::SetNextItemWidth(-1);
    ImGui::SliderFloat("##smooth", &s.aimbotSmoothness, 1.0f, 30.0f, "%.1f");
    if (ImGui::IsItemHovered()) ImGui::SetTooltip("1 = instant lock, higher = smoother movement");

    ImGui::Spacing();

    // FOV
    ImGui::Text("FOV Radius (px)");
    ImGui::SetNextItemWidth(-1);
    ImGui::SliderFloat("##fov", &s.aimbotFov, 20.0f, 800.0f, "%.0f");

    ImGui::Spacing();

    // Target bone
    ImGui::Text("Target Bone");
    const char* bones[] = { "Head", "Torso", "HumanoidRootPart" };
    ImGui::SetNextItemWidth(-1);
    ImGui::Combo("##bone", &s.aimbotTargetBone, bones, IM_ARRAYSIZE(bones));

    ImGui::Spacing();

    // Team check
    ImGui::Checkbox("Team Check", &s.aimbotTeamCheck);

    ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();

    // Keybind
    ImGui::Text("Aim Key");
    KeybindButton("Aim Keybind", s.aimbotKeybind);

    ImGui::Spacing();

    // Status indicators
    ImGui::BeginChild("##aimstatus", ImVec2(-1, 60), ImGuiChildFlags_Borders);
    DrawStatusIndicator(s.aimbotEnabled, s.aimbotEnabled ? "Aimbot ACTIVE" : "Aimbot OFF");
    DrawStatusIndicator(s.aimbotKeyHeld, s.aimbotKeyHeld ? "Key HELD" : "Key Released");
    ImGui::EndChild();
}

void gui::RenderSpeedTab(FeatureSettings& s) {
    ImGui::Spacing();
    ImGui::PushStyleColor(ImGuiCol_FrameBg, s.speedEnabled ? ImVec4(0.25f,0.15f,0.45f,1) : ImVec4(0.12f,0.10f,0.18f,1));
    ImGui::Checkbox("Enable Speed Hack", &s.speedEnabled);
    ImGui::PopStyleColor();

    ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();

    ImGui::Text("Walk Speed");
    ImGui::SetNextItemWidth(-1);
    ImGui::SliderFloat("##speed", &s.speedValue, 0.0f, 200.0f, "%.1f");

    ImGui::Spacing();

    // Preset buttons
    ImGui::Text("Presets");
    float bw = (ImGui::GetContentRegionAvail().x - 30) / 4.0f;
    if (ImGui::Button("16##sp",  ImVec2(bw,30))) s.speedValue = 16.0f;  ImGui::SameLine();
    if (ImGui::Button("32##sp",  ImVec2(bw,30))) s.speedValue = 32.0f;  ImGui::SameLine();
    if (ImGui::Button("60##sp",  ImVec2(bw,30))) s.speedValue = 60.0f;  ImGui::SameLine();
    if (ImGui::Button("100##sp", ImVec2(bw,30))) s.speedValue = 100.0f;

    ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();

    ImGui::BeginChild("##speedstatus", ImVec2(-1, 42), ImGuiChildFlags_Borders);
    DrawStatusIndicator(s.speedEnabled, s.speedEnabled ? "Speed Hack ACTIVE" : "Speed Hack OFF");
    ImGui::EndChild();
}

void gui::RenderSettingsTab(FeatureSettings& s) {
    ImGui::Spacing();
    ImGui::TextColored(ImVec4(0.7f,0.45f,1.0f,1), "Connection Status");
    ImGui::Separator();
    ImGui::Spacing();

    DrawStatusIndicator(s.attached, s.statusText.c_str());

    if (s.dataModel) {
        ImGui::Text("DataModel: 0x%llX", (unsigned long long)s.dataModel);
        ImGui::Text("LocalPlayer: 0x%llX", (unsigned long long)s.localPlayer);
        ImGui::Text("Camera: 0x%llX", (unsigned long long)s.camera);
    }

    ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();
    ImGui::TextColored(ImVec4(0.7f,0.45f,1.0f,1), "Info");
    ImGui::Separator(); ImGui::Spacing();
    ImGui::TextWrapped("Roblox Version: version-9d412f44a6fe4081");
    ImGui::TextWrapped("Toggle menu visibility: INSERT key");

    ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();
    ImGui::TextColored(ImVec4(0.7f,0.45f,1.0f,1), "Credits");
    ImGui::Separator(); ImGui::Spacing();
    ImGui::Text("nullware");
}

// ── Main Render ─────────────────────────────────────────────
void gui::Render(Memory& mem, FeatureSettings& settings) {
    ImGui::SetNextWindowSize(ImVec2(460, 520), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ImVec2(60, 60), ImGuiCond_FirstUseEver);

    ImGuiWindowFlags flags = ImGuiWindowFlags_NoCollapse;

    // Title gradient line via draw list
    ImGui::Begin("nullware", nullptr, flags);

    // Draw an accent line at the top of the window
    ImVec2 wPos = ImGui::GetWindowPos();
    ImVec2 wSize = ImGui::GetWindowSize();
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImU32 gradL = IM_COL32(120, 60, 200, 255);
    ImU32 gradR = IM_COL32(180, 100, 255, 255);
    dl->AddRectFilledMultiColor(
        ImVec2(wPos.x, wPos.y),
        ImVec2(wPos.x + wSize.x, wPos.y + 3),
        gradL, gradR, gradR, gradL
    );

    // Tabs
    if (ImGui::BeginTabBar("##tabs", ImGuiTabBarFlags_Reorderable)) {
        if (ImGui::BeginTabItem("Aimbot")) {
            RenderAimbotTab(settings);
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Speed")) {
            RenderSpeedTab(settings);
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Settings")) {
            RenderSettingsTab(settings);
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }

    ImGui::End();
}
