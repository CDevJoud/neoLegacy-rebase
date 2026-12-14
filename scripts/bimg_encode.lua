project "bimg_encode"
	kind "StaticLib"
	language "C++"

	includedirs {
		"../lib/bimg/include",
		"../lib/bimg/3rdparty",
		"../lib/bimg/3rdparty/astc-encoder/include",
		"../lib/bimg/3rdparty/iqa/include",
		"../lib/bimg/3rdparty/nvtt",
		"../lib/bimg/3rdparty/tinyexr/deps/miniz",

		"../lib/bx/include"
	}

	files {
		"../lib/bimg/include/**",
		"../lib/bimg/src/image_encode.*",
		"../lib/bimg/src/image_cubemap_filter.*",
		"../lib/bimg/3rdparty/libsquish/**.cpp",
		"../lib/bimg/3rdparty/libsquish/**.h",
		"../lib/bimg/3rdparty/edtaa3/edtaa3-amalgamated.cpp",
		"../lib/bimg/3rdparty/edtaa3/**.h",
		"../lib/bimg/3rdparty/etc1/etc1-amalgamated.cpp",
		"../lib/bimg/3rdparty/etc1/**.h",
		"../lib/bimg/3rdparty/etcpak/etcpak-amalgamated.cpp",
		"../lib/bimg/3rdparty/etcpak/**.hpp",
		"../lib/bimg/3rdparty/nvtt/nvtt-*.cpp",
		"../lib/bimg/3rdparty/nvtt/nvtt.cpp",
		"../lib/bimg/3rdparty/nvtt/**.h",
		"../lib/bimg/3rdparty/pvrtc/pvrtc-amalgamated.cpp",
		"../lib/bimg/3rdparty/pvrtc/**.h",
		"../lib/bimg/3rdparty/tinyexr/**.h",
		"../lib/bimg/3rdparty/iqa/include/**.h",
		"../lib/bimg/3rdparty/iqa/source/**.c"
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
		objdir "../build/obj/Debug/x64"
		flags { "Cpp20", "Symbols" }

	configuration { "Release" }
		defines {
			"BX_CONFIG_DEBUG=0",
		}
		targetdir "../bin/Release/x64"
		objdir "../build/obj/Release/x64"
		flags { "Cpp20", "Symbols" }

	configuration {}