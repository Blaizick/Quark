
#pragma once

#include <algorithm>

#include <SDL3/SDL.h>

#include "Core.h"

namespace Quark{
    class TimeManager{
    private:
        double m_LastTime;
        double m_DeltaTime;

    public:

        double maxDelta = 0.1;

        double getTimeNowD();
        float getTimeNow();
        
        double getDeltaTimeD();
        float getDeltaTime();

        void init();
        void update();
    };

    class Time{
    public:
        static float getNow();
        static float getDelta();
    };
}