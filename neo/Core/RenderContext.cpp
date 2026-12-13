#include "RenderContext.hpp"
#include <QEventChannels.hpp>

#include <format>

#include <Core/IWindow.hpp>

using neo::QEventChannels;
using neo::event::Log;

extern QEventChannels qc;

#define NEO_INFO(fmt, ...) qc.qLogBus.post(Log(std::format(fmt, __VA_ARGS__), Log::INFO))
#define NEO_WARN(fmt, ...) qc.qLogBus.post(Log(std::format(fmt, __VA_ARGS__), Log::WARN))
#define NEO_DEBUG(fmt, ...) qc.qLogBus.post(Log(std::format(fmt, __VA_ARGS__), Log::DEBUG))
#define NEO_ERROR(fmt, ...) qc.qLogBus.post(Log(std::format(fmt, __VA_ARGS__), Log::ERROR))
#define NEO_FATAL(fmt, ...) qc.qLogBus.post(Log(std::format(fmt, __VA_ARGS__), Log::FATAL))

#include <bx/allocators.h>

namespace neo::core {

	template <size_t Capacity>
	class FixedArrayAllocator final : public bx::AllocatorI
	{
	public:
		alignas(64) uint8_t memory[Capacity];

		FixedArrayAllocator()
			: offset(0)
		{
		}

		void* realloc(
			void* ptr,
			uint64_t size,
			uint64_t align,
			const char* file,
			uint32_t line
		) override
		{
			BX_UNUSED(file, line);

			if (ptr == nullptr)
			{
				if (size == 0)
					return nullptr;

				if (align == 0)
					align = 1;

				const uintptr_t base =
					reinterpret_cast<uintptr_t>(memory);

				const uintptr_t current = base + offset;

				const uintptr_t aligned =
					(current + align - 1) & ~(uintptr_t(align) - 1);

				const size_t padding = aligned - current;
				const size_t required = padding + size;

				if (required > Capacity - offset)
					return nullptr;

				offset += required;

				return reinterpret_cast<void*>(aligned);
			}

			if (size == 0)
			{
				// Bump allocator does not support individual frees.
				return nullptr;
			}

			// Reallocation requires allocating a new block.
			void* newPtr = realloc(
				nullptr, size, align, file, line
			);

			if (newPtr != nullptr)
				memcpy(newPtr, ptr, size);

			return newPtr;
		}

		void reset()
		{
			offset = 0;
		}

	private:
		size_t offset;
	};

	struct ViewContext {
		bgfx::ViewId id;
		const char* name;
	};
	
	typedef FixedArrayAllocator<1024 * 1024> Arena;

	Arena registeries;

	bx::CrtAllocator crtAllocator;

	RenderContext::RenderContext() {
		
	}
	RenderContext::~RenderContext() {

	}

	bool RenderContext::init(IWindow* mainWindow, bgfx::RendererType::Enum type, bool debug) {

		bgfxCB = new BgfxCallBack();

		if (mainWindow == nullptr) {
			NEO_INFO("Init bgfx in headless mode!", "");

			bgfx::Init init{};
			init.type = type;
			init.swapChain.nwh = nullptr;
			init.platformData.type = bgfx::NativeWindowHandleType::Default;
			init.swapChain.width = 0;
			init.swapChain.height = 0;
			init.callback = bgfxCB;
			init.reset = BGFX_RESET_NONE;

			//bgfx::renderFrame();

			if (!bgfx::init(init)) {
				NEO_FATAL("Could not init bgfx RenderContext for: {}", bgfx::getRendererName(type));
				return false;
			}
		}
		else {
			NEO_INFO("Init bgfx RenderContext with res:{}x{}, API: {}",
				mainWindow->getSize().x, mainWindow->getSize().y,
				bgfx::getRendererName(bgfx::RendererType::Enum(type)));

			//bgfx::renderFrame();

			bgfx::Init init{};
			init.type = type;
			init.vendorId = BGFX_PCI_ID_NVIDIA;
			init.swapChain.nwh = mainWindow->getSystemHandle();
			init.platformData.type = bgfx::NativeWindowHandleType::Default;
			init.swapChain.width = mainWindow->getSize().x;
			init.swapChain.height = mainWindow->getSize().y;
			init.reset = BGFX_RESET_NONE;
			init.callback = bgfxCB;

			if (!bgfx::init(init)) {
				NEO_FATAL("Could not init bgfx RenderContext for: {}", bgfx::getRendererName(type));
				return false;
			}

			WindowData data{};

			data.nwh = init.swapChain.nwh;
			data.width = mainWindow->getSize().x;
			data.height = mainWindow->getSize().y;
			data.bIsMain = true;

			bgfx::setViewClear(0, BGFX_CLEAR_COLOR | BGFX_CLEAR_DEPTH, 0x303030FF);
			bgfx::setViewRect(0, 0, 0, data.width, data.height);

			NEO_INFO("bgfx RenderContext has successfully init! Main window assigned to viewId of 0", "");

			backendAPI = type;
			std::string name = "main scene";
			
			auto vc = (ViewContext*)bx::alloc(&registeries, sizeof(ViewContext));
			vc->id = 0;
			vc->name = (char*)malloc(name.length() + 1);
			memset((char*)vc->name, 0, name.length() + 1);
			memcpy((char*)vc->name, name.c_str(), name.length());

			uintptr_t key = bx::bitCast<uintptr_t>(vc);

			windows[key] = data;
			mainWindow->setPrivateData(PrivateData::UUID::NEO_CORE_VIEW_CONTEXT, key);

			if (debug) {
				bgfx::setDebug(BGFX_DEBUG_STATS);
			}
		}

		return true;
	}

