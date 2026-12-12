#pragma once
#include <memory>
#include <string>

#include <Core/PrivateData.hpp>

namespace neo::core {

	struct Vec2u {
		Vec2u() = default;
		Vec2u(uint32_t x, uint32_t y) : x(x), y(y) {}
		uint32_t x = 0, y = 0;
	};

	class IWindow : public PrivateData {
	public:

		static std::unique_ptr<IWindow> createInstance(Vec2u size, const std::u16string& title);

		virtual ~IWindow();

		virtual void* getSystemHandle() const = 0;

		virtual Vec2u getPosition() const = 0;

		virtual void setPosition(const Vec2u& position) const = 0;

		virtual Vec2u getSize() const = 0;

		virtual void setSize(const Vec2u& size) const = 0;

		virtual void setTitle(const std::u16string& title) const = 0;

		virtual void setVisibile(bool value) const = 0;

		virtual std::u16string getTitle() const = 0;

		virtual void close(bool destroyWindow = false) = 0;

		virtual bool isOpen() const = 0;

		virtual void performMsgLoop() = 0;
	};
}