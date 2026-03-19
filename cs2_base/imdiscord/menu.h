#pragma once

#include "../base/includes.h"


#include "meno/colors.h"

#define caseStringify(x) case x: return std::string(#x + 3)

void menu(bool showMenu);

namespace menu_ {

	inline bool initialized = false;
	inline int tab = 0;
	inline float dpi_scale = 1.0f;
	inline ImVec2 tabbutton_s{50, 40};
	inline float xstart = 103.0f;
	


	inline void setStyle() {
		ImGuiStyle& s = ImGui::GetStyle();

		s.Colors[ImGuiCol_WindowBg] = ImColor(60, 65, 80, 160);
		s.Colors[ImGuiCol_ChildBg] = ImColor(20, 20, 20, 255);
		s.Colors[ImGuiCol_PopupBg] = ImColor(26, 26, 26, 255);
		s.Colors[ImGuiCol_Text] = ImColor(120, 120, 120, 255);
		s.Colors[ImGuiCol_TextDisabled] = ImColor(100, 100, 100, 255);
		s.Colors[ImGuiCol_Border] = ImColor(28, 28, 28, 255);
		s.Colors[ImGuiCol_TextSelectedBg] = colors::Text_Hovered;

		s.Colors[ImGuiCol_ScrollbarGrab] = ImColor(24, 24, 24, 255);
		s.Colors[ImGuiCol_ScrollbarGrabHovered] = ImColor(200, 200, 200, 255);
		s.Colors[ImGuiCol_ScrollbarGrabActive] = ImColor(24, 24, 24, 255);

		s.Colors[ImGuiCol_Button] = colors::Button;
		s.Colors[ImGuiCol_ButtonActive] = colors::Button_Active;
		s.Colors[ImGuiCol_ButtonHovered] = colors::Button_Hovered;
		s.Colors[ImGuiCol_NavHighlight] = colors::general_color;

		s.Colors[ImGuiCol_SliderGrab] = colors::Slider;
		s.Colors[ImGuiCol_SliderGrabActive] = colors::Slider_Active;
		s.Colors[ImGuiCol_CheckMark] = colors::CheckMark;

		s.Colors[ImGuiCol_Header] = colors::general_color;

		s.WindowBorderSize = 3;
		s.WindowPadding = ImVec2(10, 10);
		s.WindowRounding = 5.f;
		s.PopupBorderSize = 1.f;
		s.PopupRounding = 5.f;
		s.ChildRounding = 7;
		s.ChildBorderSize = 1.f;
		s.FrameBorderSize = 1.0f;
		s.ScrollbarSize = 3.0f;
		s.FrameRounding = 5.f;
		s.ItemSpacing = ImVec2(5, 20);
		s.ItemInnerSpacing = ImVec2(10, 0);
	}

	inline void Icon(std::string chr, ImFont* font) {
		ImGui::PushFont(font);
		ImGui::Text(chr.c_str());
		ImGui::PopFont();
	}
	
	inline void Tab(int num, const char* icon,std::string label, std::string subtitle, bool vertical = true) {
		ImDrawList* DrawList = ImGui::GetForegroundDrawList();
		ImVec2 cursor = ImGui::GetCursorPos();
		ImGui::PushFont(imWrapper::bizu);
		if (ImGui::Button(icon, tabbutton_s)) {
			tab = num;
		}
		ImGui::PopFont();
		if (ImGui::IsItemHovered()) {
			menu_::xstart = 73.0f + ImGui::CalcTextSize(label.c_str()).x;
			ImVec2 cursorafter = ImGui::GetCursorPos();
			ImGui::SameLine();
			ImGui::Text(label.c_str());
			ImGui::SetCursorPos(cursorafter);
		}

	}

