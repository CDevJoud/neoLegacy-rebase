project "bimg_decode"
	kind "StaticLib"
	language "C++"

	includedirs {
		"../lib/bimg/include",
		"../lib/bimg/3rdparty",
		"../lib/bimg/3rdparty/tinyexr/deps",

		"../lib/bx/include"
	}

	files {
		"../lib/bimg/include/**",
		"../lib/bimg/src/image_decode*.*"
	}

	includedirs {
		"../lib/bimg/3rdparty/simple-svg/include"
	}

	files {
		"../lib/bimg/3rdparty/simple-svg/include/**.h",
		"../lib/bimg/3rdparty/simple-svg/src/**.cpp"
	}

	defines {
		"AVIF_CODEC_DAV1D",
	}

	includedirs {
		"../lib/bimg/3rdparty/libavif",
		"../lib/bimg/3rdparty/libavif/include",
		"../lib/bimg/3rdparty/libavif/third_party/libyuv/include",
		"../lib/bimg/3rdparty/dav1d",
		"../lib/bimg/3rdparty/dav1d/include"
	}

	files {
		"../lib/bimg/3rdparty/dav1d/dav1d-amalgamated.c",
		"../lib/bimg/3rdparty/dav1d/dav1d-bitdepth-8.c",
		"../lib/bimg/3rdparty/dav1d/dav1d-bitdepth-16.c",
		"../lib/bimg/3rdparty/libavif/libavif-amalgamated.c"
	}

	configuration { "vs*" }
		buildoptions { "/Zc:__cplusplus", "/Zc:preprocessor" }
		includedirs {
			"../lib/bimg/3rdparty/dav1d/include/compat/msvc",
			"../lib/bx/include/compat/msvc/"
		}

	configuration { "gmake or xcode*" }
		buildoptions_c {
			"-std=c11",
		}

	configuration { "linux-*" }
		buildoptions {
			"-fPIC",
		}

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
