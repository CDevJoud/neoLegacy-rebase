#pragma once
#include <string>
#include <optional>
#include <source_location>

struct IEvent {
	virtual ~IEvent() {}
	[[nodiscard]] virtual const char const* name() const = 0;
};
#ifdef ERROR
#undef ERROR
#endif

//forward declerations
namespace neo::core {
	class IWindow;
}

namespace neo::event {

	struct Log : IEvent {
		enum Severity {
			INFO = 0x02,
			WARN = 0x06,
			ERROR = 0x04,
			DEBUG = 0x07,
			FATAL = 0x4f //Maybe
		};
		Severity severity;
		std::string msg;
		std::string channel = "default";
		std::optional<std::source_location> loc;

		explicit Log(
			const std::string m = "",
			Severity s = Severity::INFO,
			std::optional<std::source_location> loc = std::nullopt,
			const std::string& channel = "default"
		) : severity(s), msg(m), channel(channel), loc(loc) {}

		[[nodiscard]] virtual const char const* name() const override { return "neo.event.log"; }
	};

	namespace window {
		struct Close : IEvent {
			enum Type {
				CloseRequest,
				Closed
			};

			explicit Close(core::IWindow* window, Type type = Type::CloseRequest) : window(window), type(type) {}

			core::IWindow* window;
			Type type;
			[[nodiscard]] virtual const char const* name() const override { return "neo.event.window.close"; }
		};

		struct Resize : IEvent {
			explicit Resize(core::IWindow* window, uint32_t width, uint32_t height) : window(window), width(width), height(height) {}

			core::IWindow* window;
			uint32_t width, height;

			[[nodiscard]] virtual const char const* name() const override { return "neo.event.window.resize"; }
		};

		struct Create : IEvent {
			explicit Create(core::IWindow* window) : window(window) {}

			core::IWindow* window;

			[[nodiscard]] virtual const char const* name() const override { return "neo.event.window.create"; }
		};
	}
}