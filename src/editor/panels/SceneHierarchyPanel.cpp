#include "SceneHierarchyPanel.h"

namespace QuarkEditor{
    void SceneHierarchyPanel::init(){
    }
    void SceneHierarchyPanel::draw(){
        ImGui::Begin("Hierarchy");
        int i = 0;
        auto& registry = Core::instance->sceneManager->scene->registry;
        for (auto entity : registry.view<entt::entity>())
        {
            GameObject go = GameObject(entity, Core::instance->sceneManager->scene.get());
            bool selected = go == selectedEntity;

            ImGui::PushID(i++);
            ImGuiTreeNodeFlags flags = (selected ? ImGuiTreeNodeFlags_Selected : 0) | ImGuiTreeNodeFlags_OpenOnArrow;

            std::string name;
            if (go.hasComponent<NameComponent>()){
                auto nameComponent = go.getComponent<NameComponent>();
                name = std::string(nameComponent.name);
            }
            else{
                name = std::string("Unnamed");
            }

            bool opened = ImGui::TreeNodeEx((void*)(uint64_t)(uint32_t)go.entity, flags, name.c_str());

            if (ImGui::IsItemClicked()){
                if (selected) {
                    selectedEntity = GameObject::Null;
                }
                else {
                    selectedEntity = go;
                }
            }

            if (opened){
                ImGui::TreePop();
            }

            if (ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
                ImGui::OpenPopup("Context Menu");
            }

            if (ImGui::BeginPopup("Context Menu")) {
                if (ImGui::Button("Create GameObject")) {
                    scene->createGameObject();
                    ImGui::CloseCurrentPopup();
                }

                ImGui::EndPopup();
            }

            ImGui::PopID();
        
        }
        ImGui::End();
    }
}