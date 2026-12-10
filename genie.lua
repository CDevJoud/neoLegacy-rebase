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

		links { "bx" }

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

		configuration "Release"
			targetdir "bin/Release/x64"
			objdir "build/obj/Release/x64"
			flags { "Cpp20", "Symbols" }
			libdirs { "bin/Release/x64/" }

	project "bx"
		kind "StaticLib"
		language "C++"

		includedirs {
			"lib/bx/include",
			"lib/bx/3rdparty"
		}

		files {
			"lib/bx/include/**.h",
			"lib/bx/include/**.inl",
			"lib/bx/src/**.cpp",
			"lib/bx/scripts/**.natvis"
		}

		configuration { "osx* or ios*" }
			buildoptions {
				"-funwind-tables",
			}

		configuration {}

		configuration { "not vs*" }
			buildoptions {
				"-Wpedantic",
			}

		configuration { "vs*" }
			buildoptions { "/Zc:__cplusplus", "/Zc:preprocessor" }
			includedirs {"lib/bx/include/compat/msvc/"}

		configuration { "linux-*" }
			buildoptions {
				"-fPIC",
			}

		configuration {}

		configuration { "Debug" }
			defines {
				"BX_CONFIG_DEBUG=1",
			}
			targetdir "bin/Debug/x64"
			objdir "build/obj/Debug/x64"
			flags { "Cpp20", "Symbols" }

		configuration { "Release" }
			defines {
				"BX_CONFIG_DEBUG=0",
			}
			targetdir "bin/Release/x64"
			objdir "build/obj/Release/x64"
			flags { "Cpp20", "Symbols" }

		configuration {}