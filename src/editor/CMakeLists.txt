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
        panels/SceneHierarchyPanel.h
        panels/SceneHierarchyPanel.cpp
        panels/InspectorPanel.h
        panels/InspectorPanel.cpp
        QuarkEditor.h
        QuarkEditor.cpp
        panels/GameViewportPanel.cpp
        panels/GameViewportPanel.h
)
target_include_directories(editor PUBLIC
        ${CMAKE_SOURCE_DIR}/lib/imgui
)
target_link_libraries(editor
        PRIVATE core
        PRIVATE sandbox
)