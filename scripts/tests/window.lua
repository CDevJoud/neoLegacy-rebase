project "window"
    kind "ConsoleApp"
    language "C++"

    includedirs {
        "../../neo"
    }

    files {
        "../../neo/Core/QEventBus.cpp",
        "../../neo/Core/IWindow.cpp",
        "../../neo/QEventChannels.cpp",

        "../../neo/QEventChannels.hpp",
        "../../neo/Core/IWindow.hpp",
        "../../neo/Core/QEventBus.hpp",
        "../../neo/IEvent.hpp",
        "../../neo/IO/TerminalLogger.cpp",

        "../../tests/window.cpp"
    }

    excludes {
        "../neo/NeoLegacy.cpp"
    }

    flags {
		"Cpp20",
		"Symbols",
		"FullSymbols"
	}

    configuration { "vs20* or mingw*" }
        files {
            "../../neo/Core/win32/WindowImpl.cpp"
        }

    configuration "Debug"
		targetdir "../../bin/Debug/x64"
		objdir "../../build/obj/Debug/x64"
		flags { "Cpp20", "Symbols" }
		libdirs { "../../bin/Debug/x64/" }
		defines { "BX_CONFIG_DEBUG=1" }

	configuration "Release"
		targetdir "../../bin/Release/x64"
		objdir "../../build/obj/Release/x64"
		flags { "Cpp20", "Symbols" }
		libdirs { "../../bin/Release/x64/" }
		defines { "BX_CONFIG_DEBUG=0" }