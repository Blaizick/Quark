#pragma once

#include <cstdint>
#include <glad/glad.h>

#include "Framebuffer.h"
#include "core/debug/Assert.h"

namespace Quark{
    class GlFramebuffer : public Framebuffer{
    public:
        FramebufferSpecification specification;

        uint32_t fbo = 0;
        uint32_t colorAttachment = 0;
        uint32_t depthAttachment = 0;

        GlFramebuffer(FramebufferSpecification specification) : specification(specification) {
            // invalidate();
        }

        void bind() override;
        void unbind() override;

        void invalidate();
    };
}