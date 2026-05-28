//
// Created by Blaizi on 19.05.2026.
//

#ifndef PROJECT17_RENDERER_H
#define PROJECT17_RENDERER_H

#include <iostream>
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>

#include "core/Core.h"
#include "core/structs/Color.h"
#include "core/Window.h"
#include "core/Sprite.h"
#include "Camera.h"

namespace Quark {
    class Buffers {
    public:
        std::uint32_t vao = 0;
        std::uint32_t vbo = 0;
        std::uint32_t ebo = 0;

        Buffers() = default;
    };

    class Shader {
    public:
        std::uint32_t program = 0;
    };

    class Renderer {
    public:
        Buffers buffers;
        Shader shader;

        void init();
        void drawSprite(const glm::mat4 &model, Color color, ObjectHandle spriteHandle, CameraComponent* camera);
        void drawSprite(const glm::vec2 &pos, const glm::vec2 &size, float rotation, Color color, ObjectHandle spriteHandle, CameraComponent* camera);
    };
} // Quark

#endif //PROJECT17_RENDERER_H
