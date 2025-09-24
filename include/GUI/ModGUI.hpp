#pragma once

#include <string>
#include <vector>

#include <GUI/Buttons.hpp>
#include <GUI/GUIManager.hpp>
#include <GUI/GUISettings.hpp>
#include <GUIInclude.hpp>
#include <XRInput.hpp>

class ModGUI {
public:
    ModGUI();

    void Init();
    void SetButtons(std::vector<std::vector<Button>>* buttons);
    void Update();
    void Destroy();
    Button* FindButton(const std::string& name);

private:
    void HandleMods();
    void UpdatePagination(std::vector<Button*>* activeButtons);

    GUIManager* gui = nullptr;
    std::vector<std::vector<Button>>* buttonPages = &Buttons::buttons;
    bool cooldown = false;
    float cooldownTime = 0.0f;
    int rainbowIndex = 0;
    float rainbowCooldown = 0.0f;
    int maxPages = 0;
    Button backPage{};
    Button nextPage{};
};

