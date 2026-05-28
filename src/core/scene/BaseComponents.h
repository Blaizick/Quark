#pragma once

#include <glm/glm.hpp>
#include <glm/mat4x4.hpp>

#include <memory>
#include <utility>

#include "core/Sprite.h"
#include "core/structs/Structs.h"
#include "Component.h"

namespace Quark{
    class GameObject;

    class TransformComponent : public Component{
    private:
        glm::mat4 m_Model = glm::identity<glm::mat4>();

    public:
        glm::vec2 position = glm::vec2(0.0f);
        glm::vec2 size = glm::vec2(1.0f, 1.0f);
        float rotation = 0.0f;

        TransformComponent() = default;
        // ~TransformComponent() override = default;

        void recalculate() {
            m_Model = glm::identity<glm::mat4>();
            m_Model = glm::translate(m_Model, glm::vec3(position.x, position.y, 0.0f));
            m_Model = glm::rotate(m_Model, glm::radians(rotation), glm::vec3(0.0f, 0.0f, 1.0f));
            m_Model = glm::scale(m_Model, glm::vec3(size.x, size.y, 1.0f));
        }

        const glm::mat4& getModel() {
            recalculate();
            return m_Model;
        }
        operator const glm::mat4& () {
            return getModel();
        }
    };
    struct SpriteRendererComponent : public Component{
        ObjectHandle spriteHandle = nullptr;
        Color color = Color::White;

        SpriteRendererComponent() = default;
        SpriteRendererComponent(ObjectHandle spriteHandle, Color color) : spriteHandle(spriteHandle), color(color) {}
    };

    class NameComponent : public Component {
    public:
        std::string name = std::string();

        NameComponent() = default;
        NameComponent(std::string name) : name(std::move(name)) {}
    };
}