
#include "InspectorPanel.h"

namespace QuarkEditor{
    void drawComponent(const char* label, std::function<void()> remove, std::function<void()> draw){
        ImGui::PushID(0);

        const ImGuiTreeNodeFlags treeNodeFlags = ImGuiTreeNodeFlags_DefaultOpen | ImGuiTreeNodeFlags_Framed | ImGuiTreeNodeFlags_SpanAvailWidth | ImGuiTreeNodeFlags_AllowOverlap | ImGuiTreeNodeFlags_FramePadding;
		ImVec2 contentRegionAvailable = ImGui::GetContentRegionAvail();

		ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2{ 4, 4 });
		float lineHeight = GImGui->Font->LegacySize + GImGui->Style.FramePadding.y * 2.0f;
		ImGui::Separator();
		bool opened = ImGui::TreeNodeEx(label, treeNodeFlags);
		ImGui::PopStyleVar();
		ImGui::SameLine(contentRegionAvailable.x - lineHeight * 0.5f);
        if (ImGui::Button("-")){
            remove();
            ImGui::TreePop();
            ImGui::PopID();
            return;
        }
        if (opened){
            draw();
            ImGui::TreePop();
        }

        ImGui::PopID();
    }

    void InspectorPanel::draw(){
        ImGui::Begin("Inspector");

        auto go = sceneHierarchyPanel->selectedEntity;
        if (go) {
            if (go.hasComponent<NameComponent>()) {
                drawComponent("Name", 
                    [&go](){
                    go.removeComponent<NameComponent>();
                }, [&go](){
                    auto& name = go.getComponent<NameComponent>();
                    ImGui::InputText("Name", &name.name);
                });
            }

            if (go.hasComponent<TransformComponent>()) {
                drawComponent("Transform", 
                    [&go](){
                    go.removeComponent<TransformComponent>();
                }, [&go](){
                    auto& tr = go.getComponent<TransformComponent>();
                    ImGui::DragFloat2("Position", glm::value_ptr(tr.position), 0.1f);
                    ImGui::DragFloat2("Size", glm::value_ptr(tr.size), 0.1f);
                    ImGui::DragFloat("Rotation", &tr.rotation, 0.5f);
                });
            }

            if (go.hasComponent<CameraComponent>()) {
                drawComponent("Camera", 
                    [&go](){
                    go.removeComponent<CameraComponent>();
                }, [&go](){
                    auto& cam = go.getComponent<CameraComponent>();
                    ImGui::DragFloat("Zoom", &cam.zoom, 0.5f);
                });
            }

            auto monoReflectionManager = Core::instance->scriptsManager->monoReflectionManager;
            auto monoBehs = Core::instance->scriptsManager->getAllMonoBehaviourTypes();
            for (int i = 0; i < monoBehs.size(); i++) {
                ImGui::PushID(i);
                std::string name = Core::instance->scriptsManager->getMonoBehaviourTypeName(monoBehs[i]);
                if (ScriptsManager::Component_Has((uint32_t)go.entity, monoBehs[i])) {
                    auto compGcHandlePtr = ScriptsManager::Component_Get((uint32_t)go.entity, monoBehs[i]);

                    auto compTypeId = monoBehs[i];
                    drawComponent(name.c_str(), 
                        [&go, &compTypeId](){
                        ScriptsManager::Component_Remove((uint32_t)go.entity, compTypeId);
                    }, [&go, &monoReflectionManager, &compGcHandlePtr, &monoBehs, &i](){
                        for (auto& field : Core::instance->scriptsManager->getTypeFields(monoBehs[i])) {
                            if (monoReflectionManager->doTypeMatchesId<int32_t>(field.getType())){
                                int32_t value = field.getInt32Value(compGcHandlePtr);
                                ImGui::DragInt(field.getName().c_str(), &value, 1, INT_MIN, INT_MAX);
                                field.setInt32Value(compGcHandlePtr, value);                       
                            }
                            if (monoReflectionManager->doTypeMatchesId<uint32_t>(field.getType())){
                                uint32_t value = field.getUint32Value(compGcHandlePtr);
                                ImGui::DragScalar(field.getName().c_str(), ImGuiDataType_U32, (void*)&value);
                                field.setUint32Value(compGcHandlePtr, value);
                            }
                            if (monoReflectionManager->doTypeMatchesId<float>(field.getType())){
                                float value = field.getFloatValue(compGcHandlePtr);
                                ImGui::DragFloat(field.getName().c_str(), &value);
                                field.setFloatValue(compGcHandlePtr, value);
                            }
                            if (monoReflectionManager->doTypeMatchesId<bool>(field.getType())){
                                bool value = field.getBooleanValue(compGcHandlePtr);
                                ImGui::Checkbox(field.getName().c_str(), &value);
                                field.setBooleanValue(compGcHandlePtr, value);
                            }
                            if (monoReflectionManager->doTypeMatchesId<std::string>(field.getType())){
                                std::string value = field.getStringValue(compGcHandlePtr);
                                ImGui::InputText(field.getName().c_str(), &value);
                                field.setStringValue(compGcHandlePtr, value);
                            }
                        }
                    });
                }
                ImGui::PopID();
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

                auto monoBehs = Core::instance->scriptsManager->getAllMonoBehaviourTypes();
                for (int i = 0; i < monoBehs.size(); i++){
                    ImGui::PushID(i);
                    std::string name = Core::instance->scriptsManager->getMonoBehaviourTypeName(monoBehs[i]);
                    if (ImGui::Button(name.c_str())){
                        if (!ScriptsManager::Component_Has((uint32_t)go.entity, monoBehs[i])){
                            ScriptsManager::Component_Add((uint32_t)go.entity, monoBehs[i]);
                        }
                    }
                    ImGui::PopID();
                }

                ImGui::PopID();
                ImGui::EndPopup();
            }
        }

        ImGui::End();
    }
}
