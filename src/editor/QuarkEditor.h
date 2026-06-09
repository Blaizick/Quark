#pragma once

#include "panels/GameViewportPanel.h"
#include "panels/SceneHierarchyPanel.h"
#include "panels/InspectorPanel.h"
#include "panels/ContentBrowserPanel.hpp"

namespace QuarkEditor{
    class Editor{
    public:
        std::shared_ptr<GameViewportPanel> sceneViewportPanel;
        std::shared_ptr<SceneHierarchyPanel> sceneHierarchyPanel;
        std::shared_ptr<InspectorPanel> inspectorPanel;
        std::shared_ptr<ContentBrowserPanel> contentBrowserPanel;

        Editor(){
            sceneViewportPanel = std::make_shared<GameViewportPanel>();
            sceneHierarchyPanel = std::make_shared<SceneHierarchyPanel>(Core::instance->sceneManager);
            inspectorPanel = std::make_shared<InspectorPanel>(sceneHierarchyPanel);
            contentBrowserPanel = std::make_shared<ContentBrowserPanel>();
        }

        void init();
        void draw();
        void drawMainDockspace();
    };
}
