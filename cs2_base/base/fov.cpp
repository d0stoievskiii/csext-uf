#include "aimbot.h"


bool aimbot::fov::_pixelDistance(Vec3& bonePos, float dist) {
	static Vec2 bone2s;
	if (bonePos.world2screen(*shared::vM, &bone2s)) {
		if ((aimbot::center - bone2s).length() <= shared::config.current_profile.fovPixel)
			return true;
	}
	return false;
}

bool aimbot::fov::_relativeInGameDistance(Vec3& angle, float dist) {
	float yaw_dist, pitch_dist, limit;
	limit = shared::config.current_profile.fovAngular;
	yaw_dist = sinf(DEG2RAD(fabsf(angle.y))) * dist;
	pitch_dist = sinf(DEG2RAD(fabsf(angle.x))) * dist;
	return Vec2(yaw_dist, pitch_dist).length() <= limit;
}

void aimbot::fov::drawFOV(LocalPlayer& localPlayer) {
	static Vec3 maxaimpoint;
	static Vec2 max2screen, aux;
	static float old_radius = 0, draw_radius = 0;
	static Interpolator* animation = nullptr;
	//calculate radius
	if (timer.time_control(1000) || radius == 0) {
		if (animation != nullptr) {
			delete animation;
		}
		
		if (shared::config.current_profile.rangeRestrictionMethod == 0) {
			//pixel distance
			old_radius = radius;
			radius = shared::config.current_profile.fovPixel;

		}
		else {
			float dist;
			Vec3 rot1 = localPlayer.viewAngles + Vec3(90, 0);
			Vec3 rot2 = localPlayer.viewAngles + Vec3(0, 90);
			rot1 = rot1.fromAngles();
			rot2 = rot2.fromAngles();
			rot1 = rot1.normalize();
			rot2 = rot2.normalize();
			Vec3 n = crossProduct(rot1, rot2);
			n = n.normalize();
			if (targetEnt != nullptr) {
				dist = Dot((aimbot::aimPoint - localPlayer.cameraPos), n);
				dist = fabsf(dist);

			}
			else {
				dist = getCurrentTargetDistance(localPlayer);
			}
			Vec3 a = Vec3(localPlayer.viewAngles);
			a.x = -a.x;
			a = Vec3(a.fromAngles()).normalize();
			Vec3 xhpos = localPlayer.cameraPos + a * dist;
			Vec3 point_on_circle = xhpos + rot1 * shared::config.current_profile.fovAngular;
			Vec3 b, c;

			xhpos.world2screen(*shared::vM, &aux);
			imWrapper::ImArtist::get().CircleFilled(aux, 5.0f, shared::blue);
			point_on_circle.world2screen(*shared::vM, &max2screen);
			old_radius = radius;
			radius = (max2screen - aux).length();
		}
		
		animation = new Interpolator(500, old_radius, radius);
		
	}
	if (animation != nullptr) {
		draw_radius = animation->eval();
	}
	
	if (!shared::config.aimconfig.FovRGB)
		imWrapper::ImArtist::get().Circle(center, draw_radius, floatToColor(shared::config.aimconfig.fovColors), 2.0f);
	else
		imWrapper::ImArtist::get().movingCircle(center, draw_radius, floatToColor(shared::config.aimconfig.fovColors),
			floatToColor(shared::config.aimconfig.fovColors2), shared::config.espconfig.width, shared::config.aimconfig.animation_speed);
}

float aimbot::fov::getCurrentTargetDistance(LocalPlayer& lp) {
	float res = 500.0f;
	if (shared::map_parser.vischeckPossible) {
		res = shared::map_parser.raytraceCrosshairDistance(lp.cameraPos, lp.viewAngles);
	}
	shared::distance_to_crosshair_tgt = res;
	return res;
}