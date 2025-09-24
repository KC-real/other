#pragma once

#include <functional>
#include <string>
#include <vector>

class Button {
public:
    std::string name;
    std::function<void()> method;
    std::function<void()> enableMethod;
    std::function<void()> disableMethod;

    bool enabled = false;

    std::string type = "toggle"; // toggle, button, slider

    int slide = 0;
    int maxSlide = 4;

    std::vector<std::string> slideNames;
    std::string tooltip;

    std::string getFullName() {
        if (type != "slider") {
            return name;
        }

        std::string label = name;
        if (!slideNames.empty()) {
            label += " (" + slideNames[slide] + ")";
        }

        label += " [" + std::to_string(slide + 1) + "/" + std::to_string(maxSlide + 1) + "]";

        return label;
    }
};

