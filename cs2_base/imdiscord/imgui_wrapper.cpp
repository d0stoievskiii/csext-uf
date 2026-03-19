#include "imgui_wrapper.h"


namespace imWrapper {
	//base
	bool ImWrapper::init(ID3D11Device* device, ID3D11DeviceContext* context) {
		ImGui::CreateContext();
		ImGuiIO& io = ImGui::GetIO();
		
		load_fonts();
		
		io.LogFilename = nullptr;

		if (!ImGui_ImplWin32_Init(window.hWnd)) {
			throw WrapperException("ImGui_ImplWin32_Init() call failed.");
		}
		if (!ImGui_ImplDX11_Init(device, context)) {
			throw WrapperException("ImGui_ImplDX11_Init() call failed.");
		}
		return true;
	}

	void ImWrapper::clean() {
		ImGui_ImplDX11_Shutdown();
		ImGui_ImplWin32_Shutdown();
		ImGui::DestroyContext();

		device.CleanupDevice();
		DestroyWindow(window.hWnd);
		UnregisterClassA(window.class_name.c_str(), window.hInstance);
	}

	//external
	bool ImWrapper::createDevice() {
		if (!device.CreateDevice(destinationWindow.hWnd)) {
			device.CleanupDevice();
			return false;
		}
		return true;
	}

	void ImWrapper::attachWindow(discord::DiscordController& DC, std::string destwindow, std::string destwindowclass, void* cbfn) {
		if (!cbfn)
			throw WrapperException("no valid callback provided");
		if (destwindow.empty() && destwindowclass.empty())
			throw WrapperException("no name or class name provided");

		window.bgColor = ImColor(0, 0, 0, 0);
		_DC = DC;
		destinationWindow.hWnd = FindWindowA((destwindowclass.empty() ? NULL : destwindowclass.c_str()), (destwindow.empty() ? NULL : destwindow.c_str()));
		
		if (destinationWindow.hWnd == NULL) {
			throw WrapperException("Destination window not found");
		}
		else
		destinationWindow.name = destwindow;
		destinationWindow.class_name = destwindowclass;

		GetWindowThreadProcessId(destinationWindow.hWnd, reinterpret_cast<LPDWORD>(&_DC.MM.pID));
		if (_DC.MM.pID == 0)
		{
			throw WrapperException("destinaton process not found");
		}
		if (!discord::connect(_DC))
		{
			throw WrapperException("framebuffer hijacking failed");
		}
		window.hWnd = destinationWindow.hWnd;
		callbackfn = cbfn;

		if (!createDevice()) {
			throw WrapperException("createDevice failed");
		}
		
		try {
			init(device.pd3dDevice, device.pd3dDeviceContext);
		}
		catch (WrapperException& e) {
			throw e;
		}
		main();
	}

	bool ImWrapper::PeekEndMsg()
	{
		MSG	msg;
		while (PeekMessage(&msg, NULL, 0U, 0U, PM_REMOVE)) {
			TranslateMessage(&msg);
			DispatchMessage(&msg);
			if (msg.message == WM_QUIT) {
				return true;
			}
		}
		return false;
	}

	bool ImWrapper::updateWindow() {
		POINT Point{};
		RECT Rect{};

		destinationWindow.hWnd = FindWindowA(
			destinationWindow.class_name.empty() ? NULL : destinationWindow.class_name.c_str(),
			destinationWindow.name.empty() ? NULL : destinationWindow.name.c_str());
		if (destinationWindow.hWnd == NULL)
			return false;
		GetClientRect(destinationWindow.hWnd, &Rect);
		ClientToScreen(destinationWindow.hWnd, &Point);

		if (Rect.right != window.size.x || Rect.bottom != window.size.y)
		{
			if (device.pd3dDevice != NULL) {
				device.CleanupRenderTarget();
				device.pSwapChain->ResizeBuffers(0, Rect.right, Rect.bottom, DXGI_FORMAT_UNKNOWN, 0);
				device.CreateRenderTarget();
			}
		}

		window.pos = destinationWindow.pos = Vec2(static_cast<float>(Point.x), static_cast<float>(Point.y));
		window.size = destinationWindow.size = Vec2(static_cast<float>(Rect.right), static_cast<float>(Rect.bottom));
		window_res::height = window.size.y;
		window_res::width = window.size.x;
		return true;
	}

	void ImWrapper::main() {
		while (!done) {
			if (PeekEndMsg())
				break;
			if (!updateWindow())
				break;
			if ((GetAsyncKeyState(VK_END))) break;
			discord::updateMouse();
			

			ImGui_ImplDX11_NewFrame();
			ImGui_ImplWin32_NewFrame();
			ImGui::NewFrame();
			//printf("main3\n");

			reinterpret_cast<void (*) ()>(callbackfn)();
			//printf("main4\n");
			ImGui::Render();
			const float clear_color_with_alpha[4] = { window.bgColor.Value.x, window.bgColor.Value.y, window.bgColor.Value.z, window.bgColor.Value.w };
			device.pd3dDeviceContext->OMSetRenderTargets(1, &device.mainRenderTargetView, NULL);
			device.pd3dDeviceContext->ClearRenderTargetView(device.mainRenderTargetView, clear_color_with_alpha);
			ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

			ImVec2 size = ImGui::GetMainViewport()->Size;
			discord::sendBuffer(_DC, device.pd3dDeviceContext, device.pSwapChain, Vec2(size.x, size.y));
		}
			discord::clearFrame(_DC);
			discord::disconnect(_DC);
			clean();
	}
}