#pragma once

class ShaderResourcePacker {
public:
	ShaderResourcePacker();
	~ShaderResourcePacker();

	/*enum Error {
		Unknown = 0x00,

		FileIsNotJson,
		IncludeShaderIsInvalid,
		SrcShaderIsInvalid,
		SrcIsNotAnObject,
		SrcBodyIsNotAnObject,
	};*/

	union Version {
		static Version makeVersion(uint8_t major, uint8_t minor, uint8_t patch);

		struct {
			uint8_t major, minor, patch;
		};

		uint32_t quad = 0;
	};

	struct Config {
		bool useStreamInput = false;
		Version version = { 0 };
	};

	Config& getConfig();

	bool getFile(const std::string& fTag, std::vector<uint8_t>& bytes);

	bool getFile(const std::string& fTag, void*& buffer, size_t& size);

	bool build(const std::string& json, std::vector<uint8_t>& bytes, std::string& msg);

	bool loadBinary(const std::vector<uint8_t>& bytes);

	bool findFileTag(const std::string& tag);
private:

	
	struct File {
		std::string path;
		size_t start, end;

		size_t size;
	};

	std::unordered_map<std::string, File> files;

	Config cfg;

	bx::FileReader fIn;

	char* binary;
};

#ifdef NEO_SHADER_RESOURCE_PACKER_IMPL

#ifdef NEO_SHADER_RESOURCE_PACKER
static void Log(const char* _format, ...) {
	va_list argList;
	va_start(argList, _format);
	vprintf(_format, argList);
	va_end(argList);
}
#else
static void Log(const char* _format, ...) {
	BX_UNUSED(msg);
}
#endif

#include <nlohmann/json.hpp>

typedef std::pair<std::string_view, std::string_view> ShaderTarget;

ShaderResourcePacker::Version ShaderResourcePacker::Version::makeVersion(uint8_t major, uint8_t minor, uint8_t patch) {
	return { major, minor, patch };
}

ShaderResourcePacker::ShaderResourcePacker() : binary(nullptr) {

}

ShaderResourcePacker::~ShaderResourcePacker() {
}

ShaderResourcePacker::Config& ShaderResourcePacker::getConfig() {
	return cfg;
}

static std::string getIncludeShaderPath(const nlohmann::json& data, std::string& msg) {
	if (!data.contains("include_shader")) {
		msg = "the file doesnt have an include_shader tag";
		return {};
	}

	if (!data.find("include_shader").value().is_string()) {
		msg = "include_shader value is not a string";
		return {};
	}

	auto include_shader_path = data["include_shader"].get<std::string>();

	return include_shader_path;
}

static std::string getSrcShaderPath(const nlohmann::json& data, std::string& msg) {
	if (!data.contains("src_shader")) {
		msg = "the file doesnt have a src_shader tag";
		return {};
	}

	if (!data.find("src_shader").value().is_string()) {
		msg = "src_shader value is not a string";
		return {};
	}

	auto src_shader_path = data["src_shader"].get<std::string>();

	return src_shader_path;
}

static const nlohmann::json& getSrcFiles(const nlohmann::json& data, std::string& msg) {
	if (!data.contains("src")) {
		msg = "cant find the srcs tag in order to build";
		return {};
	}

	if (!data.find("src").value().is_object()) {
		msg = "the src tag is not an object";
		return {};
	}

	return data["src"];
}

static const ShaderTarget getShaderTarget(const nlohmann::json& data, std::string& msg) {
	std::string _s = data.dump(4);

	if (!data.contains("vs")) {
		msg = " doesnt contain a vertex shader";
		return {};
	}

	if (!data.contains("fs")) {
		msg = " doesnt contain a fragment shader";
		return {};
	}

	if (!data.find("vs").value().is_string()) {
		msg = " vertex shader value is not a string";
		return {};
	}

	if (!data.find("fs").value().is_string()) {
		msg = " fragment shader value is not a string";
		return {};
	}

	return { data["vs"], data["fs"] };
}

struct ShaderBuildMetaData {
	std::unordered_map<std::string, ShaderTarget> targets;
	std::string include_shader_path;
	std::string src_shader_path;
};

static bool parseJSONdata(const nlohmann::json& data, std::string& msg, ShaderBuildMetaData& md) {
	if (!data.is_object()) {
		msg = "file is not a json";
		return false;
	}

	md.include_shader_path = getIncludeShaderPath(data, msg);

	if (md.include_shader_path.empty()) {
		return false;
	}

	md.src_shader_path = getSrcShaderPath(data, msg);

	if (md.src_shader_path.empty()) {
		return false;
	}

	auto& src_files = getSrcFiles(data, msg);

	if (src_files.empty()) {
		return false;
	}

	for (const auto& shader : src_files.items()) {
		auto& shader_name = shader.key();

		// if there is an already existing shader name then we exit the build stage
		if (md.targets.count(shader_name)) {
			msg = "found a duplicated shader name: " + shader_name;
			return false;
		}

		if (!shader.value().is_object()) {
			msg = "shader: " + shader_name + " is not an object";
			return false;
		}

		auto target = getShaderTarget(shader.value(), msg);

		if (target.first.empty() || target.second.empty()) {
			msg = shader_name + msg;
			return false;
		}

		Log("Preparing %s with %s and %s\n", shader_name.c_str(), target.first.data(), target.second.data());

		md.targets[shader_name] = target;
	}
	return true;
}

// Check for compilation if it succeeded
#define CHK(v) if (v != true) return false

