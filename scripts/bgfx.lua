project "bgfx"
	kind "StaticLib"

	language "C++"

	includedirs {
		"../lib/bgfx/3rdparty",
		"../lib/bgfx/include"
	}

	configuration { "linux-*" }
		includedirs {
			"../lib/bgfx/3rdparty/directx-headers/include/directx",
			"../lib/bgfx/3rdparty/directx-headers/include",
			"../lib/bgfx/3rdparty/directx-headers/include/wsl/stubs"
		}

	configuration { "vs* or mingw*", "not durango" }
		includedirs {
			"../lib/bgfx/3rdparty/directx-headers/include/directx",
		}

	configuration { "android*" }
		links {
			"EGL",
			"GLESv2",
		}

	configuration { "winstore*" }
		linkoptions {
			"/ignore:4264" -- LNK4264: archiving object file compiled with /ZW into a static library; note that when authoring Windows Runtime types it is not recommended to link with a static library that contains Windows Runtime metadata
		}

	configuration { "*clang*" }
		buildoptions {
			"-Wno-microsoft-enum-value", -- enumerator value is not representable in the underlying type 'int'
			"-Wno-microsoft-const-init", -- default initialization of an object of const type '' without a user-provided default constructor is a Microsoft extension
		}

	configuration { "ios* or tvos* or xros*" }
		buildoptions { "-x objective-c++" }

	configuration { "osx*" }
		buildoptions { "-x objective-c++" }  -- additional build option for osx
		linkoptions {
			"-framework Cocoa",
			"-framework IOKit",
			"-framework OpenGL",
			"-framework QuartzCore",
			"-weak_framework Metal",
			"-weak_framework MetalKit",
			"-weak_framework VideoToolbox",
			"-weak_framework CoreMedia",
			"-weak_framework CoreVideo",
		}

	configuration { "not NX32", "not NX64" }
		includedirs {
			-- NX has EGL headers modified...
			"../lib/bgfx/3rdparty/khronos",
		}

	configuration {}

	includedirs {
		"../lib/bgfx/include",
		"../lib/bimg/include",
		"../lib/bx/include"
	}

	files {
		"../lib/bgfx/include/**.h",
		"../lib/bgfx/src/**.cpp",
		"../lib/bgfx/src/**.h",
		"../lib/bgfx/scripts/**.natvis"
	}

	removefiles {
		"../lib/bgfx/src/**.bin.h"
	}

	excludes {
		"../lib/bgfx/src/amalgamated.**",
	}

	configuration { "vs*" }
		buildoptions { "/Zc:__cplusplus", "/Zc:preprocessor" }

	configuration { "Debug" }
		defines {
			"BX_CONFIG_DEBUG=1",
		}
		targetdir "../bin/Debug/x64"
		objdir "../build/obj/Debug/x64/bgfx"
		flags { "Cpp20", "Symbols" }

	configuration { "Release" }
		defines {
			"BX_CONFIG_DEBUG=0",
		}
		targetdir "../bin/Release/x64"
		objdir "../build/obj/Release/x64/bgfx"
		flags { "Cpp20", "Symbols" }

	configuration {}