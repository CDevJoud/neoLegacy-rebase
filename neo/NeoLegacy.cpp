#include <Core/IWindow.hpp>
#include <QEventChannels.hpp>

using neo::QEventChannels;
using neo::core::IWindow;
using neo::core::Vec2u;

using neo::event::window::Close;
using neo::event::window::Create;
using neo::event::window::Resize;
using neo::event::Log;

extern QEventChannels qc;

#include <format>

#define NEO_INFO(fmt, ...) qc.qLogBus.post(Log(std::format(fmt, __VA_ARGS__), Log::INFO))
#define NEO_WARN(fmt, ...) qc.qLogBus.post(Log(std::format(fmt, __VA_ARGS__), Log::WARN))
#define NEO_DEBUG(fmt, ...) qc.qLogBus.post(Log(std::format(fmt, __VA_ARGS__), Log::DEBUG))
#define NEO_ERROR(fmt, ...) qc.qLogBus.post(Log(std::format(fmt, __VA_ARGS__), Log::ERROR))
#define NEO_FATAL(fmt, ...) qc.qLogBus.post(Log(std::format(fmt, __VA_ARGS__), Log::FATAL))

typedef std::vector<std::string> Args;

class NeoLegacy {
public:
	
	NeoLegacy(const Args& args) {
		
		registerConsumers();

		NEO_INFO("Running NeoLegacy-rebase. version: unknown");
		NEO_DEBUG("Creating a window with dimension: {}x{}", 1920, 1080);

		windows.push_back(IWindow::createInstance(Vec2u(1920, 1080), u"Minecraft: NeoLegacy"));

	}

	int run() {

		while (!windows.empty()) {
			
			// process events
			for (auto& window : windows) {
				window->performMsgLoop();
			}

			qc.qBus.process();

		}

		return 0;
	}

private:
	inline void registerConsumers() {
		qc.qBus.subscribe<Close>([this](const Close& e) {
			if (e.window) {
				if (e.type == Close::CloseRequest) {
					e.window->close(true);
				}
				else if (e.type == Close::Closed) {
					auto it = std::find_if(windows.begin(), windows.end(), [&e](const std::unique_ptr<IWindow>& a) {
						return a.get() == e.window;
						});
					if (it != windows.end()) {
						windows.erase(it);
					}
				}
			}
			});

		qc.qBus.subscribe<Create>([this](const Create& e) {
			if (e.window) {

			}
			});

		qc.qBus.subscribe<Resize>([this](const Resize& e) {
			if (e.window) {

			}
			});
	}

	std::vector<std::unique_ptr<IWindow>> windows;
};

int main(int argv, char** argc) {
	
	std::vector<std::string> args;
	for (int i = 0; i < argv; i++) {
		args.push_back(argc[i]);
	}

	NeoLegacy neoLegacy(args);
	return neoLegacy.run();
}