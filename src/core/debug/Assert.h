#pragma once

#include <cstdlib>

#include "Logging.h"

#define Q_ASSERT(condition, message) \
    do { \
        if (!(condition)){ \
            Log::error("Assertation failed: %s", message); \
            std::abort(); \
        } \
    } while(0) \

    