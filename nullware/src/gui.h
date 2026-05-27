#pragma once
#include "imgui.h"
#include "features.h"
#include "memory.h"

namespace gui {
    // Initialize the custom purple/black theme
    void SetupStyle();

    // Render the main menu window
    void Render(Memory& mem, FeatureSettings& settings);

    // Custom styled widgets
    void RenderAimbotTab(FeatureSettings& settings);
    void RenderSpeedTab(FeatureSettings& settings);
    void RenderSettingsTab(FeatureSettings& settings);

    // Helpers
    const char* GetKeybindName(int vkCode);
    bool KeybindButton(const char* label, int& keybind);
}
