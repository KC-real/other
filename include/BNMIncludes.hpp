#pragma once

#include <cstdio>

#define BNM_LOG_INFO(...)            \
    do {                             \
        std::printf(__VA_ARGS__);    \
        std::printf("\n");          \
    } while (0)

#define BNM_OBFUSCATE(str) (str)

