#include "aimbot.h"
#include <cstdlib>


inline Vec3 aimbot::calculateAngles(Vec3& v1, Vec3& v2) {
	return ((Vec3)(v2 - v1)).toAngles();
}

inline Vec3 aimbot::normalizeAngles(Vec3& angles) {

	//x is pitch and goes is in range [-89, 89]
	if (angles.x > 89.0f && angles.x <= 180.f) {
		angles.x = 89.0f;
	}
	if (angles.x > 180.0f) {
		angles.x -= 360.0f;
	}
	if (angles.x < -89.0f) {
		angles.x= - 89.0f;
	}


	//y is yaw and has image in [-180, 180]
	if (angles.y > 180.0f) {
		angles.y -= 360.0f;
	}
	if (angles.y < -180.0f) {
		angles.y += 360.0f;
	}

	angles.z = 0;

	return angles;
}

void aimbot::aim(LocalPlayer& localPlayer) {
	static Vec3 originalVAngs;
	static bool isFiring = false;
	Entity entity;
	static Entity* last_reg_targ = nullptr;
	Vec2 angToPix = {0.0f, 0.0f}, end = { 0.0f, 0.0f };
	static Vec2 currDirection = { 0, 0 };
	static float dist_to_target = 1;
	static Aimer amr(cosf);
	static float theta = 0;
	static float last_xh_dist = FLT_MAX;
	Vec3 angle;
	if (!(shared::config.aimconfig.gState)) goto rcs_start;
	if (!(GetAsyncKeyState(shared::config.current_profile.aim_HOTKEY) & 0x8000)) {
		amr.end();
		goto rcs_start;

	}
	if (!targetEnt) {
		amr.end();
		last_reg_targ = nullptr;
		goto rcs_start;
	}
	entity = *targetEnt;
	if (targetEnt != last_reg_targ || amr.bDone()) {
		if (targetEnt != last_reg_targ && last_reg_targ != nullptr)
			timer.set_time();
		dist_to_target = entity.aimToAngle.length();
		last_reg_targ = targetEnt;
		amr.reset();
		
	}
	if (!timer.time_control(shared::config.current_profile.inactiveTime, false)) {
		//std::cout << "from time control!" << std::endl;
		goto rcs_start;
	
	}	

	angle = entity.aimToAngle;
	

	end.x = (angle.y / (m_pitch * localPlayer.sens * localPlayer.FOVSAdjust)) * (1.0f - shared::config.current_profile.smoothing);
	end.y = (angle.x / (m_yaw * localPlayer.sens * localPlayer.FOVSAdjust)) * (1.0f - shared::config.current_profile.smoothing);

	/*if (mouse_trajectory != nullptr) {
		delete mouse_trajectory;
	}
	mouse_trajectory = new Trajectory2D(shared::config.current_profile.inactiveTime, Vec2(0,0), end);*/

	if (end.length() < 10.0f) {
		angToPix = end;
		amr.end();
		currDirection = { 0.0f, 0.0f };
		goto rcs_start;
		
	}
	else {
		currDirection = end.normalize();

	}
	//theta = rand() % (shared::config.aimconfig.max_ang * 2);
	//theta = theta - shared::config.aimconfig.max_ang;
	//currDirection = currDirection.rotate(theta);
	//std::cout << "start of cycle!" << std::endl;


pre_rcs:
	/*if (mouse_trajectory != nullptr) {
		angToPix = mouse_trajectory->eval();
	}*/

	angToPix = currDirection * amr.getVel(std::min(1.0f, (entity.aimToAngle.length() / dist_to_target))) * shared::config.current_profile.accel_factor;
	//std::cout << "angToPix<" << angToPix.x << ", " << angToPix.y << "> CurrDir<" << currDirection.x << ", " << currDirection.y << ">" << std::endl;
rcs_start:
	if (localPlayer.getShotsFired() >= 1) {
		Vec2 recoilComp = rcs(localPlayer);
		if (!(recoilComp.x) && !(recoilComp.y)) {
			angToPix.x = 0;//player is already aiming and shooting at target and theres no recoil compensation
			angToPix.y = 0;//for the current shot(because we already compensated for it) then reaiming would undo the previous compensation
		}// and we would overshoot
		else {
		angToPix.x += recoilComp.x;
		angToPix.y += recoilComp.y;
		}
	}
	else {
		shared::oldPunch = { 0.0f, 0.0f };
		if (isFiring) {
			angle = originalVAngs - localPlayer.viewAngles;
			angToPix.x = (angle.y / (m_pitch * localPlayer.sens * localPlayer.FOVSAdjust)) * (1 - shared::config.current_profile.smoothing);
			angToPix.y = (angle.x / (m_yaw * localPlayer.sens * localPlayer.FOVSAdjust)) * (1 - shared::config.current_profile.smoothing);
			isFiring = false;
		}
	}
	if (localPlayer.shotsFired == 1 && shared::config.aimconfig.isRCS) {
		originalVAngs = localPlayer.viewAngles;
		isFiring = true;
	}
	
	MC.move((int)angToPix.x, (int)angToPix.y);
}

