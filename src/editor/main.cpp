//
// Created by Blaizi on 19.05.2026.
//

#include <core/Core.h>

#include "imgui/imgui.h"
#include "imgui/backends/imgui_impl_sdl3.h"
#include "imgui/backends/imgui_impl_opengl3.h"
#include <SDL3/SDL.h>

#include "sandbox/Sandbox.h"
#include "core/Window.h"

#if defined(IMGUI_IMPL_OPENGL_ES2)
#include <SDL3/SDL_opengles2.h>
#else
#include <SDL3/SDL_opengl.h>
#endif

#ifdef __EMSCRIPTEN__
#include "../libs/emscripten/emscripten_mainloop_stub.h"
#endif

#include "QuarkEditor.h"

using namespace Quark;

namespace QuarkEditor{
    static std::shared_ptr<Editor> editor = nullptr;
}

using namespace QuarkEditor;

int main(int, char**)
{
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        printf("Error: SDL_Init(): %s\n", SDL_GetError());
        return 1;
    }

#if defined(IMGUI_IMPL_OPENGL_ES2)
    // GL ES 2.0 + GLSL 100 (WebGL 1.0)
    const char* glsl_version = "#version 100";
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, 0);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
#elif defined(IMGUI_IMPL_OPENGL_ES3)
    // GL ES 3.0 + GLSL 300 es (WebGL 2.0)
    const char* glsl_version = "#version 300 es";
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, 0);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
#elif defined(__APPLE__)
    // GL 3.2 Core + GLSL 150
    const char* glsl_version = "#version 150";
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG); // Always required on Mac
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 2);
#else
    // GL 3.0 + GLSL 130
    const char* glsl_version = "#version 130";
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, 0);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
#endif

    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);
    float main_scale = SDL_GetDisplayContentScale(SDL_GetPrimaryDisplay());
    SDL_WindowFlags window_flags = SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIDDEN | SDL_WINDOW_HIGH_PIXEL_DENSITY;
    SDL_Window* window = SDL_CreateWindow("Quark Editor", (int)(1280 * main_scale), (int)(800 * main_scale), window_flags);
    if (window == nullptr)
    {
        printf("Error: SDL_CreateWindow(): %s\n", SDL_GetError());
        return 1;
    }
    SDL_GLContext gl_context = SDL_GL_CreateContext(window);
    if (gl_context == nullptr)
    {
        printf("Error: SDL_GL_CreateContext(): %s\n", SDL_GetError());
        return 1;
    }

    SDL_GL_MakeCurrent(window, gl_context);
    SDL_GL_SetSwapInterval(1); // Enable vsync
    SDL_SetWindowPosition(window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    SDL_ShowWindow(window);

    if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress))
    {
        printf("Failed to initialize GLAD\n");
        return 1;
    }

    Core::instance->window = std::make_shared<Window>(window, gl_context);
    QuarkSandbox::init();

    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;         // Enable Docking
    io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;       // Enable Multi-Viewport / Platform Windows
    //io.ConfigViewportsNoAutoMerge = true;
    //io.ConfigViewportsNoTaskBarIcon = true;

    ImGui::StyleColorsDark();
    //ImGui::StyleColorsLight();

    ImGuiStyle& style = ImGui::GetStyle();
    ImVec4* colors = style.Colors;

    auto rgb = [](int r, int g, int b, float a = 1.0f)
    {
        return ImVec4(r / 255.f, g / 255.f, b / 255.f, a);
    };

    const ImVec4 bg         = rgb(22, 25, 37);
    const ImVec4 bgAlt      = rgb(36, 40, 60);
    const ImVec4 bgLight    = rgb(50, 50, 50);
    const ImVec4 accent     = rgb(133, 0, 247);
    const ImVec4 accentHover= rgb(150, 40, 255);
    const ImVec4 text       = rgb(255, 255, 255);
    const ImVec4 textDim    = rgb(136, 136, 136);

    colors[ImGuiCol_Text]                 = text;
    colors[ImGuiCol_TextDisabled]         = textDim;

    colors[ImGuiCol_WindowBg]             = bg;
    colors[ImGuiCol_ChildBg]              = bg;
    colors[ImGuiCol_PopupBg]              = rgb(33, 33, 33);

    colors[ImGuiCol_Border]               = rgb(55, 55, 55);
    colors[ImGuiCol_BorderShadow]         = ImVec4(0,0,0,0);

    colors[ImGuiCol_FrameBg]              = bgAlt;
    colors[ImGuiCol_FrameBgHovered]       = accentHover;
    colors[ImGuiCol_FrameBgActive]        = accent;

    colors[ImGuiCol_TitleBg]              = bg;
    colors[ImGuiCol_TitleBgActive]        = bg;
    colors[ImGuiCol_TitleBgCollapsed]     = bg;

    colors[ImGuiCol_MenuBarBg]            = bgAlt;

    colors[ImGuiCol_ScrollbarBg]          = bg;
    colors[ImGuiCol_ScrollbarGrab]        = rgb(55, 55, 55);
    colors[ImGuiCol_ScrollbarGrabHovered] = accentHover;
    colors[ImGuiCol_ScrollbarGrabActive]  = accent;

    colors[ImGuiCol_CheckMark]            = accent;

    colors[ImGuiCol_SliderGrab]           = accent;
    colors[ImGuiCol_SliderGrabActive]     = accentHover;

    colors[ImGuiCol_Button]               = bgAlt;
    colors[ImGuiCol_ButtonHovered]        = accentHover;
    colors[ImGuiCol_ButtonActive]         = accent;

    colors[ImGuiCol_Header]               = bgLight;
    colors[ImGuiCol_HeaderHovered]        = accentHover;
    colors[ImGuiCol_HeaderActive]         = accent;

    colors[ImGuiCol_Separator]            = rgb(55, 55, 55);
    colors[ImGuiCol_SeparatorHovered]     = accentHover;
    colors[ImGuiCol_SeparatorActive]      = accent;

    colors[ImGuiCol_ResizeGrip]           = accent;
    colors[ImGuiCol_ResizeGripHovered]    = accentHover;
    colors[ImGuiCol_ResizeGripActive]     = accent;

    colors[ImGuiCol_Tab]                  = bgAlt;
    colors[ImGuiCol_TabHovered]           = accentHover;
    colors[ImGuiCol_TabActive]            = accent;
    colors[ImGuiCol_TabSelected]          = accent;
    colors[ImGuiCol_TabDimmed]            = bg;
    colors[ImGuiCol_TabDimmedSelected]    = bgAlt;

    colors[ImGuiCol_DockingPreview]       = rgb(133, 0, 247, 0.7f);

    colors[ImGuiCol_PlotLines]            = text;
    colors[ImGuiCol_PlotLinesHovered]     = accent;
    colors[ImGuiCol_PlotHistogram]        = accent;
    colors[ImGuiCol_PlotHistogramHovered] = accentHover;

    colors[ImGuiCol_TableHeaderBg]        = bgLight;
    colors[ImGuiCol_TableBorderStrong]    = rgb(55, 55, 55);
    colors[ImGuiCol_TableBorderLight]     = rgb(46, 46, 46);

    colors[ImGuiCol_TextSelectedBg]       = rgb(133, 0, 247, 0.45f);

    colors[ImGuiCol_DragDropTarget]       = accent;

    colors[ImGuiCol_NavCursor]            = accent;
    colors[ImGuiCol_NavWindowingHighlight]= accent;
    colors[ImGuiCol_NavHighlight]         = accent;

    // style.WindowRounding    = 8.0f;
    // style.ChildRounding     = 8.0f;
    // style.FrameRounding     = 6.0f;
    // style.PopupRounding     = 8.0f;
    // style.GrabRounding      = 6.0f;
    // style.ScrollbarRounding = 6.0f;
    // style.TabRounding       = 6.0f;

    // style.FrameBorderSize   = 1.0f;
    // style.WindowBorderSize  = 1.0f;

    style.ScaleAllSizes(main_scale);        // Bake a fixed style scale. (until we have a solution for dynamic style scaling, changing this requires resetting Style + calling this again)
    style.FontScaleDpi = main_scale;        // Set initial font scale. (in docking branch: using io.ConfigDpiScaleFonts=true automatically overrides this for every window depending on the current monitor)
    
    io.ConfigDpiScaleFonts = true;          // [Experimental] Automatically overwrite style.FontScaleDpi in Begin() when Monitor DPI changes. This will scale fonts but _NOT_ scale sizes/padding for now.
    io.ConfigDpiScaleViewports = true;      // [Experimental] Scale Dear ImGui and Platform Windows when Monitor DPI changes.
    io.Fonts->AddFontFromFileTTF("assets/fonts/OpenSans-Regular.ttf", 16.0f);
    io.FontDefault = io.Fonts->AddFontFromFileTTF("assets/fonts/OpenSans-Regular.ttf", 16.0f);

    // When viewports are enabled we tweak WindowRounding/WindowBg so platform windows can look identical to regular ones.
    if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
    {
        // style.WindowRounding = 5.3f;
        // style.FrameRounding = 2.3f;
        // style.ScrollbarRounding = 0;
        style.Colors[ImGuiCol_WindowBg].w = 1.0f;
    }

    // Setup Platform/Renderer backends
    ImGui_ImplSDL3_InitForOpenGL(window, gl_context);
    ImGui_ImplOpenGL3_Init(glsl_version);

    ImVec4 clear_color = ImVec4(0.025f, 0.025f, 0.025f, 1.00f);

    QuarkEditor::editor = std::make_shared<Editor>();
    editor->init();

    bool done = false;
