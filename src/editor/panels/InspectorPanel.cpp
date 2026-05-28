

#include "InspectorPanel.h"

namespace QuarkEditor{
    void InspectorPanel::draw(){
        ImGui::Begin("Inspector");

        auto go = sceneHierarchyPanel->selectedEntity;
        if (go) {
            if (go.hasComponent<NameComponent>()) {
                auto& name = go.getComponent<NameComponent>();

                ImGui::PushID(0);
                bool header = ImGui::CollapsingHeader("Name", ImGuiTreeNodeFlags_DefaultOpen);
                ImGui::PopID();
                if (header) {
                    ImGui::InputText("Name", &name.name);
                }
            }

            if (go.hasComponent<TransformComponent>()) {
                auto& tr = go.getComponent<TransformComponent>();

                if (ImGui::CollapsingHeader("Transform", ImGuiTreeNodeFlags_DefaultOpen)) {
                    ImGui::DragFloat2("Position", glm::value_ptr(tr.position), 0.1f);
                    ImGui::DragFloat2("Size", glm::value_ptr(tr.size), 0.1f);
                    ImGui::DragFloat("Rotation", &tr.rotation, 0.5f);
                }
            }

            if (go.hasComponent<CameraComponent>()) {
                auto& cam = go.getComponent<CameraComponent>();

                if (ImGui::CollapsingHeader("Camera", ImGuiTreeNodeFlags_DefaultOpen)) {
                    ImGui::DragFloat("Zoom", &cam.zoom, 0.5f);
                }
            }

            ImGui::PushID(0);
            bool addCompBtn = ImGui::Button("Add Component");
            ImGui::PopID();

            if (addCompBtn) {
                ImGui::OpenPopup("Add Component");
            }

            if (ImGui::BeginPopup("Add Component")) {
                ImGui::PushID(1);
                ImGui::Text("Add Component");

                if (ImGui::Button("Name")) {
                    if (!go.hasComponent<NameComponent>()) {
                        go.addComponent<NameComponent>();
                    }
                }
                if (ImGui::Button("Transform")) {
                    if (!go.hasComponent<TransformComponent>()) {
                        go.addComponent<TransformComponent>();
                    }
                }
                if (ImGui::Button("Camera")) {
                    if (!go.hasComponent<CameraComponent>()) {
                        go.addComponent<CameraComponent>();
                    }
                }

                ImGui::PopID();
                ImGui::EndPopup();
            }
        }

        ImGui::End();
    }
}
