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
        std::unordered_map<std::type_index, uint32_t> nativeTypeToTypeIdMap;
        std::unordered_map<uint32_t, NativeComponentReflectFunctions> nativeComponentFunctionsMap;

        uint32_t nativeComponntsRangeMin = 0;
        uint32_t nativeComponntsRangeMax = 0;

        template<typename T>
        void registerType(uint32_t typeId){
            nativeTypeToTypeIdMap[std::type_index(typeid(T))] = typeId;
        }
        template<typename T>
        uint32_t getTypeId(){
            return nativeTypeToTypeIdMap[std::type_index(typeid(T))];
        }
        template<typename T>
        bool doTypeMatchesId(uint32_t typeId){
            return getTypeId<T>() == typeId;
        }

        template<typename T>
        void registerNativeComponent(uint32_t typeId, NativeComponentReflectFunctions fns) {
            nativeTypeToTypeIdMap[std::type_index(typeid(T))] = typeId;
            nativeComponentFunctionsMap[typeId] = fns;
        }
        bool isNativeComponent(uint32_t componentId) {
            return componentId >= nativeComponntsRangeMin && componentId < nativeComponntsRangeMax;
        }
        template<typename T>
        bool isNativeComponent() {
            uint32_t typeId = nativeTypeToTypeIdMap[std::type_index(typeid(T))];
            return isNativeComponent(typeId);
        }
    };
} // Quark

#endif //PROJECT17_MONOBEHAVIOURTYPESMANAGER_H
