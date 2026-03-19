#pragma once

#include "includes.h"

namespace radar {
	inline float square_side = 1.0f;
	inline float radius = 100.0f;

	inline float fRadarZoom;
	inline Vec2 radarCenter;
	inline ImColor color;

	void drawFrame();
	void draw(LocalPlayer& localPlayer, Entity& entity);
}