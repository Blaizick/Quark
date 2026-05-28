#pragma once

#include <vector>
#include <algorithm>

#include "core/scene/Scene.h"
#include "core/scene/GameObject.h"
#include "core/scene/BaseComponents.h"
#include "core/graphics/Camera.h"

#include <imgui/imgui.h>

using namespace Quark;

namespace QuarkEditor{
    class SceneHierarchyPanel{
    public:
        Scene* scene;
        GameObject selectedEntity;

        SceneHierarchyPanel(Scene* scene) : scene(scene) {}

        void init();
        void draw();
    };
}