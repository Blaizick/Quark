add_library(core STATIC
        ${CMAKE_SOURCE_DIR}/lib/glad/src/glad.c
        ${CMAKE_SOURCE_DIR}/lib/stb/src/stb.cpp    
        TimeManager.h
        TimeManager.cpp    
        Core.cpp
        Core.h
        Objects.h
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
        scripting/Scripting.h
        scripting/Scripting.cpp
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
        scripting/InteropStructs.h
        scripting/MonoReflectionManager.h
        scripting/MonoBehaviourWrapperComponent.h
)

target_include_directories(core PUBLIC
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/lib/sdl3/include
        ${CMAKE_SOURCE_DIR}/lib/glm/include
        ${CMAKE_SOURCE_DIR}/lib/glad/include
        ${CMAKE_SOURCE_DIR}/lib
        ${CMAKE_SOURCE_DIR}/lib/stb/include
        ${CMAKE_SOURCE_DIR}/lib/fxr/include
        ${CMAKE_SOURCE_DIR}/lib/entt/src
)

if (WIN32)

 add_custom_command(
         TARGET core POST_BUILD
         COMMAND ${CMAKE_COMMAND} -E copy_if_different
         ${CMAKE_SOURCE_DIR}/lib/sdl3/bin/SDL3.dll
         $<TARGET_FILE_DIR:sandbox>
 )
 add_custom_command(
         TARGET core POST_BUILD
         COMMAND ${CMAKE_COMMAND} -E copy_if_different
         ${CMAKE_SOURCE_DIR}/lib/sdl3/bin/SDL3.dll
         $<TARGET_FILE_DIR:editor>
 )

 add_custom_command(
         TARGET core POST_BUILD
         COMMAND ${CMAKE_COMMAND} -E copy_if_different
         ${CMAKE_SOURCE_DIR}/lib/fxr/bin/nethost.dll
         $<TARGET_FILE_DIR:sandbox>
 )
 add_custom_command(
         TARGET core POST_BUILD
         COMMAND ${CMAKE_COMMAND} -E copy_if_different
         ${CMAKE_SOURCE_DIR}/lib/fxr/bin/nethost.dll
         $<TARGET_FILE_DIR:editor>
 )

 target_link_libraries(core PUBLIC
         ${CMAKE_SOURCE_DIR}/lib/sdl3/lib/libSDL3.dll.a
         ${CMAKE_SOURCE_DIR}/lib/fxr/lib/nethost.lib
         opengl32
 )
elseif(UNIX AND NOT APPLE)

 find_package(SDL3 REQUIRED)
 find_package(OpenGL REQUIRED)

 add_custom_command(
         TARGET core POST_BUILD
         COMMAND ${CMAKE_COMMAND} -E copy_if_different
         ${CMAKE_SOURCE_DIR}/lib/fxr/bin/libnethost.so
         $<TARGET_FILE_DIR:sandbox>
 )
 add_custom_command(
         TARGET core POST_BUILD
         COMMAND ${CMAKE_COMMAND} -E copy_if_different
         ${CMAKE_SOURCE_DIR}/lib/fxr/bin/libnethost.so
         $<TARGET_FILE_DIR:editor>
 )

 target_link_libraries(core PUBLIC
         ${CMAKE_SOURCE_DIR}/lib/fxr/lib/libnethost.a
         SDL3
         GL
 )
endif()
