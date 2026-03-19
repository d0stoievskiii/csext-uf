#include "esp.h"

void esp::draw(Entity& entity, VIEW_MATRIX& viewMatrix) {

	if (ISZERO(entity.origin)) return;
	entity.headPos = entity.getBonePos(HEAD);
	Vec2 originToScreen, headToScreen;
	if (!(entity.origin.world2screen(viewMatrix, &originToScreen)) || !(entity.headPos.world2screen(viewMatrix, &headToScreen))) return;
	int height = abs(int(headToScreen.y - originToScreen.y));
	int halfwidth = int(height / 4);

	Vec2 max = { originToScreen.x + halfwidth, originToScreen.y };
	Vec2 min = { originToScreen.x - halfwidth, headToScreen.y - height/10 };
	color = entity.visible ? floatToColor(shared::config.espconfig.spottedColors) : floatToColor(shared::config.espconfig.notSpottedColors);

	if (shared::config.espconfig.isBox)
		imWrapper::ImArtist::get().rectangle(min, max, color, shared::config.espconfig.width);
	if (shared::config.espconfig.is3DBox)
		draw3DBox(entity, viewMatrix);
	if (entity.id == shared::aimTarget && shared::config.aimconfig.showTarget)
	{
		float* vals = entity.visible ? shared::config.espconfig.spottedColors : shared::config.espconfig.notSpottedColors;
		ImColor fillcol = ImColor(vals[0], vals[1], vals[2], 0.5f);
		imWrapper::ImArtist::get().rectangleFilled(min, max, fillcol);
	}
	if (shared::config.espconfig.isHealth) {
		if (shared::config.espconfig.healthMethod == 1)
			drawHealthBar(min, entity.health, height + height / 10);
		else if (shared::config.espconfig.healthMethod == 2)
			drawHealthSmiley(headToScreen, entity);
	}
	
	drawText(entity, originToScreen, headToScreen, height);

	if (shared::config.espconfig.isSkelly)
		drawSkelly(entity, viewMatrix);
	if (shared::config.espconfig.isHeadDot)
		imWrapper::ImArtist::get().CircleFilled(headToScreen, 10 / entity.disToPlayer, color);
	if (shared::config.espconfig.showDirectionVector)
		drawDirectionalVector(entity, viewMatrix);
	if (shared::config.aimconfig.drawAimPath && (shared::aimTarget == entity.id))
		drawAimPath(viewMatrix);
	if (shared::config.aimconfig.showAimPoint && (shared::aimTarget == entity.id))
		drawAimPoint(viewMatrix, entity.disToPlayer);
	if (shared::config.espconfig.isSkellyDot)
		drawBoneDot(entity, viewMatrix);
}

void esp::drawHealthBar(Vec2 min, int32_t health, int height) {

	min.x += -height / 10;

	float healthfrac = (health / 100.0f);
	ImColor hcolor = { int(250.0f * (1 - health / 100)), int(250.0f * health / 100), 0, 100 };
	Vec2 max = { min.x + height / 20, min.y + height};

	min.y = max.y - height*healthfrac;
	imWrapper::ImArtist::get().rectangleFilled(min, max, hcolor);
}

void esp::drawHealthSmiley(Vec2& head2screen, Entity& entity) {
	Vec2 h2s;
	Vec3 p;
	p = entity.headPos + Vec3(0, 2, 2);
	p.world2screen(*shared::vM, &h2s);
	std::string smiley;
	ImColor hcolor = { int(250.0f * (1 - entity.health / 100)), int(250.0f * entity.health/100), 0, 200 };
	if (entity.health < 70) {
		if (entity.health < 35)
			smiley = "M";
		else
			smiley = "L";
	}else
		smiley = "N";
	imWrapper::ImArtist::get().textWfont(imWrapper::bizu, smiley, h2s, hcolor, _getIconSize(entity.disToPlayer));
}

void esp::drawText(Entity& entity, Vec2 origin, Vec2 head, int height) {
	float healthfrac = (entity.health / 100.0f);
	ImColor hcolor = { int(250.0f * (1 - healthfrac)), int(250.0f * healthfrac), 0, 200 };

	std::string shealth = std::to_string(entity.health);
	std::string dist = std::to_string(int(entity.disToPlayer)) + " m";
	float factor = height / 3 + entity.disToPlayer / 5;
	float fontsize = _getFontSize(entity.disToPlayer);
	if (shared::config.espconfig.isHealth) {
		if (shared::config.espconfig.healthMethod == 0)
			imWrapper::ImArtist::get().text(shealth, origin, hcolor, fontsize > 15.0f ? fontsize : 15.0f, true);
	}

	if (shared::config.espconfig.isName)
		imWrapper::ImArtist::get().StrokeText(entity.name, head + Vec2(0, -factor), color, fontsize, true);
	if (shared::config.espconfig.isDistance)
		imWrapper::ImArtist::get().text(dist, head + Vec2(height / 3, 0), color, fontsize);
	if (shared::config.espconfig.isWeapon) {
		if (!shared::config.espconfig.bUseIcons)
			imWrapper::ImArtist::get().text(entity.weaponName, head + Vec2(height / 3, height / 4), color, fontsize);
		else {
			std::string ch = weapons::gunIcon((weapons::weapons)entity.weaponID);
			imWrapper::ImArtist::get().textWfont(imWrapper::weapon_icons, ch, head + Vec2(height / 3, height / 4)*1.5f, color, fontsize*1.5f, true);
		}

	}
}

