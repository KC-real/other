#include <algorithm>
#include <chrono>
#include <cmath>
#include <string>
#include <vector>

#include <BNMIncludes.hpp>
#include <GUI/ModGUI.hpp>

namespace {
constexpr int kButtonsPerPage = 8;
float NowSeconds() {
    using namespace std::chrono;
    return duration_cast<duration<float>>(steady_clock::now().time_since_epoch()).count();
}
}

ModGUI::ModGUI() {
    backPage.name = "Previous Page";
    backPage.type = "button";
    backPage.method = []() { GUISettings::pageIndex--; };

    nextPage.name = "Next Page";
    nextPage.type = "button";
    nextPage.method = []() { GUISettings::pageIndex++; };
}

void ModGUI::Init() {
    if (gui != nullptr) {
        return;
    }

    gui = new GUIManager();
    gui->Init(TextAnchor::UpperRight);
    BNM_LOG_INFO("GUI initialized.");
}

void ModGUI::SetButtons(std::vector<std::vector<Button>>* buttons) {
    if (buttons != nullptr) {
        buttonPages = buttons;
    }
}

void ModGUI::Destroy() {
    if (gui == nullptr) {
        return;
    }

    gui->Destroy();
    delete gui;
    gui = nullptr;
}

Button* ModGUI::FindButton(const std::string& name) {
    if (buttonPages == nullptr) {
        return nullptr;
    }

    for (auto& page : *buttonPages) {
        for (auto& button : page) {
            if (button.name == name) {
                return &button;
            }
        }
    }

    return nullptr;
}

void ModGUI::HandleMods() {
    if (buttonPages == nullptr) {
        return;
    }

    for (auto& page : *buttonPages) {
        for (auto& button : page) {
            if (button.enabled && button.method) {
                button.method();
            }
        }
    }
}

void ModGUI::UpdatePagination(std::vector<Button*>* activeButtons) {
    activeButtons->clear();

    if (buttonPages == nullptr || buttonPages->empty()) {
        GUISettings::cursorIndex = 0;
        GUISettings::pageIndex = 0;
        GUISettings::categoryIndex = 0;
        maxPages = 0;
        return;
    }

    const int categoryIndex = std::clamp(GUISettings::categoryIndex, 0, static_cast<int>(buttonPages->size()) - 1);
    GUISettings::categoryIndex = categoryIndex;

    const auto& currentPage = (*buttonPages)[categoryIndex];
    const int totalButtons = static_cast<int>(currentPage.size());
    const float totalPages = std::ceil(totalButtons / static_cast<float>(kButtonsPerPage));
    maxPages = std::max(0, static_cast<int>(totalPages) - 1);

    GUISettings::pageIndex = std::clamp(GUISettings::pageIndex, 0, maxPages);

    const int startIndex = GUISettings::pageIndex * kButtonsPerPage;
    const int endIndex = std::min(startIndex + kButtonsPerPage, totalButtons);

    for (int i = startIndex; i < endIndex; ++i) {
        activeButtons->push_back(&(*buttonPages)[categoryIndex][i]);
    }

    if (categoryIndex != 0) {
        if (GUISettings::pageIndex > 0) {
            activeButtons->push_back(&backPage);
        }
        if (GUISettings::pageIndex < maxPages) {
            activeButtons->push_back(&nextPage);
        }
    }

    if (!activeButtons->empty()) {
        GUISettings::cursorIndex = std::clamp(GUISettings::cursorIndex, 0, static_cast<int>(activeButtons->size()) - 1);
    } else {
        GUISettings::cursorIndex = 0;
    }
}

