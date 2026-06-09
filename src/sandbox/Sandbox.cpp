//
// Created by Blaizi on 25.05.2026.
//

#include "Sandbox.h"

namespace QuarkSandbox {
    ObjectHandle spriteHandle = nullptr;
    std::shared_ptr<GlFramebuffer> framebuffer = nullptr;

    void init() {
        Quark::Core::instance->controlledExternally = true;
        Quark::Core::instance->updator = std::make_unique<Updator>();
        Quark::Core::instance->init();
        // Quark::Core::instance->run();
    }

    void draw() {
        framebuffer->bind();
        glViewport(0, 0, framebuffer->specification.width, framebuffer->specification.height);
        glClearColor(0.05f, 0.05f, 0.05f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        auto cam = CameraComponent::getMainCamera(Core::instance->sceneManager->scene.get());
        if (cam){
            Core::instance->sceneManager->scene->draw(cam);
        }
        framebuffer->unbind();
    }
}