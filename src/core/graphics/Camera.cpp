//
// Created by Blaizi on 25.05.2026.
//

#include "Camera.h"

#include "core/scene/GameObject.h"
#include "core/scene/BaseComponents.h"

namespace Quark {
    void CameraComponent::recalculate() {
        if (zoom == 0.0f) {
            zoom = 0.01f;
        }

        glm::vec2 position;
        float rotation = 0.0f;
        if (gameObject.hasComponent<TransformComponent>()) {
            auto& tr = gameObject.getComponent<TransformComponent>();
            position = tr.position;
            rotation = tr.rotation;
        }

        float hw = viewportSize.x / PixelsPerInit / 2;
        float hh = viewportSize.y / PixelsPerInit / 2;
        proj = glm::ortho(-hw, hw, -hh, hh, -1.0f, 1.0f);

        view = glm::identity<glm::mat4>();
        view = glm::scale(view, glm::vec3(1 / zoom, 1 / zoom, 1.0f));
        view = glm::rotate(view, glm::radians(-rotation), glm::vec3(0.0f, 0.0f, 1.0f));
        view = glm::translate(view, glm::vec3(-position.x, -position.y, 0.0f));

        projView = proj * view;
    }

    
    CameraComponent* CameraComponent::getMainCamera(Scene *scene) {
        auto query = scene->getAllComponentsOfType<CameraComponent>();
        if (query.empty()) {
            return nullptr;
        }
        return query[0];
    }
} // Quark