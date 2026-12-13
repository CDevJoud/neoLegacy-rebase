#include <Core/IWindow.hpp>
#include <QEventChannels.hpp>
#include <Core/RenderContext.hpp>

#include <bgfx/bgfx.h>
#include <bx/commandline.h>
#include <bimg/bimg.h>

#include <main.fs.h>
#include <main.vs.h>

using neo::QEventChannels;
using neo::core::IWindow;
using neo::core::Vec2u;
using neo::core::RenderContext;
using neo::core::PrivateData;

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

//NOTE ITS VERY SIMPLE FUNCTION, IT SHOULD NEVER BE USED IN REAL PRODUCTION USAGE
std::string u16Tou8(const std::u16string& str) {
	std::string _str;
	for (const auto& ch16 : str) {
		_str.push_back(static_cast<char>(ch16));
	}
	return _str;
}

class NeoLegacy {
public:
	
	NeoLegacy(int32_t argc, const char* const* argv) :
		renderCtx(nullptr),
		bIsRenderCtxInit(false) {

		bx::CommandLine cmdLine(argc, argv);
		
		type = bgfx::RendererType::Agc;

		std::string renderer = cmdLine.findOption('\0', "renderer");
		
		bIsHeadless = cmdLine.hasArg("headless");

		
		if (renderer == "d3d12") {
			type = bgfx::RendererType::Direct3D12;
		} else if (renderer == "d3d11") {
			type = bgfx::RendererType::Direct3D11;
		} else if(renderer == "gl") {
			type = bgfx::RendererType::OpenGL;
		} else if (renderer == "vulkan") {
			type = bgfx::RendererType::Vulkan;
		} else {
			type = bgfx::RendererType::Direct3D11;
		}

		renderCtx = std::make_unique<RenderContext>();
		
		registerConsumers();

		NEO_INFO("Running NeoLegacy-rebase. version: unknown", "");
		NEO_DEBUG("Creating a window with dimension: {}x{}", 1920, 1080);

		windows.push_back(IWindow::createInstance(Vec2u(1920, 1080), u"Minecraft: NeoLegacy"));	
		//windows.push_back(IWindow::createInstance(Vec2u(1920, 1080), u"Minecraft: NeoLegacy"));	
		
	}

	struct Vertex {
		float x, y, z;
		uint32_t abgr;
	};

