//
// Created by Blaizi on 18.05.2026.
//

#include "Core.h"

#include "debug/Logging.h"
#include "Objects.h"
#include "graphics/Renderer.h"
#include "Window.h"
#include "scripting/Scripting.h"
#include "reflection/Reflection.h"
#include "Objects.h"
#include "PlaceholderUpdator.h"
#include "scene/Scene.h"
#include "debug/Assert.h"
#include "debug/SDLMacros.h"
#include "TimeManager.h"
#include "graphics/Camera.h"
#include "resources/ResourceManager.hpp"

namespace Quark {
    Core::Core() {
        logger = std::make_shared<ConsoleLogger>();
        renderer = std::make_shared<Renderer>();
        window = nullptr;
        sceneManager = std::make_shared<SceneManager>(renderer);
        scriptsManager = std::make_shared<ScriptsManager>();
        reflectionManager = std::make_shared<ReflectionManager>();
        objectManager = std::make_shared<ObjectManager>();
        timeManager = std::make_shared<TimeManager>();
        resourceManager = std::make_shared<ResourceManager>();
    }

    void Core::init() {  
        Log::info("Initialization begins");
        if (Core::controlledExternally){
            Log::info("Controlled externally");
        }

        reflectionManager->registerType<Texture>("Texture");
        reflectionManager->registerType<Sprite>("Sprite");
        reflectionManager->registerType<NameComponent>("__NameComponent");
        reflectionManager->registerType<TransformComponent>("__TransformComponent");
        reflectionManager->registerType<SpriteRendererComponent>("__SpriteRendererComponent");
        reflectionManager->registerType<CameraComponent>("__CameraComponent");

        if (!controlledExternally){
            window = Window::create();
        }
        else{
            Q_ASSERT(window != nullptr, "Window needs to be setted when controlled externally!");
        }

        renderer->init();
        if (updator){
            updator->init();
        }
        if (scriptsManager){
            scriptsManager->init();
        }

        timeManager->init();

        Log::info("Initialized");
    }

    void Core::update(){
        timeManager->update();

        if (!controlledExternally){
            SDL_Event event = SDL_Event();
            while (SDL_PollEvent(&event)) {
                if (event.type == SDL_EVENT_QUIT) {
                    running = false;
                }
            }
            
            glm::ivec2 size = window->getSize();
            glViewport(0, 0, size.x, size.y);

            glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);

            auto cameras = Core::instance->sceneManager->scene->getAllComponentsOfType<CameraComponent>();
            for (auto camera : cameras) {
                camera->viewportSize = Core::instance->window->getSize();
                camera->recalculate();
            }
        }
        
        if (updator) {
            updator->update();
        }
        if (scriptsManager){
            scriptsManager->update();
        }

        if (!controlledExternally){
            sceneManager->scene->draw(CameraComponent::getMainCamera(Core::instance->sceneManager->scene.get()));
    
            Q_SDL_CALL(SDL_GL_SwapWindow(window->sdlWindow));
        }
    }

    void Core::run() {
        running = true;
        while (running) {
            update();
        }
    }

    std::unique_ptr<Core> Core::instance = std::make_unique<Core>();
}
