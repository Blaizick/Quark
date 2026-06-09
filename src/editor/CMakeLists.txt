add_executable(editor
        ${CMAKE_SOURCE_DIR}/lib/imgui/imgui.cpp
        ${CMAKE_SOURCE_DIR}/lib/imgui/imgui_demo.cpp
        ${CMAKE_SOURCE_DIR}/lib/imgui/imgui_draw.cpp
        ${CMAKE_SOURCE_DIR}/lib/imgui/imgui_tables.cpp
        ${CMAKE_SOURCE_DIR}/lib/imgui/imgui_widgets.cpp
        ${CMAKE_SOURCE_DIR}/lib/imgui/backends/imgui_impl_sdl3.cpp
        ${CMAKE_SOURCE_DIR}/lib/imgui/backends/imgui_impl_opengl3.cpp
        ${CMAKE_SOURCE_DIR}/lib/imgui/misc/cpp/imgui_stdlib.cpp
        main.cpp
        QuarkEditor.h
        QuarkEditor.cpp
        panels/SceneHierarchyPanel.h
        panels/SceneHierarchyPanel.cpp
        panels/InspectorPanel.h
        panels/InspectorPanel.cpp
        panels/GameViewportPanel.cpp
        panels/GameViewportPanel.h
        panels/ContentBrowserPanel.cpp
        panels/ContentBrowserPanel.hpp
)
target_include_directories(editor PUBLIC
        ${CMAKE_SOURCE_DIR}/lib/imgui
)
target_link_libraries(editor
        PRIVATE core
        PRIVATE sandbox
)

add_custom_command(
        TARGET editor POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/src/cs/CsClassLib/bin/Debug/CsClassLib.runtimeconfig.json
        $<TARGET_FILE_DIR:editor>
)
add_custom_command(
        TARGET editor POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/src/cs/CsClassLib/bin/Debug/CsClassLib.dll
        $<TARGET_FILE_DIR:editor>
)
add_custom_command(
        TARGET editor POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/assets/image.jpg
        $<TARGET_FILE_DIR:editor>
)
add_custom_command(
        TARGET editor POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:editor>/assets
)

if (WIN32)
 add_custom_command(
         TARGET editor POST_BUILD
         COMMAND ${CMAKE_COMMAND} -E copy_if_different
         ${CMAKE_SOURCE_DIR}/lib/sdl/bin/msvc/SDL3.dll
         $<TARGET_FILE_DIR:editor>
 )
 add_custom_command(
         TARGET editor POST_BUILD
         COMMAND ${CMAKE_COMMAND} -E copy_if_different
         ${CMAKE_SOURCE_DIR}/lib/fxr/bin/windows/nethost.dll
         $<TARGET_FILE_DIR:editor>
 )
#  add_custom_command(
#          TARGET editor POST_BUILD
#          COMMAND ${CMAKE_COMMAND} -E copy_if_different
#          ${CMAKE_SOURCE_DIR}/lib/spdlog/bin/windows/spdlog.dll
#          $<TARGET_FILE_DIR:editor>
#  )
 add_custom_command(
         TARGET editor POST_BUILD
         COMMAND ${CMAKE_COMMAND} -E copy_if_different
         ${CMAKE_SOURCE_DIR}/lib/fmt/bin/windows/fmt.dll
         $<TARGET_FILE_DIR:editor>
 )
endif()