#pragma once

#include <functional>

#include <glm/gtc/type_ptr.hpp>
#include <imgui.h>
#include <imgui/imgui_internal.h>
#include <imgui/imconfig.h>
#include <imgui/misc/cpp/imgui_stdlib.h>

#include "SceneHierarchyPanel.h"
#include "core/scene/BaseComponents.h"
#include "core/scripting/Scripting.h"

namespace QuarkEditor{
    class InspectorPanel{
    public:
        std::shared_ptr<SceneHierarchyPanel> sceneHierarchyPanel;
        
        InspectorPanel(const std::shared_ptr<SceneHierarchyPanel>& sceneHierarchyPanel) : sceneHierarchyPanel(sceneHierarchyPanel) {}
    
        void draw();
    };
}