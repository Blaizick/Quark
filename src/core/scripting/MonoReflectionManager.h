//
// Created by Blaizi on 26.05.2026.
//

#ifndef PROJECT17_MONOBEHAVIOURTYPESMANAGER_H
#define PROJECT17_MONOBEHAVIOURTYPESMANAGER_H

#include <unordered_map>

namespace Quark {
    struct NativeComponentReflectFunctions {
        using AddFn = void(*)(uint32_t gameObjectId);
        using RemoveFn = void(*)(uint32_t gameObjectId);
        using HasFn = bool(*)(uint32_t gameObjectId);

        AddFn addFn = nullptr;
        RemoveFn removeFn = nullptr;
        HasFn hasFn = nullptr;

        NativeComponentReflectFunctions() = default;
        NativeComponentReflectFunctions(AddFn addFn, RemoveFn removeFn, HasFn hasFn) : addFn(addFn), removeFn(removeFn), hasFn(hasFn) {}
    };

    class MonoReflectionManager {
    public:
        std::unordered_map<uint32_t, NativeComponentReflectFunctions> nativeFunctionsMap;

        void registerNativeComponent(uint32_t typeId, NativeComponentReflectFunctions fns) {
            nativeFunctionsMap[typeId] = fns;
        }
    };
} // Quark

#endif //PROJECT17_MONOBEHAVIOURTYPESMANAGER_H
