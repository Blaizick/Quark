#pragma once

#include <cstdlib>

#include "Logging.h"

// #define Q_ASSERT(condition, message) \
//     do { \
//         if (!(condition)){ \
//             Log::error("Assertation failed: {}", message); \
//             std::abort(); \
//         } \
//     } while(0) \

#define Q_ASSERT(condition, fmt, ...)                     \
    do {                                                  \
        if (!(condition)) {                               \
            Log::error(fmt, __VA_ARGS__);                 \
            std::abort();                                 \
        }                                                 \
    } while (0)

#define Q_CHECK(condition, fmt, ...)                      \
    do {                                                  \
        if (!(condition)) {                               \
            Log::error(fmt, __VA_ARGS__);                 \
        }                                                 \
    } while (0)