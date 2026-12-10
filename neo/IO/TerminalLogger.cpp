#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#endif

#include <format>
#include <chrono>

#ifndef _WIN32
#include <iostream>
#endif

#ifdef ERROR
#undef ERROR
#endif

#include <QEventChannels.hpp>

extern neo::QEventChannels qc;

namespace neo::io {
	static void* hConsole = nullptr;

	struct TerminalLogger {
		TerminalLogger() {
#ifdef _WIN32
			hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

			if (hConsole == INVALID_HANDLE_VALUE) {
				AllocConsole();

				hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

				//2nd attempt to get a handle to std out
				if (hConsole == INVALID_HANDLE_VALUE) {
					MessageBoxA(nullptr, "Couldnt create a terminal for logging.\n\n Exiting...", "Error", MB_ICONERROR | MB_OK);
					ExitProcess(EXIT_FAILURE);
				}
			}
#endif
			qc.qLogBus.subscribe<event::Log>([](const event::Log& log) {
				auto getFormatedTime = []() -> std::string {
					const auto now = std::chrono::system_clock::now();

					const std::time_t currentTime = std::chrono::system_clock::to_time_t(now);
					const std::tm* pTime = std::localtime(&currentTime);

					char time[32];
					std::strftime(time, sizeof(time), "%H:%M:%S ", pTime);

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

#ifdef _WIN32
				SetConsoleTextAttribute(hConsole, log.severity);
				auto fmtTime = getFormatedTime();

				DWORD w;
				WriteConsoleA(hConsole, fmtTime.c_str(), fmtTime.length(), &w, 0);

				auto fmtSeverity = getFormatedSeverity(log.severity);
				WriteConsoleA(hConsole, fmtSeverity.c_str(), fmtSeverity.length(), &w, 0);

				WriteConsoleA(hConsole, log.msg.c_str(), log.msg.length(), &w, 0);

				if (log.loc.has_value()) {
					WriteConsoleA(hConsole, " -> ", 4, &w, 0);
					std::string func = std::format(
						"file {1}:{0} at {2}",
						log.loc.value().line(),
						log.loc.value().file_name(),
						log.loc.value().function_name()
					);

					WriteConsoleA(hConsole, func.c_str(), func.length(), &w, 0);
				}

				WriteConsoleA(hConsole, "\n", 1, &w, 0);

				SetConsoleTextAttribute(hConsole, 0x07);
#else
				auto fmtTime = getFormatedTime();
				auto fmtSeverity = getFormatedSeverity(log.severity);
				std::cout << fmtTime << fmtSeverity << log.msg;

				if (log.loc.has_value()) {
					std::string func = std::format(
						"file {1}:{0} at {2}",
						log.loc.value().line(),
						log.loc.value().file_name(),
						log.loc.value().function_name()
					);
					std::cout << " -> " << func;
				}

				std::cout << "\n";
#endif
				});
		}
	}instance;
}