	inline std::string vkToString(int vk) {

		char c[2] = { 0 };
		if (vk >= '0' && vk <= '9') { c[0] = (char)vk; return std::string(c); }
		if (vk >= 'A' && vk <= 'Z') { c[0] = (char)vk; return std::string(c); }
		switch (vk) {
		case VK_LBUTTON: return "LMB";
		case VK_RBUTTON: return "RMB";
			caseStringify(VK_CANCEL);
		case VK_MBUTTON: return "MMB";
		case VK_XBUTTON1: return "XB1";
		case VK_XBUTTON2: return "XB2";

			caseStringify(VK_BACK);
			caseStringify(VK_TAB);
			caseStringify(VK_CLEAR);
			caseStringify(VK_RETURN);
			caseStringify(VK_SHIFT);
			caseStringify(VK_CONTROL);
			caseStringify(VK_MENU);
			caseStringify(VK_PAUSE);
			caseStringify(VK_CAPITAL);
			caseStringify(VK_KANA);
			caseStringify(VK_JUNJA);
			caseStringify(VK_FINAL);
			caseStringify(VK_KANJI);
			caseStringify(VK_ESCAPE);
			caseStringify(VK_CONVERT);
			caseStringify(VK_NONCONVERT);
			caseStringify(VK_ACCEPT);
			caseStringify(VK_MODECHANGE);
			caseStringify(VK_SPACE);
			caseStringify(VK_PRIOR);
			caseStringify(VK_NEXT);
			caseStringify(VK_END);
			caseStringify(VK_HOME);
			caseStringify(VK_LEFT);
			caseStringify(VK_UP);
			caseStringify(VK_RIGHT);
			caseStringify(VK_DOWN);
			caseStringify(VK_SELECT);
			caseStringify(VK_PRINT);
			caseStringify(VK_EXECUTE);
			caseStringify(VK_SNAPSHOT);
			caseStringify(VK_INSERT);
			caseStringify(VK_DELETE);
			caseStringify(VK_HELP);
			caseStringify(VK_LWIN);
			caseStringify(VK_RWIN);
			caseStringify(VK_APPS);
			caseStringify(VK_SLEEP);
			caseStringify(VK_NUMPAD0);
			caseStringify(VK_NUMPAD1);
			caseStringify(VK_NUMPAD2);
			caseStringify(VK_NUMPAD3);
			caseStringify(VK_NUMPAD4);
			caseStringify(VK_NUMPAD5);
			caseStringify(VK_NUMPAD6);
			caseStringify(VK_NUMPAD7);
			caseStringify(VK_NUMPAD8);
			caseStringify(VK_NUMPAD9);
		case VK_MULTIPLY: return "*";
			caseStringify(VK_ADD);
			caseStringify(VK_SEPARATOR);
			caseStringify(VK_SUBTRACT);
			caseStringify(VK_DECIMAL);
		case VK_DIVIDE: return "/";
			caseStringify(VK_F1);
			caseStringify(VK_F2);
			caseStringify(VK_F3);
			caseStringify(VK_F4);
			caseStringify(VK_F5);
			caseStringify(VK_F6);
			caseStringify(VK_F7);
			caseStringify(VK_F8);
			caseStringify(VK_F9);
			caseStringify(VK_F10);
			caseStringify(VK_F11);
			caseStringify(VK_F12);
			caseStringify(VK_F13);
			caseStringify(VK_F14);
			caseStringify(VK_F15);
			caseStringify(VK_F16);
			caseStringify(VK_F17);
			caseStringify(VK_F18);
			caseStringify(VK_F19);
			caseStringify(VK_F20);
			caseStringify(VK_F21);
			caseStringify(VK_F22);
			caseStringify(VK_F23);
			caseStringify(VK_F24);
			caseStringify(VK_NUMLOCK);
			caseStringify(VK_SCROLL);
			caseStringify(VK_OEM_NEC_EQUAL);  // '=' key on numpad
			caseStringify(VK_OEM_FJ_MASSHOU); // 'Unregister word' key
			caseStringify(VK_OEM_FJ_TOUROKU); // 'Register word' key
			caseStringify(VK_OEM_FJ_LOYA);    // 'Left OYAYUBI' key
			caseStringify(VK_OEM_FJ_ROYA);    // 'Right OYAYUBI' key
			caseStringify(VK_LSHIFT);
			caseStringify(VK_RSHIFT);
			caseStringify(VK_LCONTROL);
			caseStringify(VK_RCONTROL);
		case VK_LMENU: return "LALT";
		case VK_RMENU: return "RALT";
			caseStringify(VK_BROWSER_BACK);
			caseStringify(VK_BROWSER_FORWARD);
			caseStringify(VK_BROWSER_REFRESH);
			caseStringify(VK_BROWSER_STOP);
			caseStringify(VK_BROWSER_SEARCH);
			caseStringify(VK_BROWSER_FAVORITES);
			caseStringify(VK_BROWSER_HOME);
			caseStringify(VK_VOLUME_MUTE);
			caseStringify(VK_VOLUME_DOWN);
			caseStringify(VK_VOLUME_UP);
			caseStringify(VK_MEDIA_NEXT_TRACK);
			caseStringify(VK_MEDIA_PREV_TRACK);
			caseStringify(VK_MEDIA_STOP);
			caseStringify(VK_MEDIA_PLAY_PAUSE);
			caseStringify(VK_LAUNCH_MAIL);
			caseStringify(VK_LAUNCH_MEDIA_SELECT);
			caseStringify(VK_LAUNCH_APP1);
			caseStringify(VK_LAUNCH_APP2);
			caseStringify(VK_OEM_1);      // ';:' for US
		case VK_OEM_PLUS: return "+";
		case VK_OEM_COMMA: return ",";
		case VK_OEM_MINUS: return "-";
		case VK_OEM_PERIOD: return ".";
		case VK_OEM_2: return "#";
			caseStringify(VK_OEM_3);  // '`~' for US
			caseStringify(VK_OEM_4);  //  '[{' for US
		case VK_OEM_5: return "^";
			caseStringify(VK_OEM_6);  //  ']}' for US
			caseStringify(VK_OEM_7);  //  ''"' for US
			caseStringify(VK_OEM_8);
			caseStringify(VK_OEM_AX);   //  'AX' key on Japanese AX kbd
		case VK_OEM_102: return "<";
			caseStringify(VK_ICO_HELP); //  Help key on ICO
			caseStringify(VK_ICO_00);   //  00 key on ICO
			caseStringify(VK_PROCESSKEY);
			caseStringify(VK_ICO_CLEAR);
			caseStringify(VK_PACKET);

		case 0: return "None";
		}

		// should not happen
		c[0] = (char)vk;
		return std::string(c);
	}

