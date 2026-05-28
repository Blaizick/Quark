workspace "QuarkEngine"
    architecture "x86_64"
    location(".")
    configurations {
        "Debug", 
        "Release"
    }
    multiprocessorcompile "On"

OutputDir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"

IncludeDirs = {
    ["sdl"] = "%{wks.location}/lib/sdl3/include",
    ["glm"] = "%{wks.location}/lib/glm/include",
    ["glad"] = "%{wks.location}/lib/glad/include",
    ["stb"] = "%{wks.location}/lib/stb/include",
    ["fxr"] = "%{wks.location}/lib/fxr/include",
    ["entt"] = "%{wks.location}/lib/entt/src",
    ["imgui"] = "%{wks.location}/lib/imgui",
}

group "Core"
    include "src/core"
group ""

group "Editor"
    include "src/sandbox"
    include "src/editor"
group ""