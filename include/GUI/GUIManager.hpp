#pragma once

#include <string>

enum class TextAnchor {
    UpperLeft,
    UpperRight,
    Center,
    LowerLeft,
    LowerRight
};

class GUIManager {
public:
    void Init(TextAnchor dockPos) {
        initialized = true;
        dock = dockPos;
    }

    void Destroy() {
        initialized = false;
        buffer.clear();
    }

    void SetText(const std::string& text) {
        buffer = text;
    }

    void SetDock(TextAnchor dockPos) {
        dock = dockPos;
    }

    [[nodiscard]] const std::string& GetText() const { return buffer; }
    [[nodiscard]] TextAnchor GetDock() const { return dock; }
    [[nodiscard]] bool Initialized() const { return initialized; }

private:
    bool initialized = false;
    TextAnchor dock = TextAnchor::UpperRight;
    std::string buffer;
};

