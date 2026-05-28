//
// Created by Blaizi on 24.05.2026.
//

#include "Framebuffer.h"

#include "GLFramebuffer.h"

namespace Quark {
    std::shared_ptr<Framebuffer> Framebuffer::create(const FramebufferSpecification& specification){
        auto fb = std::make_shared<GlFramebuffer>(specification);
        fb->invalidate();
        return fb;
    }
} // Quark