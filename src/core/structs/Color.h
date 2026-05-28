//
// Created by Blaizi on 19.05.2026.
//

#ifndef PROJECT17_COLOR_H
#define PROJECT17_COLOR_H

#include <SDL3/SDL.h>
#include <iostream>
#include <glad/glad.h>
#include <SDL3/SDL_opengl.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>
#include <memory>

namespace Quark {
    class Color {
    public:
        std::uint8_t r, g, b, a;

        Color() = default;
        Color(float r, float g, float b, float a) : r(r * 255), g(g * 255), b(b * 255), a(a * 255) {}
        Color(std::uint8_t r, std::uint8_t g, std::uint8_t b, std::uint8_t a) : r(r), g(g), b(b), a(a) {}

        float rf() {
            return r / 255.0f;
        }
        float gf() {
            return g / 255.0f;
        }
        float bf() {
            return b / 255.0f;
        }
        float af() {
            return a / 255.0f;
        }

        static const Color White;
    };
} // Quark

#endif //PROJECT17_COLOR_H
