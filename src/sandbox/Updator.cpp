//
// Created by Blaizi on 25.05.2026.
//

#include "Updator.h"
#include "Sandbox.h"
#include "core/scene/BaseComponents.h"
#include "core/resources/ResourceManager.hpp"

namespace QuarkSandbox {
    void QuarkSandbox::Updator::init() {
        FramebufferSpecification fbSpec = FramebufferSpecification();
        fbSpec.width = 1280;
        fbSpec.height = 720;
        framebuffer = std::reinterpret_pointer_cast<GlFramebuffer>(Framebuffer::create(fbSpec));

        // spriteHandle = Sprite::create(Core::instance->resourceManager->load("image.jpg"));

        // {
        //     auto go = Core::instance->sceneManager->scene->createGameObject();
        //     auto& camera = go.addComponent<CameraComponent>();
        //     auto& tr = go.addComponent<TransformComponent>();
        // }

        // {
        //     auto go = Core::instance->sceneManager->scene->createGameObject();
        //     auto& tr = go.addComponent<TransformComponent>();
        //     tr.position = glm::vec2(-1.0f, -1.0f);
        //     auto& name = go.addComponent<NameComponent>("Object 1");
        //     go.addComponent<SpriteRendererComponent>(spriteHandle, Color::White);
        // }

        // {
        //     auto go = Core::instance->sceneManager->scene->createGameObject();
        //     auto& tr = go.addComponent<TransformComponent>();
        //     tr.position = glm::vec2(1.0f, -1.0f);
        //     auto& name = go.addComponent<NameComponent>("Object 2");
        //     go.addComponent<SpriteRendererComponent>(spriteHandle, Color::White);
        // }

        // {
        //     auto go = Core::instance->sceneManager->scene->createGameObject();
        //     auto& tr = go.addComponent<TransformComponent>();
        //     tr.position = glm::vec2(1.0f, 1.0f);
        //     auto& name = go.addComponent<NameComponent>("Object 3");
        //     go.addComponent<SpriteRendererComponent>(spriteHandle, Color::White);
        // }

        // {
        //     auto go = Core::instance->sceneManager->scene->createGameObject();
        //     auto& tr = go.addComponent<TransformComponent>();
        //     tr.position = glm::vec2(-1.0f, 1.0f);
        //     auto& name = go.addComponent<NameComponent>("Object 4");
        //     go.addComponent<SpriteRendererComponent>(spriteHandle, Color::White);
        // }
    }

    void QuarkSandbox::Updator::update() {
        // Quark::Camera::main->rotation += 0.1f;
    }
} // Quark