#ifdef __EMSCRIPTEN__
    io.IniFilename = nullptr;
    EMSCRIPTEN_MAINLOOP_BEGIN
#else
    while (!done)
#endif
    {
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            ImGui_ImplSDL3_ProcessEvent(&event);
            if (event.type == SDL_EVENT_QUIT)
                done = true;
            if (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED && event.window.windowID == SDL_GetWindowID(window))
                done = true;
        }

        if (SDL_GetWindowFlags(window) & SDL_WINDOW_MINIMIZED)
        {
            SDL_Delay(10);
            continue;
        }

        Core::instance->update();

        auto size = Core::instance->window->getSize();
        glViewport(0, 0, size.x, size.y);

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();

        editor->draw();

        ImGui::Render();
        glViewport(0, 0, (int)io.DisplaySize.x, (int)io.DisplaySize.y);
        glClearColor(clear_color.x * clear_color.w, clear_color.y * clear_color.w, clear_color.z * clear_color.w, clear_color.w);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
        {
            SDL_Window* backup_current_window = SDL_GL_GetCurrentWindow();
            SDL_GLContext backup_current_context = SDL_GL_GetCurrentContext();
            ImGui::UpdatePlatformWindows();
            ImGui::RenderPlatformWindowsDefault();
            SDL_GL_MakeCurrent(backup_current_window, backup_current_context);
        }

        SDL_GL_SwapWindow(window);
    }
#ifdef __EMSCRIPTEN__
    EMSCRIPTEN_MAINLOOP_END;
#endif

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();

    SDL_GL_DestroyContext(gl_context);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}