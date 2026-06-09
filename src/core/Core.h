//
// Created by Blaizi on 18.05.2026.
//

#ifndef PROJECT17_CORE_H
#define PROJECT17_CORE_H

#include <SDL3/SDL.h>
#include <iostream>
#include <glad/glad.h>
#include <SDL3/SDL_opengl.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>
#include <memory>

#include "structs/Structs.h"

namespace Quark {
    class Logger;
    class Renderer;
    class Window;
    class SceneManager;
    class ScriptsManager;
    class ReflectionManager;
    class ObjectManager;
    class PlaceholderUpdator;
    class TimeManager;
    class ResourceManager;

    //TODO Make scripting stuff less terrible
    //TODO Sprites
    //TODO Batching
    //TODO ImGizmo
    //TODO Scene Serialization
    //TODO Input Handling
    //TODO Play Button
    //TODO Scene View Camera
    //TODO Ui
    //TODO Prefabs
    class Core {
    public:
        bool running = false;
        bool controlledExternally = false;

        std::shared_ptr<Logger> logger;
        std::shared_ptr<PlaceholderUpdator> updator;
        std::shared_ptr<Renderer> renderer;
        std::shared_ptr<Window> window;
        std::shared_ptr<SceneManager> sceneManager;
        std::shared_ptr<ScriptsManager> scriptsManager;
        std::shared_ptr<ReflectionManager> reflectionManager;
        std::shared_ptr<ObjectManager> objectManager;
        std::shared_ptr<TimeManager> timeManager;
        std::shared_ptr<ResourceManager> resourceManager;

        Core();

        void init();
        void update();
        void run();

        static std::unique_ptr<Core> instance;
    };
}


#endif //PROJECT17_CORE_H
