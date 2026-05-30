//
// Created by Blaizi on 26.05.2026.
//

#ifndef PROJECT17_MONOSCRIPTCOMPONENT_H
#define PROJECT17_MONOSCRIPTCOMPONENT_H

#include "core/scene/Component.h"
#include "MonoObjectWrapper.h"

namespace Quark {
    class MonoBehaviourWrapperComponent : public Component, public MonoObjectWrapper {
    public:
        MonoBehaviourWrapperComponent(void* gcHandlePtr) : MonoObjectWrapper(gcHandlePtr) {}
    };
} // Quark

#endif //PROJECT17_MONOSCRIPTCOMPONENT_H
