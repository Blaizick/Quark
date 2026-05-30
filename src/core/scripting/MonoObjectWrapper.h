#pragma once

namespace Quark{
    class MonoObjectWrapper {
    public:
        void* gcHandlePtr = nullptr;
    
        MonoObjectWrapper() = default;
        MonoObjectWrapper(void* gcHandlePtr) : gcHandlePtr(gcHandlePtr) {}
    };
}