void esp::drawSkelly(Entity& entity, VIEW_MATRIX& viewMatrix)
{
	Vec3 curr, prev;
	Vec2 currScreenPos, prevScreenPos;
	auto artist = imWrapper::ImArtist::get();

	for (std::vector<bones::bones> group : bones::boneGroups::allGroups)
	{
		prev = { 0.f, 0.f, 0.f };
		for (int bone : group)
		{
			curr = entity.getBonePos(bone);
			if (ISZERO(prev)) {
				prev = curr;
				continue;
			}
			if (prev.world2screen(viewMatrix, &prevScreenPos) \
				&& curr.world2screen(viewMatrix, &currScreenPos)) {
				artist.line(prevScreenPos, currScreenPos, color, shared::config.espconfig.width);
			}
			prev = curr;
		}
	}
}

void esp::drawBoneDot(Entity& entity, VIEW_MATRIX& viewMatrix) {
	Vec3 curr;
	Vec2 currScreenPos;
	static ImColor col;
	auto artist = imWrapper::ImArtist::get();
	for (std::vector<bones::bones> group : bones::boneGroups::allGroups)
	{
		for (int bone : group)
		{
			curr = entity.getBonePos(bone);
			if (curr == shared::aimPoint) {
				col == shared::orange;
			}
			else {
				col = color;
			}
			if (curr.world2screen(viewMatrix, &currScreenPos)) {
				artist.Circle(currScreenPos,10/entity.disToPlayer, col, shared::config.espconfig.width);
			}
		}
	}
}

void esp::drawDirectionalVector(Entity& entity, VIEW_MATRIX& viewMatrix) {
	Vec2 cameraScreenPos, finalOfRayScreen;
	Vec3 finalOfRay;
	Vec3 vec = entity.viewAngles.fromAngles();
	vec = vec.normalize();

	entity.headPos.world2screen(viewMatrix, &cameraScreenPos);
	finalOfRay = entity.headPos + vec*50.0f;
	finalOfRay.world2screen(viewMatrix, &finalOfRayScreen);

	imWrapper::ImArtist::get().line(cameraScreenPos, finalOfRayScreen, floatToColor(shared::config.espconfig.targetColors), 3.0f);
}

void esp::draw3DBox(Entity& entity, VIEW_MATRIX& viewMatrix) {
	Vec2 p1, p2, p3, p4;
	Vec2 p5, p6, p7, p8;
	float fac = shared::config.espconfig.sizefactor3d;
	float size = shared::config.espconfig.size3d;

	Vec3 ref = Vec3(1, 1, 0) * size;
	Vec3 ref1 = Vec3(-1, 1, 0) * size;
	Vec3 headCorrection = Vec3(0, 0, size)*fac;
	std::vector<Vec3> points;
	
	(entity.headPos + ref + headCorrection).world2screen(viewMatrix, &p1);
	(entity.headPos + ref1 + headCorrection).world2screen(viewMatrix, &p2);
	(entity.origin + ref).world2screen(viewMatrix, &p3);
	(entity.origin + ref1).world2screen(viewMatrix, &p4);
	(entity.headPos - ref1 + headCorrection).world2screen(viewMatrix, &p5);
	(entity.headPos - ref + headCorrection).world2screen(viewMatrix, &p6);
	(entity.origin - ref1).world2screen(viewMatrix, &p7);
	(entity.origin - ref).world2screen(viewMatrix, &p8);
	//(p1,p2),(p1,p3),(p1,p5)
	//(p2, p4),(p2,p6)
	//(p3,p4)(p3, p7)
	//(p4, p8)
	//(p5, p7), (p5, p6)
	//(p6, p8)
	//(p7, p8)
	std::vector<std::vector<Vec2>> lines = { {p1,p2}, {p1, p3}, {p1, p5}, {p2, p4}, {p2, p6},
		{p3, p4}, {p3, p7}, {p4, p8}, {p5, p7}, {p5, p6}, {p6, p8}, {p7, p8} };
	for (auto& line : lines) {
		imWrapper::ImArtist::get().line(line[0], line[1], color, shared::config.espconfig.width);
	}
}

void esp::drawAimPoint(VIEW_MATRIX& viewMatrix, float dist) {
	Vec2 point;
	if (ISZERO(shared::aimPoint)) return;
	if (shared::aimPoint.world2screen(viewMatrix, &point))
		imWrapper::ImArtist::get().CircleFilled(point, 10.0f/dist, color);
}
void esp::drawAimPath(VIEW_MATRIX& viewMatrix) {
	if (ISZERO(shared::aimPoint)) return;
	Vec2 point, center;
	center = Vec2(window_res::width / 2, window_res::height / 2);
	if (shared::aimPoint.world2screen(viewMatrix, &point))
		imWrapper::ImArtist::get().line(center, point, color, shared::config.espconfig.width);
}

float esp::_getFontSize(float distance, float font)
{
	return std::max((11.0f / (distance / 4)), 10.0f);
}

float esp::_getIconSize(float distance)
{
	return std::max((15.0f / (distance / 4)), 5.0f);
}