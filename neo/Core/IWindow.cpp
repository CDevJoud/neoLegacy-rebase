#include "IWindow.hpp"

extern std::unique_ptr<neo::core::IWindow> createWindowBackendInstance(neo::core::Vec2u, const std::u16string& title);

namespace neo::core {
    std::unique_ptr<IWindow> neo::core::IWindow::createInstance(Vec2u size, const std::u16string& title) {
        return createWindowBackendInstance(size, title);
    }
    IWindow::~IWindow() {}
}