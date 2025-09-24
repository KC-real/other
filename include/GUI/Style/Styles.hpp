#pragma once

#include <array>

#include <GUI/Style/Style.hpp>

namespace GUI {
namespace StyleConfig {

inline constexpr std::array<Style, 7> kDefaultStyles = {
    Style{"default", "white", "white", "lime", "red"},
    Style{"rainbow", "white", "white", "lime", "red"},
    Style{"red", "red", "red", "red", "maroon"},
    Style{"blue", "cyan", "cyan", "cyan", "navy"},
    Style{"lmko", "#f2a365", "#f2a365", "#f2a365", "#5f5f5f"},
    Style{"mre", "#8bc34a", "#8bc34a", "#8bc34a", "#795548"},
    Style{"jae", "#ffb6c1", "#ffb6c1", "#ffb6c1", "#8b0000"},
};

inline std::array<Style, 7> AllStyles() {
    return kDefaultStyles;
}

} // namespace StyleConfig
} // namespace GUI

namespace Styles {
inline std::array<Style, 7> allStyles = GUI::StyleConfig::AllStyles();
}

