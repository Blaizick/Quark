//
// Created by Blaizi on 24.05.2026.
//

#ifndef PROJECT17_FRAMEBUFFER_H
#define PROJECT17_FRAMEBUFFER_H

#include <memory>

#include <glad/glad.h>

namespace Quark {
    class FramebufferSpecification{
    public:
        uint32_t width = 1, height = 1;
        uint32_t samples = 0;
    };

    class Framebuffer{
    public:
        virtual ~Framebuffer() = default;

        static std::shared_ptr<Framebuffer> create(const FramebufferSpecification& specification);

        virtual void bind() = 0;
        virtual void unbind() = 0;
    };
} // Quark

#endif //PROJECT17_FRAMEBUFFER_H
