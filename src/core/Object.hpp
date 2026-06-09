#pragma once

#include <cstdint>

namespace Quark{
    class ObjectManager;

    class ObjectHandle{
    public:
        uint32_t id = 0;
        ObjectManager* objectManager = nullptr;

        ObjectHandle() = default;
        ObjectHandle(uint32_t id, ObjectManager* objectManager) : id(id), objectManager(objectManager) {}
        ObjectHandle(std::nullptr_t _) {}
    };

    class Object{
    public:
        ObjectHandle selfHandle = nullptr;

        Object() = default;
        Object(ObjectHandle selfHandle) : selfHandle(selfHandle) {}
        virtual ~Object() = default;
    };
}

