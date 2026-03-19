#pragma once

#include "includes.h"

#define HEAD 6

namespace esp {
	inline ImColor color;

	void drawSkelly(Entity& entity, VIEW_MATRIX& viewMatrix);
	void drawBox(Entity& entity, VIEW_MATRIX& viewMatrix);
	void draw3DBox(Entity& entity, VIEW_MATRIX& viewMatrix);
	void drawHealthBar(Vec2 min, int32_t health, int height);
	void drawHealthSmiley(Vec2& head2screen, Entity& entity);
	void drawText(Entity& entity, Vec2 origin, Vec2 head, int height);
	void drawDirectionalVector(Entity& entity, VIEW_MATRIX& viewMatrix);
	void drawAimPoint(VIEW_MATRIX& viewMatrix, float dist);
	void drawAimPath(VIEW_MATRIX& viewMatrix);
	void drawBoneDot(Entity& entity, VIEW_MATRIX& viewMatrix);
	void draw(Entity& entity, VIEW_MATRIX& viewMatrix);

	float _getFontSize(float distance, float font = 15.0f);
	float _getIconSize(float distance);
}