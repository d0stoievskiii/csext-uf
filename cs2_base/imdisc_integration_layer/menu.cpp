#include "menu.h"


void menu(bool showMenu)
{
	static float color_edit4[4] = { 1.00f, 1.00f, 1.00f, 1.000f };
	static int tab = 0;
	bool active = true;
	imWrapper::ImArtist artist = imWrapper::ImArtist::get();

	if (showMenu)
	{
		ImVec4 clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);

		ImGui::Begin("BizuCheats", &showMenu, ImGuiWindowFlags_AlwaysAutoResize);
		{
			ImVec2 P1, P2;
			ImDrawList* pDrawList;
			const auto& p = ImGui::GetWindowPos();
			const auto& pWindowDrawList = ImGui::GetWindowDrawList();
			const auto& pBackgroundDrawList = ImGui::GetBackgroundDrawList();
			const auto& pForegroundDrawList = ImGui::GetForegroundDrawList();

			//drawbgblur not implemented

			//pBackgroundDrawList->AddRectFilled(ImVec2(0.000f + p.x, 0.000f + p.y), ImVec2(905 + p.x, 624 + p.y), ImColor(9, 9, 9, 180), 10);
			pWindowDrawList->AddRectFilled(ImVec2(189.000f + p.x, 75.000f + p.y), ImVec2(903 + p.x, 76 + p.y), ImColor(25, 25, 25, 100), 10);

			ImGui::SetCursorPos(ImVec2(800, 21));

			pWindowDrawList->AddRectFilled(ImVec2(0.000f + p.x, 0.000f + p.y), ImVec2(190 + p.x, 624 + p.y), ImGui::GetColorU32(ImGuiCol_ChildBg), 10, ImDrawFlags_RoundCornersLeft);

			const int vtx_idx_1 = pWindowDrawList->VtxBuffer.Size;

			//icon add + evicted

			//pWindowDrawList->AddRectFilled(ImVec2(70.000f + p.x, 51.000f + p.y), ImVec2(163 + p.x, 52 + p.y), ImColor(0.60f, 0.60f, 0.60f, 0.70f), 10);

			const int vtx_idx_2 = pWindowDrawList->VtxBuffer.Size;

			ImGui::ShadeVertsLinearColorGradientKeepAlpha(pWindowDrawList, vtx_idx_1, vtx_idx_2, ImVec2(0 + p.x, 0 + p.y), ImVec2(200 + p.x, 20 + p.y), ImColor(0.25f, 0.25f, 0.25f, 0.50f), ImColor(0.60f, 0.60f, 0.60f, 1.00f));

			ImGui::SetCursorPosY(80);

			ImGui::InvisibleButton("naa", ImVec2(190, 40));

			if (ImGui::Button("Aimbot", ImVec2(190, 40)))
			{
				tab = 0;
				active = true;
			}
			if (ImGui::Button("ESP", ImVec2(190, 40)))
			{
				tab = 1;
				active = true;
			}

			pWindowDrawList->AddCircleFilled(ImVec2(57.000f + p.x, 570.000f + p.y), 25.000f, ImColor(10, 9, 10, 255), 30);
			pWindowDrawList->AddCircle(ImVec2(57.000f + p.x, 570.000f + p.y), 27.000f, ImColor(20, 19, 20, 255), 30, 4.000f);
			
			//pWindowDrawList->AddText(segu, 40.f, ImVec2(51.000f + p.x, 548.000f + p.y), ImColor(0.60f, 0.60f, 0.60f, 0.50f), "?");

			const int vtx_idx_3 = pWindowDrawList->VtxBuffer.Size;

			//pWindowDrawList->AddText(segu, 22.f, ImVec2(97.000f + p.x, 547.000f + p.y), ImColor(0.40f, 0.40f, 0.40f, 0.50f), "Benjy\nLifetime");

			const int vtx_idx_4 = pWindowDrawList->VtxBuffer.Size;

			//ImGui::ShadeVertsLinearColorGradientKeepAlpha(pWindowDrawList, vtx_idx_3, vtx_idx_4, ImVec2(97.000f + p.x, 547.000f + p.y), ImVec2(200.000f + p.x, 567.000f + p.y), ImColor(0.35f, 0.35f, 0.35f, 0.50f), ImColor(0.90f, 0.90f, 0.90f, 1.00f));

			ImGui::SetCursorPos(ImVec2(203, 88));

			switch (tab) {
				
			case 0:

				ImGui::BeginChild("Settings", ImVec2(339, 253), true);
				{
					static bool activ = false;
					artist.MyCheckBox2("active", &activ);

					static int selectedMode = 0;
					static const char* items[]{ "Always", "Toggle" };
					ImGui::Combo("Aimbot mode", &selectedMode, items, IM_ARRAYSIZE(items), 5);

					static int selectedBone = 0;
					static const char* bones[]{ "Head", "Neck", "Chest" };
					ImGui::Combo("Bone select", &selectedBone, bones, IM_ARRAYSIZE(bones), 5);

					static int selectedTargetMethod = 0;
					static const char* method[]{ "Nearest to crosshair", "Nearest to player" };
					ImGui::Combo("Targetting method", &selectedTargetMethod, method, IM_ARRAYSIZE(method), 5);

					static bool drawFov = false;
					artist.MyCheckBox2("Draw FOV", &drawFov);

					static float ffov = 5.0f;
					ImGui::SliderFloat("fFOV", &ffov, 0.0f, 25.0f, "%.2f");
				}
				ImGui::EndChild();

				ImGui::SetCursorPos(ImVec2(555, 88));

				ImGui::BeginChild("Visuals", ImVec2(339, 210), true); {

					ImGui::ColorEdit4("FOV Color", (float*)&color_edit4, ImGuiColorEditFlags_NoSidePreview | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoInputs);
					
					ImGui::ColorEdit4("Target Color", (float*)&color_edit4, ImGuiColorEditFlags_NoSidePreview | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoInputs);

					static int selectedKey = 0;
					static const char* keys[]{ "Left Mouse button", "Right Mouse button", "Shift", "CTRL", "ALT"};
					ImGui::Combo("Bone select", &selectedKey, keys, IM_ARRAYSIZE(keys), 5);

				}ImGui::EndChild();
				break;

			default:
				ImGui::BeginChild("ESP", ImVec2(339, 253), true);
				{
					static bool ESPactive = false;
					artist.MyCheckBox2("active", &ESPactive);

					static bool ESPbox = false;
					artist.MyCheckBox2("BOX ESP", &ESPbox);

					static bool ESPname = false;
					artist.MyCheckBox2("name ESP", &ESPname);

					static bool ESPdistance = false;
					artist.MyCheckBox2("distance ESP", &ESPdistance);

					static bool ESPhealthbar = false;
					artist.MyCheckBox2("Healthbar", &ESPhealthbar);

					static bool ESPweapon = false;
					artist.MyCheckBox2("Weapon ESP", &ESPweapon);

				}ImGui::EndChild();

				ImGui::SetCursorPos(ImVec2(555, 88));

				ImGui::BeginChild("Visuals", ImVec2(339, 210), true); {

					ImGui::ColorEdit4("Box color", (float*)&color_edit4, ImGuiColorEditFlags_NoSidePreview | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoInputs);

					ImGui::ColorEdit4("Target Color", (float*)&color_edit4, ImGuiColorEditFlags_NoSidePreview | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoInputs);

				}ImGui::EndChild();
				break;
			}
		}
		ImGui::End();
	}
}