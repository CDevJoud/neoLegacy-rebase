#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <Dbt.h>
#include <Core/IWindow.hpp>
#include <QEventChannels.hpp>

extern neo::QEventChannels qc;

#undef ERROR

namespace neo::core::priv_backend {

	LRESULT CALLBACK WndProc(
		HWND hWnd,
		UINT nMsg,
		WPARAM wParam,
		LPARAM lParam
	);

	struct WindowClassInit {
		WindowClassInit() {
			WNDCLASSW wc{};
			wc.hInstance = GetModuleHandleW(nullptr);
			wc.lpszClassName = lpszWindowClass;
			wc.lpfnWndProc = WndProc;

			RegisterClassW(&wc);
		}
		~WindowClassInit() {
			UnregisterClassW(lpszWindowClass, GetModuleHandleA(nullptr));
		}
		LPCWSTR lpszWindowClass = L"neo-legacy Window Class";
	}instance;

	static uint32_t windowCount = 0;
	static uint32_t handleCount = 0;

	const GUID GUID_DEVINTERFACE_HID = { 0x4d1e55b2, 0xf16f, 0x11cf,{ 0x88, 0xcb, 0x00, 0x11, 0x11, 0x00, 0x00, 0x30 } };

	static void setProcessDPIAware() {
		HMODULE shCoreDLL = LoadLibraryA("Shcore.dll");

		if (shCoreDLL) {
			
			typedef HRESULT(WINAPI* PFNSETDPIAWARE)(UINT);
			PFNSETDPIAWARE SetProcessDPIAwareFunc = reinterpret_cast<PFNSETDPIAWARE>(reinterpret_cast<void*>(GetProcAddress(shCoreDLL, "SetProcessDpiAwareness")));

			if (SetProcessDPIAwareFunc) {
				if (SetProcessDPIAwareFunc(2) == E_INVALIDARG) {
					qc.qLogBus.post(event::Log("Failed to set process DPI awareness", event::Log::ERROR, std::source_location::current()));
				}
				else {
					FreeLibrary(shCoreDLL);
					return;
				}
			}
		}
		
		if (shCoreDLL) {
			FreeLibrary(shCoreDLL);
		}

		HMODULE user32DLL = LoadLibraryA("user32.dll");

		if (user32DLL) {
			typedef BOOL(WINAPI* PFNSETDPIAWARE2)(void);
			PFNSETDPIAWARE2 SetProcessDPIAware = reinterpret_cast<PFNSETDPIAWARE2>(reinterpret_cast<void*>(GetProcAddress(user32DLL, "SetProcessDPIAware")));

			if (SetProcessDPIAware) {
				if (!SetProcessDPIAware()) {
					qc.qLogBus.post(event::Log("Failed to set process DPI awareness", event::Log::ERROR, std::source_location::current()));
				}
			}

			FreeLibrary(user32DLL);
		}
	}

	class WindowImpl_win32 : public IWindow {
	public:
		WindowImpl_win32(Vec2u size, const std::u16string title, bool& success) {
			setProcessDPIAware();

			HDC screenDC = GetDC(nullptr);
			int32_t left = (GetDeviceCaps(screenDC, HORZRES) - static_cast<int32_t>(size.x)) / 2;
			int32_t top = (GetDeviceCaps(screenDC, VERTRES) - static_cast<int32_t>(size.y)) / 2;
			int32_t width = static_cast<int32_t>(size.x);
			int32_t height = static_cast<int32_t>(size.y);
			ReleaseDC(nullptr, screenDC);

			hWnd = CreateWindowW( 
				instance.lpszWindowClass,
				(PWCHAR)title.c_str(),
				WS_OVERLAPPEDWINDOW | WS_VISIBLE,
				left, top, width, height,
				nullptr, nullptr, GetModuleHandleW(nullptr), this
			);

			if (hWnd != NULL) {
				DEV_BROADCAST_DEVICEINTERFACE devInterface = { sizeof(DEV_BROADCAST_DEVICEINTERFACE), DBT_DEVTYP_DEVICEINTERFACE, 0, GUID_DEVINTERFACE_HID,{ 0 } };
				RegisterDeviceNotificationW(hWnd, &devInterface, DEVICE_NOTIFY_WINDOW_HANDLE);

				if (hWnd) {
					if (handleCount == 0) {
						//joystickimpl::setLazyUpdates(true);
					}

					++handleCount;
				}

				setSize(Vec2u(width, height));

				windowCount++;

				success = true;
			}
		}

