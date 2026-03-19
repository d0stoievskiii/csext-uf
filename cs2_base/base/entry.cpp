#include "entry.h"
//namespace for memorymanager
using namespace mm;


bool visibilityCheck::check(Entity& entity, Vec3 ray_start, std::vector<bones::bones> toCheck) {
	if (toCheck.size() == 0)
		toCheck = shared::config.current_profile.bonesToCheck;
	Vec3 ray_end;
	int i = 0;
	bool visible = false;
	for (auto bone : toCheck) {
		ray_end = entity.getBonePos(int(bone));
		entity.bonebag.positions[int(bone)] = ray_end;
		if (shared::map_parser.vischeckPossible && shared::config.visconfig.gState) {
			entity.bonebag.visible[int(bone)] = shared::map_parser.is_visible(ray_start, ray_end);
			if (entity.bonebag.visible[int(bone)]) {
				visible = true;
			}
		}
		i++;
		
	}//? nbones?
	nBones = i;
	return visible;
}

void entry::gameLoop() {
	if (!Engine::get()->checkInMatch()) {
		return;
	}
	if (Client::get()->getMapName().compare(shared::map_parser.currentMap)) {
		shared::map_parser.handleMapChange(Client::get()->mapName);
	}

	uintptr_t entityList = MM.ReadMem<uintptr_t>(MM.mInfos["client.dll"].base + dwEntityList);
	LocalPlayer localPlayer = LocalPlayer(MM.mInfos["client.dll"].base);
	VIEW_MATRIX viewMatrix = MM.ReadMem<VIEW_MATRIX>(MM.mInfos["client.dll"].base + dwViewMatrix);

	shared::vM = &viewMatrix;
	localPlayer.update();

	if (localPlayer.getWeaponID() != shared::current_weapon) {
		shared::current_weapon = localPlayer.weaponID;
		shared::config.current_profile = *shared::config.getWeaponProfile(shared::current_weapon);
	}

	std::vector<Entity> entities(64);
	aimbot::reset();

	for (int i = 0; i < 64; i++) {
		entities[i].init(i, entityList);
		entities[i].getController();
		if (entities[i].controller == 0) continue;
		entities[i].getName();
		entities[i].getPawn();
		entities[i].getHealth();
		entities[i].getTeam();
		entities[i].getOrigin();
		entities[i].getWeaponName();
		entities[i].getWeaponID();
		entities[i].getViewAngles();

		if (entities[i].team == localPlayer.team) continue;
		if ((entities[i].health > 100 || entities[i].health <= 0)) continue;
		if (!(strcmp(entities[i].name.c_str(), "DemoRecorder")) || !(strcmp(entities[i].name.c_str(), "NoName"))) continue;

		 
		entities[i].visible = visibilityCheck::check(entities[i], localPlayer.cameraPos);
		
		aimbot::searchTarget(localPlayer, entities[i], shared::config.current_profile.bonesToCheck);
		if (shared::config.espconfig.gState) {
			esp::draw(entities[i], viewMatrix);
		}
		if (shared::config.radarconfig.gState) {
			radar::draw(localPlayer, entities[i]);
		}
	}
	if (shared::config.radarconfig.gState) {
		radar::drawFrame();
	}
	if (shared::config.aimconfig.drawFov) {
		aimbot::fov::drawFOV(localPlayer);
	}
	if (shared::config.visconfig.grenadePred) {
		prediction::GrenadePred(localPlayer);
		prediction::draw(viewMatrix);
	}
	aimbot::aim(localPlayer);
	aimbot::trigger::run(localPlayer, entityList);
	if (shared::config.current_profile.dynamicFov) {
		std::string dist_2_xh = std::format("{} m", shared::distance_to_crosshair_tgt / 100.f);
		imWrapper::ImArtist::get().StrokeText(dist_2_xh, Vec2(640, 100), shared::blue, 35.0f, true);
	}

	std::string wn = weapons::gunIcon((weapons::weapons)localPlayer.weaponID);
	imWrapper::ImArtist::get().textWfont(imWrapper::weapon_icons,wn, Vec2(640, 100), shared::blue, 35.0f, true);
	std::string vecVw = "viewAngles <" + std::to_string(localPlayer.viewAngles.x) + "," + std::to_string(localPlayer.viewAngles.y) + "," + std::to_string(localPlayer.viewAngles.z) +">";
	std::string vecVel = "vecVelocity <" + std::to_string(localPlayer.vecVel.x) + "," + std::to_string(localPlayer.vecVel.y) + "," + std::to_string(localPlayer.vecVel.z) + ">";
	std::string flthrowstr = "throwstr [" + std::to_string(shared::throw_str) + "]";
	imWrapper::ImArtist::get().textWfont(imWrapper::inter_, vecVw, Vec2(100, 200), shared::blue, 25.0f, true);
	//imWrapper::ImArtist::get().textWfont(imWrapper::inter_, vecVel, Vec2(200, 250), shared::blue, 25.0f, true);
	//imWrapper::ImArtist::get().textWfont(imWrapper::inter_, flthrowstr, Vec2(200, 300), shared::blue, 25.0f, true);
}