/*
void aimbot::drawFOV(LocalPlayer& localPlayer) {
	static float radius;
	static Vec3 maxaimpoint;
	static Vec2 max2screen, aux;
	if (shared::config.aimconfig.rangeRestrictionMethod == 0) {
		//pixel distance
		radius = shared::config.aimconfig.fovPixel;
	}//angular x,y
	else if (shared::config.aimconfig.rangeRestrictionMethod == 1) {
		if (shared::config.aimconfig.radiusmethod == 0) {
			float width = center.length() * atanf(shared::config.aimconfig.fovAngular * IM_PI / 180);
			//float height = center.y * sinf(shared::config.aimconfig.fovAngular * IM_PI / 180);
			Vec2 vec = Vec2(width/2, width/2);
			imWrapper::ImArtist::get().rectangle((center - vec), (center + vec), floatToColor(shared::config.aimconfig.fovColors),
				shared::config.espconfig.width);
			return;

		}
	}//angular â
	else {
		if (targetEnt != nullptr) {
			float a = sin(DEG2RAD(shared::config.aimconfig.fovAngular));
			float b = sin(DEG2RAD(shared::config.aimconfig.fovAngular))* targetEnt->disToPlayer;
			radius = center.length() * atanf(shared::config.aimconfig.fovAngular / 2 * (IM_PI / 180)) * (a / b);
		}
		else {
			radius = center.length() * atanf(shared::config.aimconfig.fovAngular / 2 * (IM_PI / 180));
		}
	}
	if (shared::config.aimconfig.dynamicFov) {
		radius = radius / getCurrentTargetDistance(localPlayer);
	}
	if (!shared::config.aimconfig.FovRGB)
		imWrapper::ImArtist::get().Circle(center, radius, floatToColor(shared::config.aimconfig.fovColors), 2.0f);
	else
		imWrapper::ImArtist::get().movingCircle(center, radius, floatToColor(shared::config.aimconfig.fovColors),
			floatToColor(shared::config.aimconfig.fovColors2), shared::config.espconfig.width, shared::config.aimconfig.animation_speed);
}*/

Vec2 aimbot::rcs(LocalPlayer& localPlayer) {
	Vec2 angToPix = {0.0f, 0.0f};
	if (shared::config.aimconfig.isRCS) {
		localPlayer.getAimPunchCache();
		if (localPlayer.aimPunchCache.count <= 0 || localPlayer.aimPunchCache.count > 0xFFFF) return angToPix;
		localPlayer.getAimPunchAngle();
		localPlayer.getFOVSentitivityAdjust();
		static int bullet;
		if (localPlayer.getShotsFired() == bullet) return angToPix;
		float scale = shared::config.current_profile.RCScale * 2.0f;

		angToPix.x = ((shared::oldPunch.y - localPlayer.aimPunchAngle.y)*scale / (m_pitch * localPlayer.sens * localPlayer.FOVSAdjust));
		angToPix.y = ((shared::oldPunch.x - localPlayer.aimPunchAngle.x)*scale / (m_yaw * localPlayer.sens * localPlayer.FOVSAdjust));

		shared::oldPunch = localPlayer.aimPunchAngle;
	
		bullet = localPlayer.getShotsFired();
	}
	return angToPix;
}

