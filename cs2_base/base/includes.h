#pragma once

#include "gameobjs.h"
#include "player_objects.h"
#include "vischeck.h"
#include "../util/config.h"
#include "../util/time_control.h"
#include "../imdiscord/artist.h"


namespace shared {
	inline discord::DiscordController DC;
	inline bones::BoneBag bonebag{};
	inline visibilityCheck::map_parser map_parser;
	inline CONFIG config;
	//inline Client client;
	//inline Matchmaking matchmaking;
	//inline Engine engine;
	inline ImColor red = { 255, 0, 0, 200 };
	inline ImColor orange = { 255, 150, 0, 160 };
	inline ImColor blue = { 0, 0, 255, 200 };
	inline ImColor white = { 255, 255, 255, 255 };
	inline ImColor green = { 0, 255, 0, 200 };
	inline int screenx;
	inline int screeny;
	inline int window_width;
	inline int window_height;
	inline Vec3 aimPoint{};
	inline Vec2 oldPunch{};
	inline int aimTarget = 0;
	inline PVIEWMATRIX vM;
	//inline bool visCheckPossible = true;

	inline Vec3 localva{};
	inline Vec3 localpos{};
	inline float projected_dist;
	inline float pixelradius;
	inline float distance_to_crosshair_tgt = 0;
	inline int current_weapon;
	inline float throw_str = 0;
}

inline bool mouseActive() {
	return (GetAsyncKeyState(VK_LBUTTON) & 0x8000) || (GetAsyncKeyState(VK_RBUTTON) & 0x8000) || ((GetAsyncKeyState(VK_LBUTTON) & 0x8000) && (GetAsyncKeyState(VK_RBUTTON) & 0x8000));
}

