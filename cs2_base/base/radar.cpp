#include "radar.h"

void radar::draw(LocalPlayer& localPlayer, Entity& entity) {
	fRadarZoom = shared::config.radarconfig.radarzoom;
	radarCenter = Vec2(shared::config.radarconfig.centerx, shared::config.radarconfig.centery) * fRadarZoom;
	color = entity.visible ? floatToColor(shared::config.espconfig.spottedColors) : floatToColor(shared::config.espconfig.notSpottedColors);
	Vec2 toScreen, dir;

	Vec3 dist = entity.origin - localPlayer.origin;
	float distmag = dist.length()/(shared::config.radarconfig.gu_per_pixel/shared::config.radarconfig.radar_scale);

	dist = dist.normalize();
	dist = dist * distmag;
	dir = Vec2(dist.x, -dist.y);
	if (shared::config.radarconfig.rotate) {
		dir = dir.rotate(90 - localPlayer.viewAngles.y);
	}

	toScreen = radarCenter + dir;
	if (distmag < shared::config.radarconfig.radius)
		imWrapper::ImArtist::get().CircleFilled(toScreen, 5.0f, color);
}

void radar::drawFrame() {
	radius = shared::config.radarconfig.radius;
	auto artist = imWrapper::ImArtist::get();
	//not working
	artist.triangle(Vec2(0, 2), Vec2(1, 0), Vec2(-1, 0), radarCenter, shared::green,shared::config.aimconfig.fov_width);
	artist.line(radarCenter + Vec2(0, -radius), radarCenter + Vec2(0, radius),
		ImColor(0, 0, 0, 100), shared::config.espconfig.width);
	artist.line(radarCenter + Vec2(-radius, 0), radarCenter + Vec2(radius, 0),
		ImColor(0, 0, 0, 100), shared::config.espconfig.width);
	artist.Circle(radarCenter, shared::config.radarconfig.radius, ImColor(50, 50, 50, 100),2.0f);
}