void aimbot::_locateClosestToPlayer(LocalPlayer& localPlayer, Entity& entity, Vec3 aimpoint, int bone) {
	Vec3 dist = (localPlayer.origin - aimpoint);
	if (dist.length() < min) {
		min = dist.length();
		aimTarget = entity.id;
		targetEnt = &entity;
		closestBone = bone;
	}
}

void aimbot::_locateClosestToCrosshair(LocalPlayer& localPlayer, Entity& entity, Vec3 aimpoint, int bone) {
	if (entity.distToCrosshair < min) {
		min = entity.distToCrosshair;
		aimTarget = entity.id;
		aimPoint = aimpoint;
		targetEnt = &entity;
		closestBone = bone;
	}
}

void aimbot::searchTarget(LocalPlayer& localPlayer, Entity& entity, std::vector<bones::bones> toCheck) {
	Vec3 aimPos, angle;
	static int oldMethod = 0;
	Vec3 forward;
	float fwrd;

	Vec3 distance = (localPlayer.pos - entity.origin);
	entity.disToPlayer = distance.length() / 100.0f;
	fwrd = entity.disToPlayer;

	
	//if (bVischeck() && !entity.visible) goto dynamic_aiming;

	for (auto& bone : toCheck) {
		aimPos = entity.bonebag.positions[int(bone)];
		angle = calculateAngles(localPlayer.cameraPos, aimPos);
		angle = angle - localPlayer.viewAngles;
		angle = normalizeAngles(angle);
		entity.bonebag.angles[int(bone)] = angle;
		entity.distToCrosshair = angle.length();
		if ((!bVischeck()) || entity.bonebag.visible[int(bone)]) {
			target_selection_method[shared::config.current_profile.targettingMethod](localPlayer, entity, aimPos, int(bone));
		}
	}
	//encaps
	if (targetEnt == &entity) {
		if (shared::config.current_profile.rangeRestrictionMethod == 0) {
			forward = entity.bonebag.positions[closestBone];
		}
		else {
			forward = entity.bonebag.angles[closestBone];
			fwrd = (entity.bonebag.positions[closestBone] - localPlayer.cameraPos).length();
		}
		if (!range_restriction_method[shared::config.current_profile.rangeRestrictionMethod](forward, fwrd)) {
			targetEnt = nullptr;
			aimTarget = -1;
		}
		else {
			(*targetEnt).bonebag.target = (bones::bones)closestBone;
			(*targetEnt).aimToAngle = entity.bonebag.angles[closestBone];
			aimPoint = (*targetEnt).bonebag.positions[closestBone];
		}
	}
	return;
	//dynamic aim on but no bones to check are visible, we check peripheral bones
dynamic_aiming:
	if (shared::config.aimconfig.isDynamic) {
		for (auto& group : bones::boneGroups::peripherals) {
			bool visible = visibilityCheck::check(entity, localPlayer.cameraPos, group);
			if (visible) {
				entity.visible = true;
				for (auto& bone : group) {//encaps?
					if (entity.bonebag.visible[int(bone)]) {
						aimPos = entity.bonebag.positions[int(bone)];
						angle = calculateAngles(localPlayer.cameraPos, aimPos);
						angle = angle - localPlayer.viewAngles;
						angle = normalizeAngles(angle);
						entity.bonebag.angles[int(bone)] = angle;
						entity.distToCrosshair = angle.length();
						target_selection_method[shared::config.current_profile.targettingMethod](localPlayer, entity, aimPos, int(bone));
					}
				}
			}
		}
		if (entity.visible) {
			if (targetEnt == &entity) {
				if (shared::config.current_profile.rangeRestrictionMethod == 0) {
					forward = entity.bonebag.positions[closestBone];
				}
				else {
					forward = entity.bonebag.angles[closestBone];
				}
				if (!range_restriction_method[shared::config.current_profile.rangeRestrictionMethod](forward, entity.disToPlayer)) {
					targetEnt = nullptr;
					aimTarget = -1;
				}
				else {
					(*targetEnt).bonebag.target = (bones::bones)closestBone;
					(*targetEnt).aimToAngle = entity.bonebag.angles[closestBone];
					aimPoint = (*targetEnt).bonebag.positions[closestBone];
				}
			}
		}
	}


	/*
	if (oldMethod != shared::config.aimconfig.targettingMethod)
	{
		oldMethod = shared::config.aimconfig.targettingMethod;
		min = FLT_MAX;
	}
	*/
}



