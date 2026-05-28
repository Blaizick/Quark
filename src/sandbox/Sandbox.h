//
// Created by Blaizi on 19.05.2026.
//

#pragma once

#include "core/Core.h"
#include "core/debug/Logging.h"
#include "core/PlaceholderUpdator.h"
#include "core/Objects.h"
#include "core/gl/GLFramebuffer.h"
#include "core/scene/Scene.h"
#include "core/scene/GameObject.h"
#include "Updator.h"
#include "core/graphics/Camera.h"

using namespace Quark;

namespace QuarkSandbox{
    extern ObjectHandle spriteHandle;
    extern std::shared_ptr<GlFramebuffer> framebuffer;

    void init();
    void draw();
}
