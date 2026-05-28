//
// Created by Blaizi on 19.05.2026.
//

#ifndef PROJECT17_WINDOW_H
#define PROJECT17_WINDOW_H

#include <string>

#include <glm/vec2.hpp>
#include <SDL3/SDL_video.h>

#include "debug/Logging.h"

namespace Quark {
    class Window{
    public:
        SDL_Window* sdlWindow = nullptr;
        SDL_GLContext glContext = nullptr;

        Window();
        Window(SDL_Window* sdlWindow, SDL_GLContext glContext);

        glm::ivec2 getSize();

        void setSize(glm::ivec2 size);

        glm::ivec2 getPosition();

        void setPosition(glm::ivec2 position);

        std::string getTitle();

        void setTitle(const std::string& title);

        void show();

        void hide();

        static std::shared_ptr<Window> create();
    };
} // Quark

#endif //PROJECT17_WINDOW_H
