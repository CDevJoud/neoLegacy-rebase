--- linking errors, this project will be visited later

project "meta"
	kind "ConsoleApp"

	language "C++"

	flags {
		"Cpp20",
		"Symbols",
		"FullSymbols"
	}

	includedirs {
		"lib/bimg/include",
		"lib/bx/include"
	}

	files {
		"lib/bimg/tools/meta/**.cpp",
		"lib/bimg/tools/meta/**.h"
	}

	links {
		"bx"
	}

	configuration { "vs*" }
		buildoptions { "/Zc:__cplusplus", "/Zc:preprocessor" }
		links {
			"psapi",
		}
		linkoptions { "/VERBOSE:LIB" }

	configuration "Debug"
		targetdir "bin/Debug/x64"
		objdir "build/obj/Debug/x64"
		flags { "Cpp20", "Symbols" }
		libdirs { "bin/Debug/x64/" }
		defines { "BX_CONFIG_DEBUG=1" }

	configuration "Release"
		targetdir "bin/Release/x64"
		objdir "build/obj/Release/x64"
		flags { "Cpp20", "Symbols" }
		libdirs { "bin/Release/x64/" }
		defines { "BX_CONFIG_DEBUG=0" }

