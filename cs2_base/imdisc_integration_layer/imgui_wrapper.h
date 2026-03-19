#pragma once

#include "mat.h"
#include "wrapper_exception.hpp"
#include "discord/discord.h"
#include "imgui/imgui.h"
#include "imgui/imgui_impl_win32.h"
#include "imgui/imgui_impl_dx11.h"
#include "imgui/imgui_internal.h"
#pragma comment(lib,"d3d11.lib")
#pragma comment(lib,"d3dcompiler.lib")
#pragma comment(lib,"dxgi.lib")
#include <d3d11.h>
#include <string>
#include <codecvt>

namespace imWrapper {
	class D3Device {
	public:
		ID3D11Device* pd3dDevice = nullptr;
		ID3D11DeviceContext* pd3dDeviceContext = nullptr;
		IDXGISwapChain* pSwapChain = nullptr;
		ID3D11RenderTargetView* mainRenderTargetView = nullptr;

		bool CreateDevice(HWND hWnd);
		void CleanupDevice();
		void CreateRenderTarget();
		void CleanupRenderTarget();
	};

	typedef struct WINDOWINFO{
	public:
		HWND hWnd = nullptr;
		HINSTANCE hInstance = nullptr;
		std::string name;
		std::string class_name;
		std::wstring wide_name;
		std::wstring wide_class_name;
		Vec2 pos;
		Vec2 size;
		ImColor bgColor{ 255, 255, 255 };
	} WINDOW_INFO;


	class ImWrapper {
	public:
		void* callbackfn = nullptr;
		bool done = false;
		WINDOW_INFO window;
		WINDOW_INFO destinationWindow;
		discord::DiscordController _DC;
		

		bool init(ID3D11Device* device, ID3D11DeviceContext* context);//base
		void quit();//base
		void clean();//base
		//std::wstring str2wstr(std::string& str);//base
		
		void attachWindow(discord::DiscordController& DC, std::string destwindow, std::string destwindowclass, void* cbfn);//ext
		bool PeekEndMsg();//ext
		void main();//ext
		bool updateWindow();//ext
		bool createDevice();//ext
	};
}

inline imWrapper::ImWrapper gui;
inline imWrapper::D3Device device;