void ModGUI::Update() {
    HandleMods();

    const float timeValue = NowSeconds();

    const bool condition = XRInput::GetBoolFeature(BoolFeature::Primary2DAxisClick, Controller::Left);
    const bool click = XRInput::GetBoolFeature(BoolFeature::Primary2DAxisClick, Controller::Right);
    const Vector2 stick = XRInput::GetVector2Feature(Vector2Feature::Primary2DAxis, Controller::Right);

    std::vector<Button*> visibleButtons;
    UpdatePagination(&visibleButtons);

    if (!visibleButtons.empty()) {
        Button* currentButton = visibleButtons[GUISettings::cursorIndex];

        if (condition) {
            if (click && !cooldown) {
                if (currentButton->type == "toggle") {
                    currentButton->enabled = !currentButton->enabled;
                    if (currentButton->enabled) {
                        if (currentButton->enableMethod) {
                            currentButton->enableMethod();
                        }
                    } else {
                        if (currentButton->disableMethod) {
                            currentButton->disableMethod();
                        }
                    }
                } else if (currentButton->type == "button") {
                    if (currentButton->method) {
                        currentButton->method();
                    }
                }
                cooldown = true;
            }

            if (timeValue > cooldownTime) {
                constexpr float threshold = 0.7f;
                const bool up = stick.y >= threshold;
                const bool down = stick.y <= -threshold;
                const bool left = stick.x <= -threshold;
                const bool right = stick.x >= threshold;

                if (up) {
                    GUISettings::cursorIndex--;
                    cooldownTime = timeValue + 0.25f;
                } else if (down) {
                    GUISettings::cursorIndex++;
                    cooldownTime = timeValue + 0.25f;
                } else if (right && currentButton->type == "slider") {
                    currentButton->slide = std::clamp(currentButton->slide + 1, 0, currentButton->maxSlide);
                    cooldownTime = timeValue + 0.25f;
                } else if (left && currentButton->type == "slider") {
                    currentButton->slide = std::clamp(currentButton->slide - 1, 0, currentButton->maxSlide);
                    cooldownTime = timeValue + 0.25f;
                }
            }
        }

        if (!click) {
            cooldown = false;
        }
    }

    UpdatePagination(&visibleButtons);

    Button* themeButton = FindButton("Menu Theme");
    Style* theme = nullptr;
    if (themeButton != nullptr) {
        const int index = std::clamp(themeButton->slide, 0, static_cast<int>(Styles::allStyles.size()) - 1);
        theme = &Styles::allStyles[index];
    }

    if (theme == nullptr) {
        static Style defaultStyle{};
        theme = &defaultStyle;
    }

    static Style rainbowStyle;
    if (theme->styleName == "rainbow") {
        static const std::vector<std::string> rainbowColors = {
            "red", "#FFA500", "yellow", "lime", "blue", "magenta"};

        if (timeValue > rainbowCooldown) {
            rainbowCooldown = timeValue + 0.02f;
            rainbowIndex = (rainbowIndex + 1) % static_cast<int>(rainbowColors.size());
            rainbowStyle = Style{.styleName = "rainbow",
                                 .titleColor = rainbowColors[rainbowIndex],
                                 .pointerColor = rainbowColors[rainbowIndex],
                                 .enabledColor = rainbowColors[rainbowIndex],
                                 .disabledColor = "red"};
        }

        theme = &rainbowStyle;
    }

    std::string title = "<color=" + theme->titleColor + ">" + BNM_OBFUSCATE("-- 777 MODS</color>");
    std::string menuText = title + "\n";

    for (size_t i = 0; i < visibleButtons.size(); ++i) {
        Button* button = visibleButtons[i];
        if (GUISettings::cursorIndex == static_cast<int>(i)) {
            menuText += "<color=" + theme->pointerColor + ">-></color> ";
        }
        menuText += "<color=" + theme->titleColor + ">" + button->getFullName() + "</color>";
        if (button->type == "toggle") {
            const std::string toggleState = button->enabled ?
                                                "<color=" + theme->enabledColor + ">= true</color>" :
                                                "<color=" + theme->disabledColor + ">= false</color>";
            menuText += " " + toggleState;
        }
        menuText += "\n";
    }

    if (gui != nullptr) {
        gui->SetText(menuText);
    }
}