static bool compileShaders(const nlohmann::json& data, ShaderBuildMetaData& md) {
	std::string shaderc_path = "";

	if (data.contains("shaderc")) {
		shaderc_path = data["shaderc"];
	}

	bx::FilePath fPath(bx::Dir::Temp);
	fPath.join("ShaderResourcePacker");

	bx::Error err;
	bx::make(fPath, &err);

	std::string shaderc_cmd = shaderc_path.empty() ? "shaderc" : shaderc_path;

	bx::FilePath shaderc_fPath(shaderc_path.c_str());

	// Sometimes the user may not provide the name of the compiler just the path,
	// we include the shaderc if it is so.
	if (shaderc_fPath.getFileName().isEmpty()) {
		shaderc_cmd += "shaderc";
	}

	const auto& compile = [&md, &shaderc_cmd, &fPath](const std::pair<const std::string, ShaderTarget>& target, const std::string& a1, const std::string& a2, const std::string& a3) {
		std::string arg_vs = " -f " + md.src_shader_path + target.second.first.data() + " -o " + fPath.getPath().getPtr() + "/" + target.first + ".vs." + a1 + "_" + a2 + ".cso --type v --platform " + a1 + " -p " + a3 + " -i " + md.include_shader_path;
		std::string arg_fs = " -f " + md.src_shader_path + target.second.second.data() + " -o " + fPath.getPath().getPtr() + "/" + target.first + ".fs." + a1 + "_" + a2 + ".cso --type f --platform " + a1 + " -p " + a3 + " -i " + md.include_shader_path;
		std::string res = shaderc_cmd + arg_vs;
		int32_t ret = std::system(res.c_str());
		if (ret == bx::kExitFailure) {
			return false;
		}

		res.clear();
		res = shaderc_cmd + arg_fs;
		ret = std::system(res.c_str());
		if (ret == bx::kExitFailure) {
			return false;
		}

		return true;
		};

	for (const auto& target : md.targets) {
		//WINDOWS
		CHK(compile(target, "windows", "d3d11", "s_5_0"));
		CHK(compile(target, "windows", "d3d12", "s_5_0"));
		CHK(compile(target, "windows", "vulkan", "spirv10-10"));
		CHK(compile(target, "windows", "gl", "330"));

		//LINUX
		CHK(compile(target, "linux", "gl", "330"));
		CHK(compile(target, "linux", "vulkan", "spirv10-10"));

		//MACOS
		CHK(compile(target, "osx", "metal", "metal"));
		//CHK(compile(target, "osx", "vulkan", "spirv10-10"));

		//ANDROID
		CHK(compile(target, "android", "gl", "330"));
		CHK(compile(target, "android", "vulkan", "spirv10-10"));
	}

	return true;
}

#define WINDOWS 0x01
#define LINUX   0x02
#define MACOX   0x03
#define ANDROID 0x04

#define VULKAN  0x10
#define GL      0x20
#define D3D11   0x30
#define D3D12   0x40
#define METAL   0x50

bool ShaderResourcePacker::build(const std::string& json, std::vector<uint8_t>& bytes, std::string& msg) {
	ShaderBuildMetaData md;
	nlohmann::json data = nlohmann::json::parse(json);
	if (!parseJSONdata(data, msg, md)) {
		msg = "Parsing stage error: " + msg;
		return false;
	}

	/*if (!compileShaders(data, md)) {
		msg = "Compile stage error: unknown";
		return false;
	}*/

	bx::FilePath fPath(bx::Dir::Temp);
	fPath.join("ShaderResourcePacker");

	size_t contentHeaderSize = 0;

	class MemoryWriter {
	public:
		MemoryWriter(std::vector<uint8_t>& bytes) : bytes(bytes) {

		}

		void byte(uint8_t byte) {
			this->bytes.push_back(byte);
		}

		void word(uint16_t word) {
			union {
				uint16_t value;
				struct {
					uint8_t low;
					uint8_t high;
				};
			}data{};

			data.value = word;

			this->byte(data.low);
			this->byte(data.high);
		}

		void dword(uint32_t dword) {
			union {
				uint32_t value;
				struct {
					uint16_t low, high;
				};
			}data{};

			data.value = dword;

			this->word(data.low);
			this->word(data.high);
		}

		void qword(uint64_t qword) {
			union {
				uint64_t value;
				struct {
					uint32_t low, high;
				};
			}data{};
			data.value = qword;
			this->dword(data.low);
			this->dword(data.high);
		}
	private:
		std::vector<uint8_t>& bytes;
	};

	MemoryWriter mw(bytes);

	// Magic number value in text .SRP
	uint32_t signature = 0x5052532e;

	mw.dword(signature);

	Version version = Version::makeVersion(1, 0, 0);

	mw.dword(version.quad);

	mw.qword(0);

	const auto& readObj = [&fPath, &contentHeaderSize](const std::pair<const std::string, ShaderTarget>& target, const std::string& a1, const std::string& a2) {
		std::string cso_vs_name = fPath.getPath().getPtr() + std::string("/") + target.first + ".vs." + a1 + "_" + a2 + ".cso";
		std::string cso_fs_name = fPath.getPath().getPtr() + std::string("/") + target.first + ".fs." + a1 + "_" + a2 + ".cso";

		bx::FileReader cso_vs, cso_fs;


		};

	for (const auto& target : md.targets) {
		
		//Compiled Shader Object file
		readObj(target, "windows", "vulkan");
	}

	return true;
}

bool ShaderResourcePacker::loadBinary(const std::vector<uint8_t>& bytes) {
	return false;
}


#endif