	void RenderContext::shutdown() {
		for (auto& [viewId, win] : windows) {
			if (!win.bIsMain && bgfx::isValid(win.fbh)) {
				bgfx::destroy(win.fbh);
			}
			auto vc = bx::bitCast<ViewContext*>(viewId);
			free((char*)vc->name);
		}
		windows.clear();
		bgfx::shutdown();
		delete bgfxCB;
	}
	void RenderContext::beginFrame() {
		for (auto& [viewId, win] : windows) {
			auto vc = bx::bitCast<ViewContext*>(viewId);

			bgfx::setViewRect(vc->id, 0, 0, win.width, win.height);

			if (!win.bIsMain) {
				bgfx::setViewFrameBuffer(vc->id, win.fbh);
			}
			bgfx::touch(vc->id);
		}
	}
	void RenderContext::endFrame(float dt)
	{
		bgfx::dbgTextClear();
		
		bgfx::dbgTextPrintf(0, 0, 0x0F, "FPS: %f", 1/dt);

		bgfx::frame();
	}
	uintptr_t RenderContext::registerWindow(IWindow* window, const std::string& name, bool debug) {

		auto it = std::find_if(windows.begin(), windows.end(), [window](const std::pair<bgfx::ViewId, RenderContext::WindowData>& pair) {
			return pair.second.nwh != window->getSystemHandle();
			});

		if (it == windows.end() && !windows.empty()) {
			return 0;
		}

		bgfx::ViewId viewId = 0xFFFF;
		if (windows.empty()) {
			viewId = 0;
		}
		else {
			viewId = nextViewId++;
		}

		WindowData data{};
		data.nwh	 = window->getSystemHandle();
		data.width	 = window->getSize().x;
		data.height  = window->getSize().y;
		data.bIsMain = false;

		bgfx::SwapChain sc;
		sc.width	 = data.width;
		sc.height	 = data.height;
		sc.nwh		 = data.nwh;

		if (viewId == 0xFFFF) {
			NEO_ERROR("Internal Engine Error, could not instantiate a viewId!", "");
			return 0;
		}

		data.fbh = bgfx::createFrameBuffer(sc);

		if (!bgfx::isValid(data.fbh)) {
			NEO_ERROR("Could not create a frame buffer handle!", "");
			return 0xFFFF;
		}

		bgfx::setViewFrameBuffer(viewId, data.fbh);
		bgfx::setViewClear(viewId, BGFX_CLEAR_COLOR | BGFX_CLEAR_DEPTH, 0x303030FF);
		bgfx::setViewRect(viewId, 0, 0, window->getSize().x, window->getSize().y);
		bgfx::setViewName(viewId, name.c_str(), name.length());

		if (!windows.empty()) {
			if (!windows.begin()->second.bIsMain) {
				if (debug) {
					bgfx::setDebug(BGFX_DEBUG_TEXT, data.fbh);
				}
			}
			else {
				
			}
		}
		if (debug) {
			bgfx::setDebug(BGFX_DEBUG_TEXT, data.fbh);
		}
		auto vc = (ViewContext*)bx::alloc(&registeries, sizeof(ViewContext));

		vc->id = viewId;
		vc->name = (char*)malloc(name.length() + 1);
		memset((char*)vc->name, 0, name.length() + 1);
		memcpy((char*)vc->name, name.c_str(), name.length());

		uintptr_t key = bx::bitCast<uintptr_t>(vc);

		windows[key] = data;

		window->setPrivateData(
			PrivateData::NEO_CORE_VIEW_CONTEXT,
			key
		);

		return key;
	}
	void RenderContext::unregisterWindow(const uintptr_t& viewId) {
		auto it = windows.find(viewId);
		if (it == windows.end()) {
			return;
		}

		if (!it->second.bIsMain && bgfx::isValid(it->second.fbh)) {
			bgfx::destroy(it->second.fbh);
		}

		windows.erase(it);
		nextViewId--;
	}
	void RenderContext::resize(const uintptr_t& viewId, uint32_t width, uint32_t height) {
		auto& win = windows[viewId];

		win.width = width;
		win.height = height;

		if (win.bIsMain) {
			bgfx::SwapChain sc;
			sc.width = width;
			sc.height = height;
			bgfx::reset(BGFX_RESET_NONE, &sc);
			bgfx::setViewRect(0, 0, 0, width, height);
			return;
		}

		/*if (bgfx::isValid(win.fbh)) {
			bgfx::destroy(win.fbh);
		}

		bgfx::SwapChain sc;
		sc.nwh = win.nwh;
		sc.width = width;
		sc.height = height;

		win.fbh = bgfx::createFrameBuffer(sc);

		bgfx::setViewFrameBuffer(viewId, win.fbh);
		bgfx::setViewRect(viewId, 0, 0, width, height);*/

		bgfx::SwapChain sc;
		sc.nwh = win.nwh;
		sc.width = width;
		sc.height = height;

		bgfx::updateSwapChain(win.fbh, sc);
		auto vc = bx::bitCast<ViewContext*>(viewId);

		bgfx::setViewFrameBuffer(vc->id, win.fbh);
		bgfx::setViewRect(vc->id, 0, 0, width, height);

	}
	bgfx::FrameBufferHandle RenderContext::getFrameBufferHandle(const uintptr_t& viewId) {
		return getWindowData(viewId).fbh;
	}
	RenderContext::WindowData RenderContext::getWindowData(const uintptr_t& viewId) {
		auto it = windows.find(viewId);

		if (it == windows.end()) {
			return {};
		}
		else {
			return it->second;
		}
	}
	bool RenderContext::isNoWindowRegistered() const {
		return windows.empty();
	}
}
