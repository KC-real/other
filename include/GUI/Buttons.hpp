#pragma once

#include <string>
#include <vector>

#include <GUI/Button.hpp>
#include <GUI/GUISettings.hpp>

class Buttons {
private:
    static void ChangeCategory(int index) {
        GUISettings::categoryIndex = index;
        GUISettings::pageIndex = 0;
        GUISettings::cursorIndex = 0;
    }

public:
    static inline std::vector<std::vector<Button>> buttons = {
        {
            Button{.name = "Settings", .method = []() { ChangeCategory(1); }, .type = "button"},
            Button{.name = "Movement", .method = []() { ChangeCategory(2); }, .type = "button"},
            Button{.name = "PlaceHolder", .method = []() { ChangeCategory(3); }, .type = "button"},
            Button{.name = "PlaceHolder", .method = []() { ChangeCategory(4); }, .type = "button"},
            Button{.name = "PlaceHolder", .method = []() { ChangeCategory(5); }, .type = "button"},
            Button{.name = "PlaceHolder", .method = []() { ChangeCategory(6); }, .type = "button"},
        },
        {
            Button{.name = "Back", .method = []() { ChangeCategory(0); }, .type = "button"},
            Button{.name = "Menu Theme",
                   .type = "slider",
                   .maxSlide = 6,
                   .slideNames = std::vector<std::string>{
                       "default", "rainbow", "red", "blue", "lmko", "mre", "jae"}},
            Button{.name = "Menu Font",
                   .type = "slider",
                   .maxSlide = 1,
                   .slideNames = std::vector<std::string>{"default", "COC"}},
        },
        {
            Button{.name = "Back", .method = []() { ChangeCategory(0); }, .type = "button"},
        },
        {
            Button{.name = "Back", .method = []() { ChangeCategory(0); }, .type = "button"},
        },
        {
            Button{.name = "Back", .method = []() { ChangeCategory(0); }, .type = "button"},
        },
        {
            Button{.name = "Back", .method = []() { ChangeCategory(0); }, .type = "button"},
        },
    };
};

