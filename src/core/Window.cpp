//
// Created by Blaizi on 25.05.2026.
//

#include "Window.h"

#include "debug/Assert.h"
#include "debug/SDLMacros.h"

namespace Quark {
    Window::Window() = default;

    Window::Window(SDL_Window *sdlWindow, SDL_GLContext glContext): sdlWindow(sdlWindow), glContext(glContext) { }

    void Window::setSize(glm::ivec2 size) {
        Q_SDL_CALL(SDL_SetWindowSize(sdlWindow, size.x, size.y));
    }

    glm::ivec2 Window::getPosition() {
        glm::ivec2 position;
        Q_SDL_CALL(SDL_GetWindowPosition(sdlWindow, &position.x, &position.y));
        return position;
    }

    void Window::setPosition(glm::ivec2 position) {
        Q_SDL_CALL(SDL_SetWindowPosition(sdlWindow, position.x, position.y));
    }

    std::string Window::getTitle() {
        auto title = SDL_GetWindowTitle(sdlWindow);
        if (title == nullptr){
            Log::errorRuntime(SDL_GetError());
            return std::string();
        }
        std::string titleStr(title);
        // SDL_free((void*)title);
        return titleStr;
    }

    void Window::setTitle(const std::string &title) {
        Q_SDL_CALL(SDL_SetWindowTitle(sdlWindow, title.c_str()));
    }

    void Window::show() {
        Q_SDL_CALL(SDL_ShowWindow(sdlWindow));
    }

    void Window::hide() {
        Q_SDL_CALL(SDL_HideWindow(sdlWindow));
    }

    std::shared_ptr<Window> Window::create() {
        std::shared_ptr<Window> window = std::make_shared<Window>();

        Q_SDL_CALL(SDL_Init(SDL_INIT_VIDEO));

        Q_SDL_CALL(SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, 0));
        Q_SDL_CALL(SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE));
        Q_SDL_CALL(SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3));
        Q_SDL_CALL(SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0));

        Q_SDL_CALL(SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1));
        Q_SDL_CALL(SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24));
        Q_SDL_CALL(SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8));

        SDL_WindowFlags windowFlags = SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY | SDL_WINDOW_TRANSPARENT;
        window->sdlWindow = SDL_CreateWindow("Game", 800, 640, windowFlags);
        if (window->sdlWindow == nullptr)
        {
            Log::errorRuntime("SDL_CreateWindow(): {}\n", SDL_GetError());
            return nullptr;
        }

        window->glContext = SDL_GL_CreateContext(window->sdlWindow);
        if (window->glContext == nullptr)
        {
            Log::errorRuntime("SDL_GL_CreateContext(): {}\n", SDL_GetError());
            return nullptr;
        }
        Q_SDL_CALL(SDL_GL_MakeCurrent(window->sdlWindow, window->glContext));
        Q_SDL_CALL(SDL_GL_SetSwapInterval(0));
        window->setPosition(glm::ivec2(SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED));
        window->show();

        gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress);

        return window;
    }

    glm::ivec2 Window::getSize() {
        glm::ivec2 size;
        Q_SDL_CALL(SDL_GetWindowSize(sdlWindow, &size.x, &size.y));
        return size;
    }
}
