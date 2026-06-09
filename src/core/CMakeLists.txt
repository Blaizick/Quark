add_library(core STATIC
        ${CMAKE_SOURCE_DIR}/lib/glad/src/glad.c
        ${CMAKE_SOURCE_DIR}/lib/stb/src/stb.cpp    
        TimeManager.h
        TimeManager.cpp    
        Core.cpp
        Core.h
        Objects.h
        Object.hpp
        debug/Logging.cpp
        debug/Logging.h
        debug/Assert.h
        debug/SDLMacros.h
        File.h
        graphics/Renderer.cpp
        graphics/Renderer.h
        PlaceholderUpdator.h
        structs/Color.h
        structs/Color.cpp
        structs/Structs.h
        Window.h
        Sprite.h
        reflection/Reflection.h
        scene/Scene.h
        scene/Scene.cpp
        scene/GameObject.h
        scene/GameObject.cpp
        scene/BaseComponents.h
        gl/GLFramebuffer.h
        gl/GLFramebuffer.cpp
        gl/Framebuffer.cpp
        gl/Framebuffer.h
        graphics/Camera.cpp
        graphics/Camera.h
        Window.cpp
        scene/Component.cpp
        scene/Component.h
        scripting/Scripting.h
        scripting/Scripting.cpp
        scripting/InteropStructs.h
        scripting/MonoReflectionManager.h
        scripting/MonoBehaviourWrapperComponent.h
        scripting/MonoCachedObjects.h
        scripting/MonoObjectWrapper.h
        resources/Asset.hpp
        resources/ResourceManager.hpp
        resources/ResourceManager.cpp
)

target_include_directories(core PUBLIC
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/lib/sdl/include
        ${CMAKE_SOURCE_DIR}/lib/glm/include
        ${CMAKE_SOURCE_DIR}/lib/glad/include
        ${CMAKE_SOURCE_DIR}/lib
        ${CMAKE_SOURCE_DIR}/lib/stb/include
        ${CMAKE_SOURCE_DIR}/lib/fxr/include
        ${CMAKE_SOURCE_DIR}/lib/entt/src
        # ${CMAKE_SOURCE_DIR}/lib/spdlog/include
        ${CMAKE_SOURCE_DIR}/lib/fmt/include
)

target_compile_options(core PUBLIC /utf-8)

if (WIN32)
 target_link_libraries(core PUBLIC
         ${CMAKE_SOURCE_DIR}/lib/sdl/lib/msvc/SDL3.lib
         ${CMAKE_SOURCE_DIR}/lib/fxr/lib/windows/nethost.lib
        #  ${CMAKE_SOURCE_DIR}/lib/spdlog/lib/windows/spdlog.lib
         ${CMAKE_SOURCE_DIR}/lib/fmt/lib/windows/fmt.lib
         opengl32
 )
elseif(UNIX AND NOT APPLE)

 find_package(SDL3 REQUIRED)
 find_package(OpenGL REQUIRED)

#  add_custom_command(
#          TARGET core POST_BUILD
#          COMMAND ${CMAKE_COMMAND} -E copy_if_different
#          ${CMAKE_SOURCE_DIR}/lib/fxr/bin/libnethost.so
#          $<TARGET_FILE_DIR:editor>
#  )

 target_link_libraries(core PUBLIC
         ${CMAKE_SOURCE_DIR}/lib/fxr/lib/libnethost.a
         SDL3
         GL
 )
endif()