		~WindowImpl_win32() {
			if (hWnd) {
				--handleCount;

				if (handleCount == 0) {
					//JoystickImpl::setLazyUpdates(false);
				}
			}
		}

		virtual void* getSystemHandle() const { return hWnd; }

		virtual Vec2u getPosition() const { return Vec2u(); }

		virtual void setPosition(const Vec2u& position) const {}

		virtual Vec2u getSize() const { 
			RECT rect{};
			GetClientRect(hWnd, &rect);

			return Vec2u(rect.right - rect.left, rect.bottom - rect.top);
		};

		virtual void setSize(const Vec2u& size) const {};

		virtual void setTitle(const std::u16string& title) const {
			SetWindowTextW(hWnd, (PWCHAR)title.c_str());
		};

		virtual std::u16string getTitle() const {
			WCHAR buf[MAX_PATH]{};
			GetWindowTextW(hWnd, buf, MAX_PATH);
			return (char16_t*)buf;
		}

		virtual void close(bool destroyWindow = false) {
			if (destroyWindow) {
				DestroyWindow(hWnd);
				qc.qBus.post(event::window::Close(this, event::window::Close::Type::Closed));
			}
			else {
				ShowWindow(hWnd, SW_HIDE);
			}
		};

		virtual bool isOpen() const { 
			return bIsOpen;
		};

		virtual void performMsgLoop() {
			MSG msg{};
			while (PeekMessageW(&msg, nullptr, 0u, 0u, PM_REMOVE) > 0) {
				TranslateMessage(&msg);
				DispatchMessageW(&msg);
				bIsOpen = (msg.message != WM_QUIT);
			}
		}

		void processEvent(UINT nMsg, WPARAM wParam, LPARAM lParam) {
			if (hWnd == NULL) {
				return;
			}

			switch (nMsg)
			{
			default:
				break;

			case WM_DESTROY:
				PostQuitMessage(0);
				break;

			case WM_CLOSE:
				qc.qBus.post(event::window::Close(this));
				break;

			case WM_SIZE:
				if (wParam != SIZE_MINIMIZED && !bResizing && (lastSize.x != getSize().x && lastSize.y != getSize().y)) {
					lastSize = getSize();

					qc.qBus.post(event::window::Resize(this, lastSize.x, lastSize.y));
				}
				break;

			case WM_ENTERSIZEMOVE:
			{
				bResizing = true;
				break;
			}

			case WM_EXITSIZEMOVE:
			{
				bResizing = false;

				auto _s = getSize();

				if (lastSize.x != getSize().x && lastSize.y != getSize().y) {

					lastSize = getSize();

					qc.qBus.post(event::window::Resize(this, lastSize.x, lastSize.y));
				}
			}
			}
		}

		bool bResizing = false;
		bool bIsOpen = false;
		Vec2u lastSize;
		HWND hWnd;
	};

	LRESULT CALLBACK WndProc(
		HWND hWnd,
		UINT nMsg,
		WPARAM wParam,
		LPARAM lParam
	) {

		if (nMsg == WM_CREATE) {
			LONG_PTR window = reinterpret_cast<LONG_PTR>(reinterpret_cast<LPCREATESTRUCT>(lParam)->lpCreateParams);

			SetWindowLongPtrW(hWnd, GWLP_USERDATA, window);
		}

		WindowImpl_win32* window = hWnd ? reinterpret_cast<WindowImpl_win32*>(GetWindowLongPtrW(hWnd, GWLP_USERDATA)) : NULL;

		if (window) {
			window->processEvent(nMsg, wParam, lParam);
		}

		if (nMsg == WM_CLOSE) {
			return 0;
		}

		if ((nMsg == WM_SYSCOMMAND) && (wParam == SC_KEYMENU)) {
			return 0;
		}

		return DefWindowProcW(hWnd, nMsg, wParam, lParam);
	}
}

std::unique_ptr<neo::core::IWindow> createWindowBackendInstance(neo::core::Vec2u size, const std::u16string& title) {
	bool success = false;
	auto ptr = std::make_unique<neo::core::priv_backend::WindowImpl_win32>(size, title, success);
	return (success) ? std::move(ptr) : nullptr;
}

#endif