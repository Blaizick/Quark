//
// Created by Blaizi on 19.05.2026.
//

#include "Renderer.h"

#include "core/debug/Logging.h"
#include "glm/gtc/type_ptr.hpp"

namespace Quark {
    void Renderer::init() {
        buffers = Buffers();
        glCreateVertexArrays(1, &buffers.vao);
        glCreateBuffers(1, &buffers.vbo);
        glCreateBuffers(1, &buffers.ebo);

        const char* vsSource = "#version 330 core\n"
                "layout(location = 0) in vec2 aPos;\n"
                "layout(location = 1) in vec4 aCol;\n"
                "layout(location = 2) in vec2 aTexCoord;\n"
                "out vec4 vCol;\n"
                "out vec2 vTexCoord;\n"
                "uniform mat4 uProjView;\n"
                "void main(){\n"
                "    vCol = aCol;\n"
                "    vTexCoord = aTexCoord;\n"
                "    gl_Position = uProjView * vec4(aPos.x, aPos.y, 0.0, 1.0);\n"
                "}\0";
        const char* fsSource = "#version 330 core\n"
                "out vec4 FragColor;\n"
                "in vec4 vCol;\n"
                "in vec2 vTexCoord;\n"
                "uniform sampler2D uTex;\n"
                "void main(){\n"
                "    FragColor = texture(uTex, vTexCoord) * vCol;\n"
                "}\0";

        shader = Shader();

        std::uint32_t vsShader = glCreateShader(GL_VERTEX_SHADER);
        std::uint32_t fsShader = glCreateShader(GL_FRAGMENT_SHADER);

        glShaderSource(vsShader, 1, &vsSource, nullptr);
        glShaderSource(fsShader, 1, &fsSource, nullptr);

        glCompileShader(vsShader);
        glCompileShader(fsShader);

        int success;
        char infoLog[512];
        glGetShaderiv(vsShader, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(vsShader, 512, nullptr, infoLog);
            std::cout << "Vertex Shader failed to compile!" << std::endl;
        }
        glGetShaderiv(fsShader, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(fsShader, 512, nullptr, infoLog);
            std::cout << "Fragment Shader failed to compile!" << std::endl;
        }

        shader.program = glCreateProgram();

        glAttachShader(shader.program, vsShader);
        glAttachShader(shader.program, fsShader);

        glLinkProgram(shader.program);

        glGetProgramiv(shader.program, GL_LINK_STATUS, &success);
        if (!success) {
            glGetProgramInfoLog(shader.program, 512, nullptr, infoLog);
            std::cout << "Program linking failed!" << std::endl;
        }

        glUseProgram(shader.program);

        glDeleteShader(vsShader);
        glDeleteShader(fsShader);
    }

    void Renderer::drawSprite(const glm::mat4 &model, Color color, ObjectHandle spriteHandle, CameraComponent* camera){
        if (camera == nullptr) {
            return;
        }

        auto sprite = Core::instance->objectManager->get<Sprite>(spriteHandle);
        auto texture = Core::instance->objectManager->get<Texture>(sprite->textureHandle);

        std::vector<glm::vec2> positions {
            glm::vec2(-0.5f, -0.5f),
            glm::vec2(0.5f, -0.5f),
            glm::vec2(0.5f, 0.5f),
            glm::vec2(-0.5f, 0.5f),
        };

        for (int i = 0; i < positions.size(); i++) {
            glm::vec4 p = glm::vec4(positions[i].x, positions[i].y, 0.0f, 1.0f);
            p = model * p;
            positions[i].x = p.x;
            positions[i].y = p.y;
        }

        auto texCoords = Sprite::getTexCoords(spriteHandle);

        std::vector<float> vertices {
            positions[0].x, positions[0].y, color.rf(), color.gf(), color.bf(), color.af(), texCoords[0], texCoords[1],
            positions[1].x, positions[1].y, color.rf(), color.gf(), color.bf(), color.af(), texCoords[2], texCoords[3],
            positions[2].x, positions[2].y, color.rf(), color.gf(), color.bf(), color.af(), texCoords[4], texCoords[5],
            positions[3].x, positions[3].y, color.rf(), color.gf(), color.bf(), color.af(), texCoords[6], texCoords[7],
        };
        std::vector<std::uint32_t> indices = {
            0, 1, 2,
            2, 3, 0,
        };

        glBindVertexArray(buffers.vao);
        glBindBuffer(GL_ARRAY_BUFFER, buffers.vbo);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, buffers.ebo);

        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(std::uint32_t), indices.data(), GL_STATIC_DRAW);

        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 8, (void*)0);
        glEnableVertexAttribArray(0);

        glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(float) * 8, (void*)(2 * sizeof(float)));
        glEnableVertexAttribArray(1);

        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 8, (void*)(6 * sizeof(float)));
        glEnableVertexAttribArray(2);

        glUseProgram(shader.program);

        auto loc = glGetUniformLocation(shader.program, "uProjView");
        glUniformMatrix4fv(loc, 1, GL_FALSE, glm::value_ptr(camera->projView));

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture->texture);

        loc = glGetUniformLocation(shader.program, "uTex");
        glUniform1i(loc, GL_TEXTURE0);

        glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, nullptr);
    }


    void Renderer::drawSprite(const glm::vec2 &pos, const glm::vec2 &size, float rotation, Color color, ObjectHandle spriteHandle, CameraComponent* camera) {
        if (camera == nullptr) {
            return;
        }

        glm::mat4 model = glm::identity<glm::mat4>();
        model = glm::translate(model, glm::vec3(pos.x, pos.y, 0.0f));
        model = glm::rotate(model, glm::radians(rotation), glm::vec3(0.0f, 0.0f, 1.0f));
        model = glm::scale(model, glm::vec3(size.x, size.y, 1.0f));

        drawSprite(model, color, spriteHandle, camera);
    }
} // Quark