project "shaderpacker"
	kind "ConsoleApp"	
	language "C++"

	includedirs {
		"../tools/shaderpacker/",
		"../lib/bx/include/",
		"../lib/json-develop/single_include/",
	}

	links { "bx" }
	
	files {
		"../tools/shaderpacker/**.cpp",
		"../tools/shaderpacker/**.hpp"
	}
	
	flags {
		"Cpp20",
		"Symbols"
	}
	
	configuration { "vs*" }
		buildoptions { "/Zc:__cplusplus", "/Zc:preprocessor" }

	configuration "Debug"
		defines {
			"BX_CONFIG_DEBUG=1",
		}
		targetdir "../bin/Debug/x64"
		objdir "../build/obj/Debug/x64"
		flags { "Cpp20", "Symbols" }
		libdirs { "../bin/Debug/x64/" }
	
	configuration "Release"
		defines {
			"BX_CONFIG_DEBUG=0",
		}
		targetdir "../bin/Release/x64"
		objdir "../build/obj/Release/x64"
		flags { "Cpp20", "Symbols" }
		libdirs { "../bin/Release/x64/" }