//
// Created by Blaizi on 25.05.2026.
//

#ifndef PROJECT17_CAMERA_H
#define PROJECT17_CAMERA_H

#include <glm/glm.hpp>
#include <algorithm>
#include <entt/entt.hpp>

#include "core/scene/GameObject.h"
#include "core/scene/Scene.h"
#include "core/scene/Component.h"

namespace Quark {
    class CameraComponent : public Component {
    public:
        float zoom = 5.0f;

        glm::mat4 proj = glm::identity<glm::mat4>();
        glm::mat4 view = glm::identity<glm::mat4>();
        glm::mat4 projView = glm::identity<glm::mat4>();

        glm::ivec2 viewportSize = glm::ivec2(1.0f, 1.0f);

        static constexpr float PixelsPerInit = 100.0f;

        CameraComponent() = default;

        void recalculate();

        static CameraComponent* getMainCamera(Scene* scene);
    };
} // Quark

#endif //PROJECT17_CAMERA_H
