solution "3makJoud"
	location "build"
	configurations { "Debug", "Release" }
	platforms { "x64" }

	project "neo-Legacy"
		kind "ConsoleApp"
		language "C++"
		includedirs {
			"neo/",
			"lib/bx/include/",
			"lib/bimg/include",
			"lib/bgfx/include"
		}

		links { "bx", "bimg", "bimg_encode", "bimg_decode", "bgfx" }

		files { 
			"neo/**.cpp", 
			"neo/**.hpp", 
			"neo/**.vs", 
			"neo/**.fs",
			"neo/**.c",
			"neo/**.h",
			"neo/varying.def.sc"
		}

		flags {
			"Cpp20",
			"Symbols",
			"FullSymbols"
		}

		configuration { "vs20* or mingw*" }
			buildoptions { "/Zc:__cplusplus", "/Zc:preprocessor" }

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

	group "libs"
	dofile "bx.lua"
	dofile "bimg.lua"
	dofile "bimg_encode.lua"
	dofile "bimg_decode.lua"
	dofile "bgfx.lua"

	group "tools"
	dofile "bin2c.lua"
	dofile "shaderc.lua"
	dofile "meta.lua"
	dofile "shaderpacker.lua"