#include <Core/IWindow.hpp>
#include <QEventChannels.hpp>

#include <format>

#define NEO_INFO(fmt, ...) qc.qLogBus.post(Log(std::format(fmt, __VA_ARGS__), Log::INFO))
#define NEO_WARN(fmt, ...) qc.qLogBus.post(Log(std::format(fmt, __VA_ARGS__), Log::WARN))
#define NEO_DEBUG(fmt, ...) qc.qLogBus.post(Log(std::format(fmt, __VA_ARGS__), Log::DEBUG))
#define NEO_ERROR(fmt, ...) qc.qLogBus.post(Log(std::format(fmt, __VA_ARGS__), Log::ERROR))
#define NEO_FATAL(fmt, ...) qc.qLogBus.post(Log(std::format(fmt, __VA_ARGS__), Log::FATAL))

using neo::QEventChannels;

using neo::core::IWindow;
using neo::core::Vec2u;

using neo::event::Log;

using neo::event::window::Create;
using neo::event::window::Resize;
using neo::event::window::Close;

extern QEventChannels qc;

//NOTE ITS VERY SIMPLE FUNCTION, IT SHOULD NEVER BE USED IN REAL PRODUCTION USAGE
std::string u16Tou8(const std::u16string& str) {
	std::string _str;
	for (const auto& ch16 : str) {
		_str.push_back(static_cast<char>(ch16));
	}
	return _str;
}

int main() {
	Vec2u lastSize = {};

	//Register Events callbacks
	qc.qBus.subscribe<Close>([](const Close& e) {
		if (e.window != nullptr) {
			if (e.type == Close::CloseRequest) {
				e.window->close(true);
			} else if (e.type == Close::Closed) {
				NEO_DEBUG("Window Closed!", "");
			}
		}
		});

	qc.qBus.subscribe<Create>([](const Create& e) {
		if (e.window != nullptr) {
			NEO_DEBUG (
				"Window Created with title: {}, dimension of: {}x{}", 
				u16Tou8(e.window->getTitle()),
				e.window->getSize().x, 
				e.window->getSize().y
			);

			e.window->setVisibile(true);
		}
		});

	qc.qBus.subscribe<Resize>([&lastSize](const Resize& e) {
		if (e.window != nullptr) {
			NEO_DEBUG(
				"Window resized from {}x{} -> {}x{}",
				lastSize.x, lastSize.y,
				e.width, e.height
			);
			lastSize = { e.width, e.height };
		}
		});
	
	std::unique_ptr<IWindow> window = IWindow::createInstance({ 1920, 1080 }, u"Minecraft: NeoLegacy, Window Test");

	while (window->isOpen()) {

		// Handle internal window message loop
		window->performMsgLoop();

		//Process Internal Engine Events
		qc.qBus.process();

	}

	return 0;
}