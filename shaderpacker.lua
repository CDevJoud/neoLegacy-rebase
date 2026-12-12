project "shaderpacker"
    kind "ConsoleApp"    
    language "C++"
    includedirs {
        "tools/shaderpacker/",
    }

    files {
        "tools/**.cpp",
        "tools/**.hpp"
    }

    flags {
		"Cpp20",
		"Symbols"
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