#include "BgfxCallBack.hpp"
#include <QEventChannels.hpp>

using neo::QEventChannels;
using neo::event::Log;

extern QEventChannels qc;

#include <format>

#define NEO_INFO(fmt, ...) qc.qLogBus.post(Log(std::format(fmt, __VA_ARGS__), Log::INFO))
#define NEO_WARN(fmt, ...) qc.qLogBus.post(Log(std::format(fmt, __VA_ARGS__), Log::WARN))
#define NEO_DEBUG(fmt, ...) qc.qLogBus.post(Log(std::format(fmt, __VA_ARGS__), Log::DEBUG))
#define NEO_ERROR(fmt, ...) qc.qLogBus.post(Log(std::format(fmt, __VA_ARGS__), Log::ERROR))
#define NEO_FATAL(fmt, ...) qc.qLogBus.post(Log(std::format(fmt, __VA_ARGS__), Log::FATAL))

namespace neo::core {
	BgfxCallBack::BgfxCallBack() {}

	void BgfxCallBack::fatal(const char* _filePath, uint16_t _line, bgfx::Fatal::Enum _code, const char* _str) {
		NEO_FATAL("[BGFX] {} -> line: {}, error_code: {}, desc: ", _filePath, _line, static_cast<int>(_code), _str);
	}

	void BgfxCallBack::traceVargs(const char* _filePath, uint16_t _line, const char* _format, va_list _argList) {
		char buffer[1024]{};
		vsnprintf(buffer, sizeof(buffer), _format, _argList);

		std::string msg(buffer);

		msg.erase(std::remove(msg.begin(), msg.end(), '\r'), msg.end());
		msg.erase(std::remove(msg.begin(), msg.end(), '\n'), msg.end());

		NEO_DEBUG("{}", msg);
		
	}

	void BgfxCallBack::profilerBegin(const char* _name, uint32_t _abgr, const char* _filePath, uint16_t _line) {}
	void BgfxCallBack::profilerBeginLiteral(const char* _name, uint32_t _abgr, const char* _filePath, uint16_t _line) {}
	void BgfxCallBack::profilerEnd() {}

	uint32_t BgfxCallBack::cacheReadSize(uint64_t _id) {
		return 0;
	}

	bool BgfxCallBack::cacheRead(uint64_t _id, void* _data, uint32_t _size) {
		return false;
	}

	void BgfxCallBack::cacheWrite(uint64_t _id, const void* _data, uint32_t _size) {}
	void BgfxCallBack::screenShot(const char* _filePath, uint32_t _width, uint32_t _height, uint32_t _pitch, bgfx::TextureFormat::Enum _format, const void* _data, uint32_t _size, bool _yflip) {}
	void BgfxCallBack::captureBegin(uint32_t _width, uint32_t _height, uint32_t _pitch, bgfx::TextureFormat::Enum _format, bool _yflip) {}
	void BgfxCallBack::captureEnd() {}
	void BgfxCallBack::captureFrame(const void* _data, uint32_t _size) {}
}
