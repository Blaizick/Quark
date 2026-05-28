

#pragma once

#include <string>
#include <unordered_map>
#include <functional>
#include <typeindex>

namespace Quark{
    class ReflectionManager{
    public:
        std::unordered_map<std::string, std::function<void*()>> constructors;
        std::unordered_map<std::type_index, std::string> typenames;
        std::unordered_map<std::type_index, uint32_t> typeids;

        uint32_t currentTypeId = 1;

        template <typename T>
        T* create(std::string typeName){
            auto it = constructors.find(typeName);
            if (it == constructors.end()){
                return nullptr;
            }
            return static_cast<T*>(it->second());
        }
        template <typename T>
        void registerType(std::string typeName){
            typenames[std::type_index(typeid(T))] = typeName;
            typeids[std::type_index(typeid(T))] = currentTypeId++;
            constructors[typeName] = []() -> void* {
                return new T();
            };
        }

        template <typename T>
        std::string getTypeName(){
            auto it = typenames.find(std::type_index(typeid(T)));
            if  (it == typenames.end()){
                return std::string();
            }
            return it->second;
        }
        template <typename T>
        uint32_t getTypeId(){
            auto it = typeids.find(std::type_index(typeid(T)));
            if  (it == typeids.end()){
                return 0;
            }
            return it->second;
        }
    };
}