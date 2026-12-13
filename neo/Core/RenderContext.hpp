#pragma once

#include <Core/QEventBus.hpp>
#include <bgfx/bgfx.h>
#include <Core/BgfxCallBack.hpp>

namespace neo::core {

	//@todo add registerView methods to support splitscreen mode
	class RenderContext {
	public:
		struct WindowData {
			void* nwh = nullptr;
			bgfx::FrameBufferHandle fbh = BGFX_INVALID_HANDLE;
			uint32_t width = 0;
			uint32_t height = 0;
			bool bIsMain = false;
		};

		RenderContext();
		~RenderContext();

		bool init(IWindow* mainWindow, bgfx::RendererType::Enum type, bool debug = false);
		void shutdown();

		void beginFrame();
		void endFrame(float dt);

		uintptr_t registerWindow(IWindow* window, const std::string& viewName, bool debug = false);
		void unregisterWindow(const uintptr_t& key);

		void resize(const uintptr_t& key, uint32_t width, uint32_t height);

		bgfx::FrameBufferHandle getFrameBufferHandle(const uintptr_t& key);

		WindowData getWindowData(const uintptr_t& key);

		bool isNoWindowRegistered() const;

	private:
		bgfx::ViewId nextViewId = 1;

		std::unordered_map<uintptr_t, WindowData> windows;

		bgfx::RendererType::Enum backendAPI = bgfx::RendererType::Enum::Agc;

		BgfxCallBack* bgfxCB = nullptr;
	};
}