	int run() {

		qc.qBus.process();
		
		bgfx::VertexLayout vLayout;

		vLayout.begin()
			.add(bgfx::Attrib::Position, 3, bgfx::AttribType::Float)
			.add(bgfx::Attrib::Color0, 4, bgfx::AttribType::Uint8, true)
			.end();

		Vertex vertices[] = {
			{-0.5f, -0.5f, -0.5f, 0xFFFF0000}, // 0
			{ 0.5f, -0.5f, -0.5f, 0xFF00FF00}, // 1
			{ 0.5f,  0.5f, -0.5f, 0xFF0000FF}, // 2
			{-0.5f,  0.5f, -0.5f, 0xFF0000FF}, // 3
			{-0.5f, -0.5f,  0.5f, 0xFF00FF00}, // 4
			{ 0.5f, -0.5f,  0.5f, 0xFFFF0000}, // 5
			{ 0.5f,  0.5f,  0.5f, 0xFF00FF00}, // 6
			{-0.5f,  0.5f,  0.5f, 0xFF0000FF}  // 7
		};

		uint16_t indices[] = {
			// Back
			0, 2, 1,
			0, 3, 2,

			// Front
			4, 5, 6,
			4, 6, 7,

			// Left
			0, 4, 7,
			0, 7, 3,

			// Right
			1, 2, 6,
			1, 6, 5,

			// Bottom
			0, 1, 5,
			0, 5, 4,

			// Top
			3, 7, 6,
			3, 6, 2
		};

		bgfx::VertexBufferHandle vbh = bgfx::createVertexBuffer(bgfx::makeRef(vertices, sizeof(vertices)), vLayout);

		bgfx::IndexBufferHandle ibh = bgfx::createIndexBuffer(bgfx::makeRef(indices, sizeof(indices)));

		bgfx::ShaderHandle vsh = bgfx::createShader(bgfx::makeRef(main_vs_windows_vulkan, sizeof(main_vs_windows_vulkan)));
		bgfx::ShaderHandle fsh = bgfx::createShader(bgfx::makeRef(main_fs_windows_vulkan, sizeof(main_fs_windows_vulkan)));

		bgfx::ProgramHandle program = bgfx::createProgram(vsh, fsh, true);

		bgfx::setName(vbh, "cube_vertex");
		bgfx::setName(ibh, "cube_index");

		bgfx::setViewName(0, "scene");

		bx::Vec3 rot = { 0.0f, 0.0f, 0.0f };

		int64_t lastTime = bx::getHPCounter();

		while (!windows.empty()) {
			
			int64_t now = bx::getHPCounter();

			float dt = float(now - lastTime) / float(bx::getHPFrequency());
			// process events
			for (auto& window : windows) {
				window->performMsgLoop();
			}
			
			qc.qBus.process();

			if (bIsRenderCtxInit) {
				renderCtx->beginFrame();
			}

			bgfx::setState(BGFX_STATE_WRITE_RGB | BGFX_STATE_WRITE_A | BGFX_STATE_WRITE_Z
				| BGFX_STATE_DEPTH_TEST_LESS
				| BGFX_STATE_CULL_CCW
				| BGFX_STATE_MSAA);
			
			bgfx::setIndexBuffer(ibh);
			bgfx::setVertexBuffer(0, vbh);

			float view[16];

			const bx::Vec3 at  = { 0.0f, 0.0f,   0.0f };
			const bx::Vec3 eye = { 0.0f, 0.0f,   1.0f };

			bx::mtxLookAt(view, eye, at);

			float proj[16];
			bx::mtxProj(proj, 90, width / (float)height, 0.1, 1000.f, bgfx::getCaps()->homogeneousDepth);

			float transform[16];
			bx::mtxSRT(transform,
				1.0f, 1.0f, 1.0f,
				rot.x, rot.y, rot.z,
				0.0f, 0.0f, 0.0f
			);

			rot.x += 5.0f * dt;
			rot.y += 5.0f * dt;
			rot.z += 2.0f * dt;

			bgfx::setTransform(transform);

			bgfx::setViewTransform(0, view, proj);

			bgfx::submit(0, program);

			bgfx::FrameBufferHandle fbh;
			fbh.idx = 0;

			if (bIsRenderCtxInit) {
				renderCtx->endFrame(dt);
			}

			lastTime = now;
		}


		bgfx::destroy(program);
		bgfx::destroy(vbh);

		if (bIsRenderCtxInit) {
			renderCtx->shutdown();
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
						
						uintptr_t keyViewContext = 0;
						(*(*it)).getPrivateData(PrivateData::UUID::NEO_CORE_VIEW_CONTEXT, keyViewContext);

						renderCtx->unregisterWindow(keyViewContext);
						windows.erase(it);
					}
				}
			}
			});

		qc.qBus.subscribe<Create>([this](const Create& e) {
			if (e.window) {
				//// if there hasnt been any window registered in the RenderContext
				//// this means RenderContext didnt get initalized
				//if (renderCtx->isNoWindowRegistered()) {
				//	if (renderCtx->init(e.window, type)) {
				//		bIsRenderCtxInit = true;
				//		bgfx::setDebug(BGFX_DEBUG_STATS);
				//	}
				//}
				//else {
				//	if (bIsRenderCtxInit) {
				//		renderCtx->registerWindow(e.window, "scene_" + u16Tou8(e.window->getTitle()));
				//	}
				//}
				//e.window->setVisibile(true);

				if (!bIsRenderCtxInit) {
					if (!renderCtx->init(bIsHeadless ? nullptr : e.window, type, true)) {
						auto it = std::find_if(windows.begin(), windows.end(), [&e](const std::unique_ptr<IWindow>& window) {
							return e.window == window.get();
							});
						if (it != windows.end()) {
							windows.erase(it);
						}
						return;
					}
					bIsRenderCtxInit = true;
				}

				renderCtx->registerWindow(e.window, "scene_" + u16Tou8(e.window->getTitle()), true);
				e.window->setVisibile(true);
			}
			});

		qc.qBus.subscribe<Resize>([this](const Resize& e) {
			if (e.window) {

				uintptr_t keyViewContext = 0;
				e.window->getPrivateData(PrivateData::NEO_CORE_VIEW_CONTEXT, keyViewContext);
				renderCtx->resize(keyViewContext, e.width, e.height);
				width = e.width; height = e.height;
			}
			});
	}

	std::vector<std::unique_ptr<IWindow>> windows;
	std::unique_ptr<RenderContext> renderCtx;
	bgfx::RendererType::Enum type;
	bool bIsRenderCtxInit;
	int width, height;
	bool bIsHeadless;
};

int main(int argv, char** argc) {
	NeoLegacy neoLegacy(argv, argc);
	return neoLegacy.run();
}