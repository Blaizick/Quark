//
// Created by Blaizi on 19.05.2026.
//

#ifndef PROJECT17_SCENE_H
#define PROJECT17_SCENE_H

#include <vector>
#include <glm/glm.hpp>
#include <entt/entt.hpp>

#include "core/Sprite.h"
#include "imgui/imgui.h"

#include "core/scripting/MonoCachedObjects.h"

namespace Quark {
    class GameObject;
    class Renderer;
    class CameraComponent;

    class Scene {
    public:
        Scene(std::shared_ptr<Renderer> renderer) : renderer(std::move(renderer)) {}
        virtual ~Scene() = default;

        std::shared_ptr<Renderer> renderer = nullptr;
        entt::registry registry;
        std::shared_ptr<MonoCachedObjects> monoCachedObjects = std::make_shared<MonoCachedObjects>();

        GameObject createGameObject();
        void destroyGameObject(GameObject go);
        void instantiateGameObject(GameObject go);
        template <typename T>
        std::vector<T*> getAllComponentsOfType() {
            auto view = registry.view<T>();
            std::vector<T*> vector;
            vector.reserve(view.size());
            for (auto ent : view) {
                vector.push_back(&view.template get<T>(ent));
            }
            return vector;
        }

        void draw(CameraComponent* camera);
    };

    class SceneManager{
    public:
        std::shared_ptr<Renderer> renderer = nullptr;
        std::unique_ptr<Scene> scene = nullptr;

        SceneManager(std::shared_ptr<Renderer> renderer) : renderer(std::move(renderer)) {
            scene = std::make_unique<Scene>(renderer);
        }
        virtual ~SceneManager() = default;
    };
} // Quark

#endif //PROJECT17_SCENE_H
