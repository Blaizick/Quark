#pragma once

#include "panels/GameViewportPanel.h"
#include "panels/SceneHierarchyPanel.h"
#include "panels/InspectorPanel.h"

namespace QuarkEditor{
    class Editor{
    public:
        std::shared_ptr<GameViewportPanel> sceneViewportPanel;
        std::shared_ptr<SceneHierarchyPanel> sceneHierarchyPanel;
        std::shared_ptr<InspectorPanel> inspectorPanel;

        Editor(){
            sceneViewportPanel = std::make_shared<GameViewportPanel>();
            sceneHierarchyPanel = std::make_shared<SceneHierarchyPanel>(Core::instance->sceneManager->scene.get());
            inspectorPanel = std::make_shared<InspectorPanel>(sceneHierarchyPanel);
        }

        void init();
        void draw();
        void drawMainDockspace();
    };
}
