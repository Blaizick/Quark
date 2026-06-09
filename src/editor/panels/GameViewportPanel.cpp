//
// Created by Blaizi on 25.05.2026.
//

#include "GameViewportPanel.h"

namespace QuarkEditor {
    void GameViewportPanel::init() {

    }
    void GameViewportPanel::draw() {
        ImGui::Begin("Scene Viewport");

        ImVec2 viewportPanelSize = ImGui::GetContentRegionAvail();
        auto camera = CameraComponent::getMainCamera(Core::instance->sceneManager->scene.get());
        if (camera){
            camera->viewportSize = glm::ivec2(viewportPanelSize.x, viewportPanelSize.y);
            camera->recalculate();
            if (viewportPanelSize.x != QuarkSandbox::framebuffer->specification.width ||
                viewportPanelSize.y != QuarkSandbox::framebuffer->specification.height)
            {
                QuarkSandbox::framebuffer->specification.width = viewportPanelSize.x;
                QuarkSandbox::framebuffer->specification.height = viewportPanelSize.y;
                QuarkSandbox::framebuffer->invalidate();
            }
            QuarkSandbox::draw();
            uint32_t textureId = QuarkSandbox::framebuffer->colorAttachment;
            ImGui::Image((void*)(intptr_t)textureId,
                viewportPanelSize,
                ImVec2{0, 1},
                ImVec2{1, 0});
        }
        else{
            uint32_t textureId = QuarkSandbox::framebuffer->colorAttachment;
            ImGui::Image((void*)(intptr_t)textureId,
                viewportPanelSize,
                ImVec2{0, 1},
                ImVec2{1, 0});
        }

        ImGui::End();
    }
} // QuarkEditor