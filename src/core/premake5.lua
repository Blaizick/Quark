CoreBinDir = "%{wks.location}/build/bin/" .. OutputDir .. "/core"
CoreObjDir = "%{wks.location}/build/obj/" .. OutputDir .. "/core"

project "Core"
    kind "StaticLib"
    language "C++"
    cppdialect "C++20"
    staticruntime "Off"
    location("src/core")

    targetdir (CoreBinDir)
    objdir (CoreObjDir)
    
    files {
        "**.h",
        "**.cpp",
        "%{wks.location}/lib/glad/src/**.c",
        "%{wks.location}/lib/stb/src/**.cpp",
    }
    includedirs {
        ".",
        "%{wks.location}/src",
        "%{wks.location}/lib",
        IncludeDirs["sdl"],
        IncludeDirs["glm"],
        IncludeDirs["glad"],
        IncludeDirs["stb"],
        IncludeDirs["fxr"],
        IncludeDirs["entt"],
    }
    filter "system:linux"
        libdirs {
            "%{wks.location}/lib/sdl3/lib/windows",
            "%{wks.location}/lib/fxr/lib/windows",
        }
        links {
            "libnethost.a",
            "libSDL_uclib.a",
            -- "SDL3",
            "GL",
        }
    filter "system:windows"
        libdirs {
            "%{wks.location}/lib/sdl3/lib/windows",
            "%{wks.location}/lib/fxr/lib/windows",
        }
        links {
            "nethost",
            "libSDL3",
            -- "SDL3",
            "opengl32",
        }
    filter "configurations:Debug"
        optimize "On"
    filter "configurations:Release"
        symbols "On"