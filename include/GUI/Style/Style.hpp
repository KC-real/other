#pragma once

#include <string>

namespace GUI {
namespace StyleConfig {

struct Style {
    std::string styleName = "default";
    std::string titleColor = "white";
    std::string pointerColor = "white";
    std::string enabledColor = "lime";
    std::string disabledColor = "red";
};

} // namespace StyleConfig
} // namespace GUI

using Style = GUI::StyleConfig::Style;

