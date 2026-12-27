#define NEO_SHADER_RESOURCE_PACKER
#define NEO_SHADER_RESOURCE_PACKER_IMPL
#include <vector>
#include <unordered_map>
#include <string>

#include <bx/commandline.h>
#include <bx/file.h>
#include <bx/os.h>

#include <ShaderResourcePacker.hpp>

static bx::CommandLineOption options[] = {
	{ 'h', "help", 0, NULL, "Display this help and exit." },
	{ 'v', "version", 0, NULL, "Display the program version." },
	{ 'a', "about", 0, NULL, "Display about the program and its purpose."},
	{ 'f', "file", 1, "<in:fname>", "Include the json file name that is needed to generate the srp file." },
	{ 'g', "gen", 1, "<out:fname>", "Generate a template file. useful for beginners who is not familar with the tool." }
};

static auto version() -> void {
	bx::printf("\n"
		"/~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n"
		"/|ShaderPacker, an application to packetize shaders compiled by \n"
		"/|bgfx shaderc to a single distribution unit, version 1.0.0.\n"
		"/|Copyright 2026-2027 Joud Kandeel. All rights reserved.\n"
		"/|License: https://github.com/CDevJoud/neoLegacy-rebase/blob/main/LICENSE\n"
		"/~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n"
	);
}

static auto help(const char* errMsg = NULL) -> void {
	if (errMsg != NULL) {
		bx::printf("Error:\n%s\n\n", errMsg);
	}

	version();

	bx::Error err;
	bx::write(bx::getStdOut(), options, BX_COUNTOF(options), &err);

	bx::printf("\n");
}

static auto generateTemplate(const char* fName) -> void {
	bx::Error err;

	bx::FileWriter file;
 	if (!file.open(fName, false, &err)) {
		bx::printf("Error: \n%s\n\n", err.getMessage());
		return;
	}
	file.seek(0, bx::Whence::Begin);
	const char* _template = R"({
	"include_shader": "your include shader directory",
	"src_shader": "your shader src directory",
	"src": {
		"tag": {
			"vertex": "",
			"fragment": ""
		},
		"tag2": {
			
		}
	}
})";

	file.write(_template, bx::strLen(_template), &err);

	if (!err.isOk()) {
		bx::printf("Error: \n%s\n\n", err.getMessage());
		return;
	}

	file.close();
}

auto main(int32_t argc, char** argv) -> int32_t {
	bx::DefaultAllocator allocator;
	bx::CommandLineArgs args(&allocator, argc, argv);

	bx::CommandLine cmdLine(args.getArgc(), args.getArgv(), options, BX_COUNTOF(options));

	if (cmdLine.hasArg('h', "help")) {
		help();
		return bx::kExitSuccess;
	}

	if (cmdLine.hasArg('v', "version")) {
		version();
		return bx::kExitSuccess;
	}

	int32_t positional = 1;

	const char* inFile = cmdLine.findOption('g');
	if (inFile != NULL) {
		inFile = NULL != inFile ? inFile : cmdLine.getPositional(positional++);

		bx::FilePath fPath = NULL != inFile ? inFile : "";
		if (fPath.isEmpty()) {
			help("Input File must be specified!");
			return bx::kExitFailure;
		}

		generateTemplate(inFile);
		return bx::kExitSuccess;
	}

	inFile = cmdLine.findOption('f');
	if (inFile != NULL) {
		inFile = NULL != inFile ? inFile : cmdLine.getPositional(positional++);

		bx::FilePath fPath = NULL != inFile ? inFile : "";
		if (fPath.isEmpty()) {
			help("Input File must be specified!");
			return bx::kExitFailure;
		}

		bx::Error err;
		bx::FileReader fReader;
		if (!fReader.open(fPath, &err)) {
			help("Input File must be specified!");
			return bx::kExitFailure;
		}

		auto fullPath = fPath.getPath();

		int32_t size = 0;
		size = fReader.seek(0, bx::Whence::End) - fReader.seek(0, bx::Whence::Begin);
		
		fReader.seek(0, bx::Whence::Begin);

		char* buffer = (char*)bx::alloc(&allocator, size + 1);
		bx::memSet(buffer, 0, size + 1);
		fReader.read(buffer, size, &err);

		ShaderResourcePacker srp;
		
		version();

		std::string msg;
		std::vector<uint8_t> bytes;
		if (!srp.build(buffer, bytes, msg)) {
			bx::printf("%s\n", msg.c_str());
			return bx::kExitFailure;
		}

		if (bytes.empty()) {
			return bx::kExitFailure;
		}

		bx::FileWriter fWriter;
		std::string outPath = fPath.getPath().getPtr();
		outPath += fPath.getBaseName().getPtr();
		outPath += ".srp";
		fWriter.open(outPath.c_str(), false, &err);

		if (!err.isOk()) {
			return bx::kExitFailure;
		}

		fWriter.write(bytes.data(), bytes.size(), &err);
		
		fWriter.close();
	}
	
	const char* unknown = cmdLine.findUnknownOption();
	if (unknown != NULL) {
		char error[256];
		bx::snprintf(error, BX_COUNTOF(error), "Unknown option %s.", unknown);
		help(error);
		return bx::kExitFailure;
	}

	if (argc == 1) {
		help();
		return bx::kExitFailure;
	}

	bx::printf("\n\nDone.");

	return bx::kExitSuccess;
}