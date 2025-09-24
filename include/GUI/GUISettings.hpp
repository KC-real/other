#pragma once

class GUISettings {
public:
    static int categoryIndex;
    static int cursorIndex;
    static int pageIndex;

    static void Init() {
        categoryIndex = 0;
        pageIndex = 0;
        cursorIndex = 0;
    }

    static void Reset() {
        categoryIndex = 0;
        pageIndex = 0;
        cursorIndex = 0;
    }
};

