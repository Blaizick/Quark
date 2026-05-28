EditorBinDir = "%{wks.location}/build/bin/" .. OutputDir .. "/editor"
EditorObjDir = "%{wks.location}/build/obj/" .. OutputDir .. "/editor"

project "Editor"
    kind "ConsoleApp"
    language "C++"
    cppdialect "C++20"
    staticruntime "Off"
    location("src/editor")
    
    targetdir (EditorBinDir)
    objdir (EditorObjDir)
    
    files {
        "**.h",
        "**.cpp",
        "%{wks.location}/lib/imgui/*.cpp",
        "%{wks.location}/lib/imgui/misc/cpp/imgui_stdlib.cpp",
        "%{wks.location}/lib/imgui/backends/imgui_impl_sdl3.cpp",
        "%{wks.location}/lib/imgui/backends/imgui_impl_opengl3.cpp",
    }
    includedirs {
        ".",
        "%{wks.location}/core",
        "%{wks.location}/sandbox",
        "%{wks.location}/src",
        "%{wks.location}/lib",
        IncludeDirs["sdl"],
        IncludeDirs["glm"],
        IncludeDirs["glad"],
        IncludeDirs["stb"],
        IncludeDirs["fxr"],
        IncludeDirs["entt"],
        IncludeDirs["imgui"],
    }
    links {
        "Sandbox",
        -- "Core",
    }
    -- filter "system:linux"
    --     libdirs {
    --         "%{wks.location}/lib/fxr/lib",
    --     }
    --     links {
    --         "nethost",
    --         "SDL3",
    --         "GL",
    --     }

    postbuildcommands {
        "{COPYFILE} %{wks.location}/src/cs/CsClassLib/bin/Debug/CsClassLib.runtimeconfig.json " .. EditorBinDir .. "/CsClassLib.runtimeconfig.json",
        "{COPYFILE} %{wks.location}/src/cs/CsClassLib/bin/Debug/CsClassLib.dll " .. EditorBinDir .. "/CsClassLib.dll",
        "{COPYFILE} %{wks.location}/assets/image.jpg " .. EditorBinDir .. "/image.jpg",
    }

    filter "system:linux"
        postbuildcommands {
            "{COPYFILE} %{wks.location}/lib/fxr/bin/linux/libnethost.so " .. EditorBinDir .. "/libnethost.so",
            "{COPYFILE} %{wks.location}/lib/sdl3/bin/linux/libSDL3.so " .. EditorBinDir .. "/libSDL3.so",
        }
    filter "system:windows"
        postbuildcommands {
            "{COPYFILE} %{wks.location}/lib/fxr/bin/windows/nethost.dll " .. EditorBinDir .. "/nethost.dll",
            "{COPYFILE} %{wks.location}/lib/sdl3/bin/windows/SDL3.dll " .. EditorBinDir .. "/SDL3.dll",
        }
    filter "configurations:Debug"
        optimize "On"
    filter "configurations:Release"
        symbols "On"