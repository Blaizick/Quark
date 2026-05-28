#pragma once

#include <entt/entt.hpp>

#include "Scene.h"

namespace Quark{
    class GameObject{
    public:
        entt::entity entity = entt::null;
        Scene* scene = nullptr;

        GameObject() = default;
        GameObject(const GameObject& go) {
            entity = go.entity;
            scene = go.scene;
        }
        GameObject(entt::entity entity, Scene* scene) : entity(entity), scene(scene) {}
        virtual ~GameObject() = default;

        template<typename T, typename... Args>
        T& addComponent(Args&&... args){
            T& comp = scene->registry.emplace<T>(entity, std::forward<Args>(args)...);
            comp.gameObject = GameObject(*this);
            return comp;
        }
        template<typename T>
        T& getComponent(){
            return scene->registry.get<T>(entity);
        }

        template<typename T>
        bool hasComponent(){
            return scene->registry.any_of<T>(entity);
        }
        template<typename T>
        void removeComponent(){
            scene->registry.remove<T>(entity);
        }

        operator const entt::entity& () const { return entity; }

        bool operator==(const GameObject& other) const {
            return other.entity == entity && other.scene == scene;
        } 
        bool operator!=(const GameObject& other) const {
            return !(*this == other);
        }

        [[nodiscard]] bool isValid() const {
            return scene != nullptr && scene->registry.valid(entity);
        }
        bool operator==(std::nullptr_t) const {
            return !isValid();
        }
        bool operator!=(std::nullptr_t) const {
            return isValid();
        }

        explicit operator bool() const {
            return isValid();
        }

        static const GameObject Null;
    };
}
