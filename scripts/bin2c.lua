project "bin2c"
	kind "ConsoleApp"
	language "C++"

	links {
		"bx" 
	}

	flags {
		"Cpp20",
		"Symbols",
		"FullSymbols"
	}

	includedirs {
		"../lib/bx/include/"
	}

	files {
		"../lib/bx/tools/bin2c/bin2c.cpp"
	}

	configuration { "mingw-*" }
		targetextension ".exe"

	configuration { "linux-*" }
		links {
			"pthread",
		}
	configuration { "osx-*" }
		linkoptions {
			"-framework Foundation"
		}

	configuration { "vs20* or mingw*" }
		links {
			"psapi",
		}
		buildoptions { "/Zc:__cplusplus", "/Zc:preprocessor" }

	configuration "Debug"
		targetdir "../bin/Debug/x64"
		objdir "../build/obj/Debug/x64"
		flags { "Cpp20", "Symbols" }
		libdirs { "../bin/Debug/x64/" }
		defines { "BX_CONFIG_DEBUG=1" }

	configuration "Release"
		targetdir "../bin/Release/x64"
		objdir "../build/obj/Release/x64"
		flags { "Cpp20", "Symbols" }
		libdirs { "../bin/Release/x64/" }
		defines { "BX_CONFIG_DEBUG=0" }

	configuration {}