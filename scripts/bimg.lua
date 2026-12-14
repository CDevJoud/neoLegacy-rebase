project "bimg"
	kind "StaticLib"
	language "C++"

	defines {
		"ASTCENC_F16C=0",
		"ASTCENC_NEON=0",
	}

	includedirs {
		"../lib/bimg/include",
		"../lib/bimg/3rdparty/astc-encoder/include",
		"../lib/bx/include"
	}

	files {
		"../lib/bimg/include/**",
		"../lib/bimg/src/image.cpp",
		"../lib/bimg/src/image_encode_wic.cpp",
		"../lib/bimg/src/image_wic.h",
		"../lib/bimg/src/bimg_p.h",
		"../lib/bimg/src/config.h",

		"../lib/bimg/3rdparty/astc-encoder/astcenc-amalgamated.cpp",
		"../lib/bimg/3rdparty/astc-encoder/source/astcenc_symbolic_physical.cpp",
		"../lib/bimg/3rdparty/astc-encoder/source/**.h",
	}

	configuration {}

	removeflags {
		"FloatFast", -- astc-encoder doesn't work with it.
	}

	configuration { "linux-*" }
		buildoptions {
			"-fPIC",
		}

	configuration { "vs*" }
		buildoptions { "/Zc:__cplusplus", "/Zc:preprocessor" }
		includedirs {"../lib/bx/include/compat/msvc/"}

	configuration { "Debug" }
		defines {
			"BX_CONFIG_DEBUG=1",
		}
		targetdir "../bin/Debug/x64"
		objdir "../build/obj/Debug/x64/bimg"
		flags { "Cpp20", "Symbols" }

	configuration { "Release" }
		defines {
			"BX_CONFIG_DEBUG=0",
		}
		targetdir "../bin/Release/x64"
		objdir "../build/obj/Release/x64/bimg"
		flags { "Cpp20", "Symbols" }

	configuration {}