#include "menu.h"


void menu(bool showMenu)
{
	static float color_edit4[4] = { 1.00f, 1.00f, 1.00f, 1.000f };
	static int tab = 1;
	bool active = true;
	imWrapper::ImArtist artist = imWrapper::ImArtist::get();
	static bool falze = false;
	static bool* ref;
	if (!menu_::initialized) {
		menu_::setStyle();
		menu_::initialized = true;
	}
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
			pWindowDrawList->AddRectFilled(ImVec2(menu_::xstart -1 + p.x, 75.000f + p.y), ImVec2(903 + p.x, 76 + p.y), ImColor(25, 25, 25, 100), 10);

			ImGui::SetCursorPos(ImVec2(800, 21));
			//tab bar
			pWindowDrawList->AddRectFilled(ImVec2(0.000f + p.x, 0.000f + p.y), ImVec2(menu_::xstart - 3 + p.x, 624 + p.y), ImGui::GetColorU32(ImGuiCol_ChildBg), 10, ImDrawFlags_RoundCornersLeft);

			const int vtx_idx_1 = pWindowDrawList->VtxBuffer.Size;

			//icon add + evicted

			//pWindowDrawList->AddRectFilled(ImVec2(70.000f + p.x, 51.000f + p.y), ImVec2(163 + p.x, 52 + p.y), ImColor(0.60f, 0.60f, 0.60f, 0.70f), 10);

			const int vtx_idx_2 = pWindowDrawList->VtxBuffer.Size;

			ImGui::ShadeVertsLinearColorGradientKeepAlpha(pWindowDrawList, vtx_idx_1, vtx_idx_2, ImVec2(0 + p.x, 0 + p.y), ImVec2(200 + p.x, 20 + p.y), ImColor(0.25f, 0.25f, 0.25f, 0.50f), ImColor(0.60f, 0.60f, 0.60f, 1.00f));

			ImGui::SetCursorPosY(80);

			ImGui::InvisibleButton("naa", ImVec2(50, 40));
			menu_::xstart = 73.0f;

			menu_::Tab(3, "H", "DEV", "");
			menu_::Tab(0, "S", "AIM", "trigger and RCS");
			menu_::Tab(1, "R", "RAY", "");
			menu_::Tab(2, "E", "ESP", "trigger and RCS");

			pWindowDrawList->AddCircleFilled(ImVec2(57.000f + p.x, 570.000f + p.y), 25.000f, ImColor(10, 9, 10, 255), 30);
			pWindowDrawList->AddCircle(ImVec2(57.000f + p.x, 570.000f + p.y), 27.000f, ImColor(20, 19, 20, 255), 30, 4.000f);
			
			//pWindowDrawList->AddText(segu, 40.f, ImVec2(51.000f + p.x, 548.000f + p.y), ImColor(0.60f, 0.60f, 0.60f, 0.50f), "?");

			

			//pWindowDrawList->AddText(segu, 22.f, ImVec2(97.000f + p.x, 547.000f + p.y), ImColor(0.40f, 0.40f, 0.40f, 0.50f), "Benjy\nLifetime");
			int vtx_idx_i;
			int vtx_idx_f;

			//ImGui::ShadeVertsLinearColorGradientKeepAlpha(pWindowDrawList, vtx_idx_3, vtx_idx_4, ImVec2(97.000f + p.x, 547.000f + p.y), ImVec2(200.000f + p.x, 567.000f + p.y), ImColor(0.35f, 0.35f, 0.35f, 0.50f), ImColor(0.90f, 0.90f, 0.90f, 1.00f));

			auto xstart = menu_::xstart;
			float ypos = 20.0f;
			ImGui::SetCursorPos(ImVec2(xstart, ypos));
			static bool weapons_aux[65] = { false };
			AIM_PROFILE* edited_profile = shared::config.profiles[shared::config.currently_edited_profile];
			if (!edited_profile) return;
			switch (menu_::tab) {
				
			case 0:

				ImGui::BeginChild("Globals", ImVec2(800, 250), ImGuiChildFlags_Borders);
				{
					menu_::Title("Aimbot Globals", imWrapper::inter_, pWindowDrawList);
					/*vtx_idx_i = pWindowDrawList->VtxBuffer.Size;
					ImGui::PushFont(imWrapper::tab_text2);
					ImGui::Text("Aimbot Globals");
					ImGui::PopFont();
					vtx_idx_f = pWindowDrawList->VtxBuffer.Size;
					ImGui::ShadeVertsLinearColorGradientKeepAlpha(pWindowDrawList, vtx_idx_i, vtx_idx_i, ImVec2(97.000f + p.x, 547.000f + p.y), ImVec2(200.000f + p.x, 567.000f + p.y), ImColor(0.35f, 0.35f, 0.35f, 0.50f), ImColor(0.90f, 0.90f, 0.90f, 1.00f));
					*/
					ImGui::Columns(4, (const char*)0, false);
					ImGui::PushItemWidth(ImGui::GetWindowWidth() * 0.65 * 0.250);
					menu_::Title("aimbot", imWrapper::tab_text1, pWindowDrawList);
					artist.MyCheckBox2("active", &shared::config.aimconfig.gState);
					artist.MyCheckBox2("Dynamic Targetting", &shared::config.aimconfig.isDynamic);

					ImGui::BeginDisabled(!(shared::map_parser.vischeckPossible && shared::config.visconfig.gState));
					{
						if ((shared::map_parser.vischeckPossible && shared::config.visconfig.gState)) {
							ref = &shared::config.aimconfig.visCheck;
						}
						else {
							ref = &falze;
						}
						artist.MyCheckBox("Visibility Check", ref);
					}
					ImGui::EndDisabled();

					ImGui::NextColumn();
					menu_::Title("FOV", imWrapper::tab_text1, pWindowDrawList);
					artist.MyCheckBox2("Draw FOV", &shared::config.aimconfig.drawFov);
					artist.MyCheckBox2("Make it RGB", &shared::config.aimconfig.FovRGB);
					ImGui::ColorEdit4("FOV Color", (float*)&shared::config.aimconfig.fovColors, ImGuiColorEditFlags_NoSidePreview | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoInputs);
					ImGui::NextColumn();
					if (shared::config.aimconfig.FovRGB) {
						ImGui::PushItemWidth(ImGui::GetWindowWidth() * 0.65 * 0.200*0.8);
						ImGui::SliderFloat("animation speed", &shared::config.aimconfig.animation_speed, 0.0f, 1.0f, "%.3f");
						ImGui::PopItemWidth();
						ImGui::ColorEdit4("FOV Color 2", (float*)&shared::config.aimconfig.fovColors2, ImGuiColorEditFlags_NoSidePreview | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoInputs);
					}
					menu_::Title("Recoil Control System", imWrapper::tab_text1, pWindowDrawList);
					artist.MyCheckBox2("RCS", &shared::config.aimconfig.isRCS);
					ImGui::NextColumn();
					
					menu_::Title("Visuals", imWrapper::tab_text1, pWindowDrawList);
					artist.MyCheckBox2("Target indication", &shared::config.aimconfig.showTarget);
					artist.MyCheckBox2("Show Aim Point", &shared::config.aimconfig.showAimPoint);
					artist.MyCheckBox2("Trace Aim Path", &shared::config.aimconfig.drawAimPath);
					ImGui::NextColumn();
					ImGui::PopItemWidth();

					ImGui::Columns(4, 0, false);
					ImGui::Checkbox("Tap", &shared::config.aimconfig.trigger_bTap);
					ImGui::NextColumn();
					ImGui::Checkbox("Head Only", &shared::config.aimconfig.trigger_bHeadOnly);
					ImGui::NextColumn();

				}ImGui::EndChild();

				ImGui::SetCursorPos(ImVec2(xstart, 270));
				
				ImGui::BeginChild("Profile", ImVec2(800, 100), true);
				{
					menu_::Title("Profile", imWrapper::inter_, pWindowDrawList);
					std::vector<std::string> profile_names;
					AIM_PROFILE* profile;
					for (int p = 0; p < 10; p++) {
						profile = shared::config.profiles[p];
						if (profile != nullptr) {
							profile_names.push_back(profile->name);
						}
					}
					if (edited_profile && ImGui::BeginCombo("Profiles", edited_profile->name.c_str(), true))
					{	
						int id = 0;
						for (auto name : profile_names) {
							if (ImGui::Selectable(name.c_str(),
								edited_profile->name == name, ImGuiSelectableFlags(1))) {
								if (shared::config.currently_edited_profile != id) {
									ZeroMemory(weapons_aux, sizeof(weapons_aux));
								}
								shared::config.currently_edited_profile = id;
								break;
							}
							id++;
						}
						ImGui::EndCombo();
					}
					ImGui::SameLine();
					if (ImGui::Button("New", ImVec2(40, 25))) {
						int idx = add_profile(&shared::config, edited_profile, "novo");
						shared::config.currently_edited_profile = idx;
						edited_profile = shared::config.profiles[shared::config.currently_edited_profile];
					}
					//ImGui::Combo("Profile:", &shared::config.currently_edited_profile, profile_names., IM_ARRAYSIZE(FOVmethod), 5);

				}ImGui::EndChild();

				ImGui::SetCursorPos(ImVec2(xstart, 370));

				ImGui::BeginChild("Settings", ImVec2(800, 268), true); 
				{
					menu_::Title("Profile Settings", imWrapper::inter_, pWindowDrawList);
					static float* FOV;
					if (edited_profile->rangeRestrictionMethod == 0) {
						FOV = &edited_profile->fovPixel;

					}
					else {
						FOV = &edited_profile->fovAngular;

					}
					float maxfov = edited_profile->rangeRestrictionMethod ? 500.0f : 300.0f;

					ImGui::Columns(3);
					ImGui::PushItemWidth(ImGui::GetWindowWidth() * 0.65 * 0.250);
					static const char* method[]{ "Nearest to crosshair", "Nearest to player" };
					ImGui::Combo("Targetting method", &edited_profile->targettingMethod, method, IM_ARRAYSIZE(method), 5);
					static const char* FOVmethod[]{ "Pixel Distance", "Relative Game Distance"};
					ImGui::Combo("FOV method", &edited_profile->rangeRestrictionMethod, FOVmethod, IM_ARRAYSIZE(FOVmethod), 5);
					ImGui::SliderFloat("FOV", FOV, 0.0f, maxfov, "%.2f");
					artist.MyCheckBox2("Dynamic FOV", &edited_profile->dynamicFov);

					ImGui::NextColumn();
					ImGui::SliderFloat("Accel", &edited_profile->accel_factor, 0.0f, 5.0f, "%.1f");
					ImGui::SliderFloat("Idle time(ms)", &edited_profile->inactiveTime, 0.0f, 1000.0f, "%.1f");
					
				
					ImGui::NextColumn();
					ImGui::SliderFloat("RCS scale", &edited_profile->RCScale, 0.0f, 1.0f, "%.2f");
					menu_::Hotkey("aimkey", edited_profile->aim_HOTKEY);
					menu_::Hotkey("triggerkey", edited_profile->trigger_HOTKEY);

					ImGui::PopItemWidth();
					std::vector<bones::bones> bonesSelected;
					ImGui::NextColumn();
					menu_::Title("Triggerbot", imWrapper::tab_text1, pWindowDrawList);
					ImGui::Columns(4, 0, false);
					ImGui::Checkbox("Tap", &shared::config.aimconfig.trigger_bTap);
					ImGui::NextColumn();
					ImGui::Checkbox("Head Only", &shared::config.aimconfig.trigger_bHeadOnly);
					ImGui::NextColumn();
					ImGui::SliderFloat("Time to shoot", &edited_profile->firstshotTime, 0.0f, 500.0f, "%.2f");
					ImGui::NextColumn();
					ImGui::SliderFloat("Interval", &edited_profile->shotintervalTime, 0.0f, 500.0f, "%.2f");
					ImGui::NextColumn();

					menu_::Title("Central Bones", imWrapper::tab_text1, pWindowDrawList);
					ImGui::Columns(4, 0, false);
					ImGui::PushItemWidth(ImGui::GetWindowWidth() * 0.65 * 0.250);
					for (bones::bones bone : bones::boneGroups::mid) {
						ImGui::Checkbox(bones::boneNames[bone].c_str(), &edited_profile->boneMap[bone]);
						if (edited_profile->boneMap[bone])
							bonesSelected.push_back(bone);
						ImGui::NextColumn();
					}
					ImGui::PopItemWidth();
					edited_profile->bonesToCheck.swap(bonesSelected);
					shared::config.current_profile = *shared::config.weapon_profiles[shared::current_weapon];
				}
				ImGui::EndChild();
				ImGui::SetCursorPos(ImVec2(xstart, 638));
				ImGui::BeginChild("Weapons", ImVec2(800, 100));
				{
					static bool editing = false;
					auto weapon_names = getProfileWeapons(&shared::config, edited_profile);
					std::string total = "Weapons: [" + std::to_string(weapon_names.size()) + "] ";
					menu_::Title(total, imWrapper::inter_, pWindowDrawList);
					ImGui::SameLine();
					const auto& cursorpos = ImGui::GetCursorPos();
					ImGui::NewLine();
					std::vector<weapons::weapons> weaponsSelected;
					int i = 1;
						

					if (editing) {
						ImGui::Columns(6, 0, false);
						for (auto w : weapons::all_weapons) {
							ImGui::Checkbox(weapons::weaponNameByID(w).c_str(), &weapons_aux[w]);
							ImGui::NextColumn();
							if (weapons_aux[w])
								weaponsSelected.push_back(w);
							i++;
						}
						//button to set weapons
						ImGui::SetCursorPos(cursorpos);
						if (ImGui::Button("Set", ImVec2(75, 50))) {
							updateProfileWeapons(&shared::config, edited_profile, weaponsSelected);
							editing = false;
						}
						
					}
					else {
						ImGui::Columns(1, 0, false);
						i = 0;
						std::string weaps;
						for (auto name : weapon_names) {
							weaps += name + "\t";
							i++;
						}
						ImGui::TextWrapped(weaps.c_str());
						ImGui::SetCursorPos(cursorpos);
						if (ImGui::Button("Edit", ImVec2(40, 40))) {
							editing = true;
						}
					}

				}
				ImGui::EndChild();
				break;

			case 1:
				ImGui::BeginChild("VisCheck", ImVec2(800, 600), true);
				{
					menu_::Title("Raytracing", imWrapper::tab_text2, pWindowDrawList);
					ImGui::Columns(2, 0, true);
					ImGui::BeginDisabled(!shared::map_parser.vischeckPossible);
					{
						if (shared::map_parser.vischeckPossible) {
							ref = &shared::config.visconfig.gState;
						}
						else {
							ref = &falze;
						}
						artist.MyCheckBox("Visibility Check", ref);
						if (shared::map_parser.vischeckPossible) {
							ref = &shared::config.visconfig.grenadePred;
						}
						else {
							ref = &falze;
						}
						ImGui::SliderFloat("Maximum distance", &shared::config.visconfig.max_distance, 500.0f, 3000.0f);
						ImGui::NextColumn();
						artist.MyCheckBox("Grenade Prediction", ref);
						ImGui::SliderFloat("Maximum trajectory distance", &shared::config.visconfig.max_grenade_distance, 500.0f, 3000.0f);
						ImGui::ColorEdit4("Trajectory Color", (float*)&shared::config.visconfig.trajectoryColors, ImGuiColorEditFlags_NoSidePreview | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoInputs);

					}
					ImGui::EndDisabled();


					
				}
				ImGui::EndChild();
				break;


			case 2:
				ImGui::BeginChild("ESP", ImVec2(400, 290), true);
				{
					menu_::Title("ESP", imWrapper::tab_text2, pWindowDrawList);
					ImGui::Columns(2, 0, false);
					ImGui::PushItemWidth(ImGui::GetWindowWidth() * 0.65 * 0.333);
					artist.MyCheckBox2("active", &shared::config.espconfig.gState);
					artist.MyCheckBox("BOX", &shared::config.espconfig.isBox);
					artist.MyCheckBox("3DBOX", &shared::config.espconfig.is3DBox);

					if (shared::config.espconfig.is3DBox) {
						ImGui::SliderFloat("3DBOX size", &shared::config.espconfig.size3d, 10.0f, 25.0f, "%.1f");
						ImGui::SliderFloat("3DBOX factor", &shared::config.espconfig.sizefactor3d, 0.0f, 1.0f, "%.1f");
					}

					artist.MyCheckBox("name", &shared::config.espconfig.isName);

					artist.MyCheckBox("distance", &shared::config.espconfig.isDistance);
					if (shared::config.espconfig.is3DBox) {
						ImGui::NextColumn();
					}

					
					artist.MyCheckBox("Health", &shared::config.espconfig.isHealth);
					if (shared::config.espconfig.isHealth) {
						static const char* hmethod[]{ "Text", "Bar", "Smiley"};
						ImGui::Combo("Targetting method", &shared::config.espconfig.healthMethod, hmethod, IM_ARRAYSIZE(hmethod), 5);
					}
					if (!shared::config.espconfig.is3DBox) {
						ImGui::NextColumn();
					}

					artist.MyCheckBox("Weapon", &shared::config.espconfig.isWeapon);

					artist.MyCheckBox("Skeleton", &shared::config.espconfig.isSkelly);

					artist.MyCheckBox("Bone dot", &shared::config.espconfig.isSkellyDot);

					artist.MyCheckBox("Head dot", &shared::config.espconfig.isHeadDot);

					artist.MyCheckBox("Show direction", &shared::config.espconfig.showDirectionVector);
					ImGui::PopItemWidth();

				}ImGui::EndChild();

				ImGui::SetCursorPos(ImVec2(xstart + 400, 20));

				ImGui::BeginChild("Visuals", ImVec2(400, 490), true); {
					menu_::Title("Visuals", imWrapper::inter_, pWindowDrawList);
					ImGui::Columns(1);
					ImGui::ColorEdit4("Spotted color", (float*)&shared::config.espconfig.spottedColors, ImGuiColorEditFlags_NoSidePreview | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoInputs);

					ImGui::ColorEdit4("Non-spotted Color", (float*)&shared::config.espconfig.notSpottedColors, ImGuiColorEditFlags_NoSidePreview | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoInputs);

					ImGui::ColorEdit4("Border Color", (float*)&shared::config.espconfig.borderColors, ImGuiColorEditFlags_NoSidePreview | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoInputs);

					ImGui::SliderFloat("Thickness", &shared::config.espconfig.width, 1.0f, 5.0f, "%.2f");

					ImGui::Checkbox("Border", &shared::config.espconfig.bBorder);

					ImGui::SliderFloat("Overall alpha", &shared::config.espconfig.gAlpha, 0.0f, 1.0f, "%.1f");

					ImGui::Checkbox("Use Icons(WeaponESP)", &shared::config.espconfig.bUseIcons);



				}ImGui::EndChild();
				ypos += 290;
				ImGui::SetCursorPos(ImVec2(xstart, ypos));

				ImGui::BeginChild("Radar", ImVec2(400, 200), true);
				{
					menu_::Title("Radar hack", imWrapper::tab_text2, pWindowDrawList);
					artist.MyCheckBox("active", &shared::config.radarconfig.gState);
					ImGui::Columns(2, 0, false);
					ImGui::SliderFloat("Center x", &shared::config.radarconfig.centerx, 0.0f, 200.0f, "%.1f");
					ImGui::NextColumn();
					ImGui::SliderFloat("Center y", &shared::config.radarconfig.centery, 0.0f, 200.0f, "%.1f");
					ImGui::NextColumn();
					ImGui::Columns(1, 0, false);

					artist.MyCheckBox("cl_radar_rotate", &shared::config.radarconfig.rotate);
					ImGui::SliderFloat("cl_radar_scale", &shared::config.radarconfig.radar_scale, 0.25f, 1.0f, "%.2f");
					ImGui::SliderFloat("cl_hud_radar_scale", &shared::config.radarconfig.radarzoom, 0.25f, 1.3f, "%.2f");
					
					artist.MyCheckBox("radar scale bind", &shared::config.radarconfig.bScale_bind);
					menu_::Hotkey("bind hotkey", shared::config.radarconfig.iScale_bind);
					ImGui::SliderFloat("Bind amount", &shared::config.radarconfig.bind_amount, 0.10f, 0.75f, "%.2f");


					
				}ImGui::EndChild();
				break;

			default:
				ImGui::BeginChild("Dev", ImVec2(339, 290), true);
				{
					std::string chr;
					char buff[2] = {'\0', '\0' };
					int a;
					for (a = 0; a < 255; a = a +1) {
						buff[0] = (char)a;
						ImGui::Text(buff);
						ImGui::SameLine();
						ImGui::Text("\t:\t");
						ImGui::SameLine();
						chr = buff;
						menu_::Icon(chr, imWrapper::bizu);
					}
				}ImGui::EndChild();

				ImGui::SetCursorPos(ImVec2(555, 88));

				ImGui::BeginChild("Info:", ImVec2(339, 210), true); {


					std::string inMatch = std::format("In match: {}", Engine::get()->checkInMatch() ? "true" : "false");
					//artist.fgtext(inMatch, toVec2(ImGui::GetCursorPos()), shared::white);
					ImGui::Text(inMatch.c_str());

					//ImGui::InvisibleButton("dummy", ImVec2(5, 5));
					std::string map = std::format("[client.dll] MAP: {}", Client::get()->getMapName().c_str());
					ImGui::Text(map.c_str());

					//ImGui::InvisibleButton("dummy", ImVec2(5, 5));
					std::string isMatch = std::format("isMatch(gamerules): {}", Client::get()->Match ? "true" : "false");
					ImGui::Text(isMatch.c_str());

					//ImGui::InvisibleButton("dummy", ImVec2(5, 5));
					std::string isFT = std::format("isFreezeTime: {}", Client::get()->FreezeTime ? "true" : "false");
					ImGui::Text(isFT.c_str());

					//ImGui::InvisibleButton("dummy", ImVec2(5, 5));
					std::string isWU = std::format("isWarmUp: {}", Client::get()->WarmUp ? "true" : "false");
					ImGui::Text(isWU.c_str());

					ImGui::Checkbox("Vischek possible", &shared::map_parser.vischeckPossible);
					static bool nothing = true;

					for (std::string loadedmap : shared::map_parser.loadedMaps) {
						ImGui::Text(loadedmap.c_str());
						ImGui::SameLine();
						if (ImGui::Button("Unload", ImVec2(100, 30))) {
							shared::map_parser.unload_by_name(loadedmap);
						}
					}
				}ImGui::EndChild();
				break;
			}
		}
		ImGui::End();
	}
}