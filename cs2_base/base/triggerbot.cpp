#include "aimbot.h"


bool aimbot::trigger::crosshair_in_head(LocalPlayer& localPlayer, Entity& entity) {
	Vec2 p1, p2;
	Vec3 head_external_p;

	head_external_p = entity.headPos + Vec3(0, 0, 6.5f);
	entity.headPos.world2screen(*shared::vM, &p1);
	head_external_p.world2screen(*shared::vM, &p2);
	
	return ((p2 - p1).length() >= (aimbot::center - p1).length());
}

void aimbot::trigger::run(LocalPlayer& localPlayer, uintptr_t entityList) {
	static bool hastgt = false;
	float shotinterval = 0.0f;
	int chEntityIdx = localPlayer.getCrosshairEntity();

	if (chEntityIdx <= 0) {
		hastgt = false;
		return;
	}
	else {
		if (!hastgt) {
			trigger_first_shot_timer = TimeController();
		}
		hastgt = true;
	}
	
	if (!trigger_first_shot_timer.time_control(shared::config.current_profile.firstshotTime)) return;
	Entity entity = Entity();
	entity.init(0, entityList);
	entity.getPawnByID(chEntityIdx);
	entity.getHealth();
	entity.getWeaponID();
	entity.headPos = entity.getBonePos(bones::bones::head);


	if (shared::config.aimconfig.trigger_bTap) {
		shotinterval = weapons::get_tap_interval((weapons::weapons)localPlayer.weaponID)*1000;
	}
	else {
		shotinterval = shared::config.current_profile.shotintervalTime;
	}

	if (!trigger_last_shot_timer.time_control(shotinterval)) return;

	if (entity.health > 0 && entity.health <= 100) {
		if ((GetAsyncKeyState(shared::config.current_profile.trigger_HOTKEY) & 0x8000)) {
			if (!shared::config.aimconfig.trigger_bHeadOnly || crosshair_in_head(localPlayer, entity))
				MC.click();
		}
	}
}