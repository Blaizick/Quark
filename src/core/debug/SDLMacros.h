#pragma once

#include "SDL3/SDL.h"
#include "Logging.h"

#define Q_SDL_CALL(x) \
    do { \
        if (!(x)) { \
            Log::error("SDL Error in %s: %s", #x, SDL_GetError()); \
        } \
    } while (0)

    