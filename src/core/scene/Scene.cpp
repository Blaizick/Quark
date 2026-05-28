#include "Scene.h"

#include "GameObject.h"
#include "core/graphics/Renderer.h"
#include "BaseComponents.h"

namespace Quark{
    GameObject Scene::createGameObject(){
        return GameObject(registry.create(), this);
    }

    void Scene::destroyGameObject(GameObject go) {
        registry.destroy(go);
    }

    void Scene::instantiateGameObject(GameObject go) {

    }

    void Scene::draw(CameraComponent* camera){
        if (camera == nullptr) {
            return;
        }
        auto group = registry.group<TransformComponent>(entt::get<SpriteRendererComponent>);

        for (auto& ent : group){
            auto [transform, sprite] = group.get<TransformComponent, SpriteRendererComponent>(ent);

            Core::instance->renderer->drawSprite(transform.getModel(), sprite.color, sprite.spriteHandle, camera);
        }
    }
}