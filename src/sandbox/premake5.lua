SandboxBinDir = "%{wks.location}/build/bin/" .. OutputDir .. "/sandbox"
SandboxObjDir = "%{wks.location}/build/obj/" .. OutputDir .. "/sandbox"

project "Sandbox"
    kind "StaticLib"
    language "C++"
    cppdialect "C++20"
    staticruntime "Off"
    location("src/sandbox")
    
    targetdir (SandboxBinDir)
    objdir (SandboxObjDir)
    
    files {
        "**.h",
        "**.cpp",
    }
    includedirs {
        ".",
        "%{wks.location}/core",
        "%{wks.location}/src",
        "%{wks.location}/lib",
        IncludeDirs["sdl"],
        IncludeDirs["glm"],
        IncludeDirs["glad"],
        IncludeDirs["stb"],
        IncludeDirs["fxr"],
        IncludeDirs["entt"],
    }
    links {
        "Core",
    }

    filter "configurations:Debug"
        optimize "On"
    filter "configurations:Release"
        symbols "On"