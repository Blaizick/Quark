#pragma once

#include <vector>
#include <cstdint>
#include <unordered_map>
#include <memory>

#include "reflection/Reflection.h"
#include "Core.h"
#include "core/debug/Logging.h"
#include "debug/Assert.h"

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

    class IObjectPool{
    public:
        virtual ~IObjectPool() = default;
    };
    template<typename T>
    class ObjectPool : public IObjectPool{
    public:
        std::vector<T> data;
        std::vector<uint32_t> recycle;
        ObjectManager* objectManager = nullptr;

        ObjectPool(ObjectManager* objectManager) : objectManager(objectManager) {
            data.emplace_back();
        }

        template <typename... Args>
        ObjectHandle add(Args&&... args){
            uint32_t id = 0;
            if (recycle.empty()){
                id = data.size();
                data.emplace_back(std::forward<Args>(args)...);
            }
            else{
                id = recycle.back();
                recycle.pop_back();
                data[id] = T(std::forward<Args>(args)...);
            }
            return ObjectHandle(id, objectManager);
        }
        void remove(ObjectHandle handle){
            recycle.push_back(handle.id);
        }
        T* get(ObjectHandle handle){
            if (handle.id < 1 || handle.id >= data.size()){
                Log::error("Invalid object handle!");
                return nullptr;
            }
            return &data[handle.id];
        }
    };

    class ObjectManager{
    public:
        std::unordered_map<uint32_t, std::shared_ptr<IObjectPool>> pools;
        
        template <typename T>
        std::shared_ptr<ObjectPool<T>> getPool(uint32_t typeId){
            auto it = pools.find(typeId);
            std::shared_ptr<ObjectPool<T>> pool = nullptr;
            if (it == pools.end()){
                pool = std::make_shared<ObjectPool<T>>();
                pools[typeId] = pool;
            }
            else{
                pool = std::static_pointer_cast<ObjectPool<T>>(it->second);
                if (!pool){
                    Log::error("");
                    return nullptr;
                }
            }
            return pool;
        }
        template <typename T>
        std::shared_ptr<ObjectPool<T>> getPool(){
            auto id = Core::instance->reflectionManager->getTypeId<T>();
            auto it = pools.find(id);
            std::shared_ptr<ObjectPool<T>> pool = nullptr;
            if (it == pools.end()){
                pool = std::make_shared<ObjectPool<T>>(this);
                pools[id] = pool;
            }
            else{
                pool = std::static_pointer_cast<ObjectPool<T>>(it->second);
                if (!pool){
                    Log::error("Couldnt find pool for component of type: {}!", Core::instance->reflectionManager->getTypeName<T>().c_str());
                    return nullptr;
                }
            }
            return pool;
        }
        template <typename T, typename... Args>
        ObjectHandle add(Args&&... args){
            return getPool<T>()->add(std::forward<Args>(args)...);
        }
        template <typename T>
        void remove(ObjectHandle handle){
            getPool<T>()->remove(handle);
        }
        template <typename T>
        T* get(ObjectHandle handle){
            return getPool<T>()->get(handle);
        }
    };
}