/*void aimbot::searchBones(LocalPlayer& localPlayer, VIEW_MATRIX vM) {
	Entity target = *targetEnt, *temp;
	temp = targetEnt;
	targetEnt = nullptr;
	aimTarget = -1;
	Vec2 bone2s, center = Vec2(window_res::width / 2, window_res::height / 2);
	float dist, min = FLT_MAX;
	Vec3 forward;
	int closestBone;

	for (auto& bone : shared::bonebag.bonesToCheck) {
		shared::bonebag.positions[int(bone)] = target.getBonePos((int)bone);
		Vec3 angle = shared::bonebag.positions[int(bone)];
		angle = calculateAngles(localPlayer.cameraPos, angle);
		angle = angle - localPlayer.viewAngles;
		angle = normalizeAngles(angle);
		shared::bonebag.angles[int(bone)] = angle;
		if (shared::config.aimconfig.visCheck) {
			shared::bonebag.visible[int(bone)] = shared::map_parser.is_visible(localPlayer.cameraPos, shared::bonebag.positions[int(bone)]);
			if (shared::bonebag.visible[int(bone)]) {
				temp->visible = true;
			}
		}
		dist = angle.length();
		if (dist < min) {
			min = dist;
			closestBone = int(bone);
		}
		if (min == 0.0f && (shared::bonebag.visible[int(bone)] || !shared::config.aimconfig.visCheck)) break;
	}
	if (shared::config.aimconfig.visCheck && shared::bonebag.visible[closestBone]) {
		if (shared::config.aimconfig.rangeRestrictionMethod == 0) {
			forward = shared::bonebag.positions[closestBone];
		}
		else {
			forward = shared::bonebag.angles[closestBone];
		}
		if (range_restriction_method[shared::config.aimconfig.rangeRestrictionMethod](forward, temp->disToPlayer)) {
			targetEnt = temp;
			aimTarget = targetEnt->id;
			shared::bonebag.target = (bones::bones)closestBone;
			(*targetEnt).aimToAngle = shared::bonebag.angles[closestBone];
			aimPoint = shared::bonebag.positions[closestBone];
			return;
		}
	}

	for (auto& bone : shared::bonebag.bonesToCheck) {
		if (shared::config.aimconfig.rangeRestrictionMethod == 0) {
			forward = shared::bonebag.positions[int(bone)];
		}
		else {
			forward = shared::bonebag.angles[int(bone)];
		}
		//thats priority target, always the target if no vischeck
		if (range_restriction_method[shared::config.aimconfig.rangeRestrictionMethod](forward, temp->disToPlayer) {
			targetEnt = temp;
			aimTarget = targetEnt->id;
			shared::bonebag.target = bone;
			(*targetEnt).aimToAngle = shared::bonebag.angles[int(bone)];
			aimPoint = shared::bonebag.positions[int(bone)];
			break;
		}
	}
	//implement vischeck for potential targets in order

}*/

