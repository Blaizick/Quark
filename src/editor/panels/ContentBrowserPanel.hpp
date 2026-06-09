#pragma once

#include <string>
#include <filesystem>

#include "imgui/imgui.h"

#include "core/File.h"
#include "core/Sprite.h"
#include "core/resources/ResourceManager.hpp"

using namespace Quark;

namespace QuarkEditor {
    class ContentBrowserPanel{
    public:
        PathDef projectRootDir = PathDef("C:\\Projects\\Project17\\sandbox-project");
        PathDef currentDir = projectRootDir;

        ObjectHandle directoryTextureHandle = nullptr;
        ObjectHandle fileTextureHandle = nullptr;

        static constexpr float ThumbnailSize = 64.0f;
        static constexpr float Padding = 16.0f;
        static constexpr float CellSize = ThumbnailSize + Padding;

        void init();
        void draw();
        void exit();    
    };
}