#include <BNMIncludes.hpp>
#include <GUIInclude.hpp>

namespace {
GUIManager g_guiManager;
}

void InitializeMenu() {
    if (!g_guiManager.Initialized()) {
        g_guiManager.Init(TextAnchor::UpperRight);
    }
    g_guiManager.SetText("https://discord.gg/wWpBfEqAMs");
}

__attribute__((constructor)) void LibMain() {
    BNM_LOG_INFO("🌌 777 GUI LOADING");
    InitializeMenu();
}

