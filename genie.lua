solution "3makJoud"
	location "build"
	configurations { "Debug", "Release" }
	platforms { "x64" }

	project "neo-Legacy"
		kind "ConsoleApp"
		language "C++"
		includedirs {
			"neo/",
			"lib/bx/include/"
		}

		links { "bx", "bimg", "bimg_encode" }

		files { "neo/**.cpp", "neo/**.hpp" }

		flags {
			"Cpp20",
			"Symbols",
			"FullSymbols"
		}

		configuration "Debug"
			targetdir "bin/Debug/x64"
			objdir "build/obj/Debug/x64"
			flags { "Cpp20", "Symbols" }
			libdirs { "bin/Debug/x64/" }

		configuration "Release"
			targetdir "bin/Release/x64"
			objdir "build/obj/Release/x64"
			flags { "Cpp20", "Symbols" }
			libdirs { "bin/Release/x64/" }

	group "libs"
	dofile "bx.lua"
	dofile "bimg.lua"
	dofile "bimg_encode.lua"

	group "tools"
	dofile "bin2c.lua"