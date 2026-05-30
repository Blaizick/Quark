//
// Created by Blaizi on 26.05.2026.
//

#ifndef PROJECT17_MONOBEHAVIOURTYPESMANAGER_H
#define PROJECT17_MONOBEHAVIOURTYPESMANAGER_H

#include <unordered_map>
#include <typeindex>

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
        std::unordered_map<std::type_index, uint32_t> componentTypeToIdMap;
        std::unordered_map<uint32_t, NativeComponentReflectFunctions> nativeFunctionsMap;

        uint32_t nativeComponntsRangeMin = 0;
        uint32_t nativeComponntsRangeMax = 0;

        template<typename T>
        void registerNativeComponent(uint32_t typeId, NativeComponentReflectFunctions fns) {
            componentTypeToIdMap[std::type_index(typeid(T))] = typeId;
            nativeFunctionsMap[typeId] = fns;
        }

        bool isNativeComponent(uint32_t componentId) {
            return componentId >= nativeComponntsRangeMin && componentId < nativeComponntsRangeMax;
        }

        template<typename T>
        bool isNativeComponent() {
            uint32_t typeId = componentTypeToIdMap[std::type_index(typeid(T))];
            return isNativeComponent(typeId);
        }
    };
} // Quark

#endif //PROJECT17_MONOBEHAVIOURTYPESMANAGER_H
