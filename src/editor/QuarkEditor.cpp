#include "QuarkEditor.h"

namespace QuarkEditor {
    void Editor::drawMainDockspace() {
        ImGuiWindowFlags window_flags =
                ImGuiWindowFlags_MenuBar |
                ImGuiWindowFlags_NoDocking;

        const ImGuiViewport* viewport =
                ImGui::GetMainViewport();

        ImGui::SetNextWindowPos(viewport->Pos);
        ImGui::SetNextWindowSize(viewport->Size);
        ImGui::SetNextWindowViewport(viewport->ID);

        window_flags |=
                ImGuiWindowFlags_NoTitleBar |
                ImGuiWindowFlags_NoCollapse |
                ImGuiWindowFlags_NoResize |
                ImGuiWindowFlags_NoMove;

        window_flags |=
                ImGuiWindowFlags_NoBringToFrontOnFocus |
                ImGuiWindowFlags_NoNavFocus;

        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);

        ImGui::Begin("Dockspace", nullptr, window_flags);

        ImGui::PopStyleVar(2);

        ImGuiID dockspace_id =
                ImGui::GetID("MainDockspace");

        ImGui::DockSpace(
            dockspace_id,
            ImVec2(0.0f, 0.0f),
            ImGuiDockNodeFlags_PassthruCentralNode
        );

        ImGui::End();
    }

    void Editor::init() {
        sceneViewportPanel->init();
        sceneHierarchyPanel->init();
        contentBrowserPanel->init();
    }

    void Editor::draw() {
        drawMainDockspace();
        ImGui::ShowDemoWindow();

        sceneViewportPanel->draw();
        sceneHierarchyPanel->draw();
        inspectorPanel->draw();
        contentBrowserPanel->draw();
    }
}