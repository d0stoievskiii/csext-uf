#pragma once

#include "../util/mat.h"
#include "wrapper_exception.hpp"
#include "../util/discord.h"
#include "../imgui/imgui.h"
#include "../imgui/imgui_impl_win32.h"
#include "../imgui/imgui_impl_dx11.h"
#include "../imgui/imgui_internal.h"
#pragma comment(lib,"d3d11.lib")
#pragma comment(lib,"d3dcompiler.lib")
#pragma comment(lib,"dxgi.lib")
#include <d3d11.h>
#include <string>
#include <codecvt>

#include "meno/background.h"
#include "meno/user_circle.h"
#include "meno/inter.h"
#include "meno/icon_pack.h"

namespace imWrapper {
	inline bool menu_init = false;
	inline ImFont* ico = nullptr;
	inline ImFont* ico_2 = nullptr;
	inline ImFont* ico_minimize = nullptr;
	inline ImFont* tab_text;
	inline ImFont* tab_text1;
	inline ImFont* tab_text2;
	inline ImFont* tab_text3;
	inline ImFont* ico_logo;
	inline ImFont* ico_subtab;
	inline ImFont* inter_;
	inline ImFont* weapon_icons;
	inline ImFont* bizu;
	inline float dpi_scale = 1.0f;

	inline void load_fonts() {
		ImGuiIO& io = ImGui::GetIO(); (void)io;
		io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
		io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls

		inter_ = io.Fonts->AddFontFromMemoryTTF(&inter, sizeof inter, 16 * dpi_scale, NULL, io.Fonts->GetGlyphRangesCyrillic());
		tab_text1 = io.Fonts->AddFontFromMemoryTTF(&inter, sizeof inter, 12 * dpi_scale, NULL, io.Fonts->GetGlyphRangesCyrillic());
		tab_text2 = io.Fonts->AddFontFromMemoryTTF(&inter, sizeof inter, 24 * dpi_scale, NULL, io.Fonts->GetGlyphRangesCyrillic());
		tab_text3 = io.Fonts->AddFontFromMemoryTTF(&inter, sizeof inter, 40 * dpi_scale, NULL, io.Fonts->GetGlyphRangesCyrillic());
		ico = io.Fonts->AddFontFromMemoryTTF(&icon, sizeof icon, 25 * dpi_scale, NULL, io.Fonts->GetGlyphRangesCyrillic());
		ico_2 = io.Fonts->AddFontFromMemoryTTF(&Menuicon, sizeof Menuicon, 20 * dpi_scale, NULL, io.Fonts->GetGlyphRangesCyrillic());
		ico_subtab = io.Fonts->AddFontFromMemoryTTF(&icon, sizeof icon, 35 * dpi_scale, NULL, io.Fonts->GetGlyphRangesCyrillic());
		ico_logo = io.Fonts->AddFontFromMemoryTTF(&icon, sizeof icon, 31 * dpi_scale, NULL, io.Fonts->GetGlyphRangesCyrillic());
		tab_text = io.Fonts->AddFontFromMemoryTTF(&inter, sizeof inter, 19 * dpi_scale, NULL, io.Fonts->GetGlyphRangesCyrillic());
		ico_minimize = io.Fonts->AddFontFromMemoryTTF(&icon, sizeof icon, 27 * dpi_scale, NULL, io.Fonts->GetGlyphRangesCyrillic());
		weapon_icons = io.Fonts->AddFontFromFileTTF(".\\fonts\\weaponIcons.ttf", 20.f);
		bizu = io.Fonts->AddFontFromFileTTF(".\\fonts\\bizucx.ttf", 20.f);
		ImGui::StyleColorsDark();
	}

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