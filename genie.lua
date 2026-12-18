solution "3makJoud"
	location "build"
	configurations { "Debug", "Release" }
	platforms { "x64" }

	dofile "scripts/neoLegacy.lua"

	group "libs"
	dofile "scripts/bx.lua"
	dofile "scripts/bimg.lua"
	dofile "scripts/bimg_encode.lua"
	dofile "scripts/bimg_decode.lua"
	dofile "scripts/bgfx.lua"

	group "tools"
	dofile "scripts/bin2c.lua"
	dofile "scripts/shaderc.lua"
	dofile "scripts/meta.lua"
	dofile "scripts/shaderpacker.lua"

	dofile "scripts/tests.lua"