	inline bool Hotkey(const char* label, int& key, float samelineOffset = 0.0f, const ImVec2& size = { 100.0f, 0.0f }) {
		ImGuiWindow* window = ImGui::GetCurrentWindow();
		if (window->SkipItems) return false;

		ImGuiContext& g = *GImGui;
		ImGuiIO& io = g.IO;
		const ImGuiStyle& style = g.Style;
		const ImGuiID id = window->GetID(label);
		const ImVec2 label_size = ImGui::CalcTextSize(label, NULL, true);

		ImGui::TextUnformatted(label);
		ImGui::SameLine(samelineOffset);
		std::string lbl = vkToString(key) + "##" + label;

		ImGui::Button(key == 0 ? "..." : lbl.c_str(), size);
		if (ImGui::IsItemHovered()) {
			for (auto i = VK_MBUTTON; i <= VK_PACKET; i++) {
				//if (io.KeysDown[i]) {
				if (i == VK_ESCAPE) continue;
				if (GetAsyncKeyState(i) & 0x8000) { // 0x8000 Flag checks if Key is currently being hold
					key = i;
				}
			}
		}

		return true;
	}

	inline void Title(std::string title,ImFont* font, ImDrawList* pWindowDrawList=nullptr) {
		ImGui::PushFont(font);
		ImGui::Text(title.c_str());
		ImGui::PopFont();
	}

	
}