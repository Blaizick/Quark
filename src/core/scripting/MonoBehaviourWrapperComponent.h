//
// Created by Blaizi on 26.05.2026.
//

#ifndef PROJECT17_MONOSCRIPTCOMPONENT_H
#define PROJECT17_MONOSCRIPTCOMPONENT_H

#include "core/scene/Component.h"

namespace Quark {
    class MonoBehaviourWrapperComponent : Component {
    public:
        void* gcHandlePtr = nullptr;

        MonoBehaviourWrapperComponent(void* gcHandlePtr) : gcHandlePtr(gcHandlePtr) {}
    };
} // Quark

#endif //PROJECT17_MONOSCRIPTCOMPONENT_H
