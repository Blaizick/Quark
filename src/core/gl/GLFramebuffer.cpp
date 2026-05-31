#include "GLFramebuffer.h"

namespace Quark{
    void GlFramebuffer::bind() {
        glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    }
    void GlFramebuffer::unbind() {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }

    void GlFramebuffer::invalidate() {
        if (specification.width == 0) {
            specification.width = 1;
        }
        if (specification.height == 0) {
            specification.height = 1;
        }

        if (fbo) {
            glDeleteFramebuffers(1, &fbo);
            glDeleteTextures(1, &colorAttachment);
            glDeleteRenderbuffers(1, &depthAttachment);
        }

        {
            glGenFramebuffers(1, &fbo);
            glBindFramebuffer(GL_FRAMEBUFFER, fbo);
        }

        {
            glGenTextures(1, &colorAttachment);
            glBindTexture(GL_TEXTURE_2D, colorAttachment);

            glTexImage2D(
                GL_TEXTURE_2D, 
                0, 
                GL_RGB, 
                (int)specification.width,
                (int)specification.height,
                0, 
                GL_RGB, 
                GL_UNSIGNED_BYTE, 
                nullptr
            );

            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

            glFramebufferTexture2D(
                GL_FRAMEBUFFER, 
                GL_COLOR_ATTACHMENT0, 
                GL_TEXTURE_2D, 
                colorAttachment, 
                0
            );
        }

        {
            glGenRenderbuffers(1, &depthAttachment);
            glBindRenderbuffer(GL_RENDERBUFFER, depthAttachment);

            glRenderbufferStorage(
                GL_RENDERBUFFER,
                GL_DEPTH24_STENCIL8,
                (int)specification.width,
                (int)specification.height
                );

            glFramebufferRenderbuffer(
                GL_FRAMEBUFFER,
                GL_DEPTH_STENCIL_ATTACHMENT,
                GL_RENDERBUFFER,
                depthAttachment
                );
        }

        auto status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
        if (status != GL_FRAMEBUFFER_COMPLETE)
        {
            Log::error("Framebuffer incomplete, error code: {}", status);
            abort();
        }

        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }
}