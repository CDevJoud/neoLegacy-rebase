//For now this file works only on windows with VS2026.
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

#undef ERROR

#include <format>
#include <chrono>

#include <QEventChannels.hpp>

extern neo::QEventChannels qc;

namespace neo::io {
	struct IDELogger {
		IDELogger() {
			qc.qLogBus.subscribe<event::Log>([](const event::Log& log) {
				auto getFormatedTime = []() -> std::string {
					const auto now = std::chrono::system_clock::now();

					const std::time_t currentTime = std::chrono::system_clock::to_time_t(now);
					
					tm pTime{};
					localtime_s(&pTime, &currentTime);

					char time[32];
					std::strftime(time, sizeof(time), "%H:%M:%S ", &pTime);

					return time;
					};

				auto getFormatedSeverity = [](event::Log::Severity s) -> std::string {
					switch (s)
					{
					case neo::event::Log::INFO: return "[INFO]: ";
					case neo::event::Log::WARN: return "[WARN]: ";
					case neo::event::Log::ERROR: return "[ERROR]: ";
					case neo::event::Log::DEBUG: return "[DEBUG]: ";
					case neo::event::Log::FATAL: return "[FATAL]: ";
					default: return "[???]";
					}
					};

				auto fmtTime = getFormatedTime();

				OutputDebugStringA(fmtTime.c_str());

				auto fmtSeverity = getFormatedSeverity(log.severity);
				OutputDebugStringA(fmtSeverity.c_str());

				OutputDebugStringA(log.msg.c_str());

				if (log.loc.has_value()) {
					OutputDebugStringA(" -> ");
					std::string func = std::format(
						"file {}:{} at {}",
						log.loc.value().line(),
						log.loc.value().file_name(),
						log.loc.value().function_name()
					);

					OutputDebugStringA(func.c_str());
				}

				OutputDebugStringA("\n");

				});
		}
	}instance;
}

#endif