#include "TimeManager.h"

namespace Quark{
    double TimeManager::getTimeNowD(){
        uint64_t ticks = SDL_GetPerformanceCounter();
        return double(ticks) / double(SDL_GetPerformanceFrequency());
    }
    float TimeManager::getTimeNow(){
        return float(getTimeNowD());
    }
    double TimeManager::getDeltaTimeD(){
        return m_DeltaTime;
    }
    float TimeManager::getDeltaTime() {
        return (float)m_DeltaTime;
    }
    void TimeManager::init(){
        m_LastTime = getTimeNowD();
        m_DeltaTime = 0.0;
    }
    void TimeManager::update() {
        double tmp = getTimeNowD();
        m_DeltaTime = std::clamp(tmp - m_LastTime, 0.0, maxDelta);
        m_LastTime = tmp;
    }

    float Time::getNow() {
        return Core::instance->timeManager->getTimeNow();
    }
    float Time::getDelta() {
        return Core::instance->timeManager->getDeltaTime();
    }
}