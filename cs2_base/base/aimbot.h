#pragma once

#include "includes.h"
#include "../util/mousecontroller.h"

typedef void(*targetcmp)(LocalPlayer&, Entity&, Vec3, int);
typedef bool(*FOVchecker)(Vec3&, float);

namespace aimbot {
	inline TimeController timer;
	inline TimeController trigger_first_shot_timer;
	inline TimeController trigger_last_shot_timer;
	inline mouseController MC;
	inline Trajectory2D* mouse_trajectory = nullptr;
	inline int aimTarget;
	inline Entity* targetEnt;
	inline Vec3 aimPoint;
	inline float m_yaw = 0.022f;
	inline float m_pitch = -0.022f;
	inline float min;
	inline Vec2 center;
	inline int closestBone = -1;

	namespace fov {
		inline float radius = 0;
		inline TimeController timer;
		void drawFOV(LocalPlayer& localPlayer);
		float getCurrentTargetDistance(LocalPlayer& lp);
		bool _pixelDistance(Vec3& bonepos, float dist);
		bool _relativeInGameDistance(Vec3& angle, float dist);
	}

	namespace trigger {
		void run(LocalPlayer& localPlayer, uintptr_t entityList);
		bool crosshair_in_head(LocalPlayer& localPlayer, Entity& entity);
	}

	void aim(LocalPlayer& localPlayer);
	Vec2 rcs(LocalPlayer& localPlayer);
	void searchTarget(LocalPlayer& localPlayer, Entity& entity, std::vector<bones::bones> toCheck);
	void searchBones(LocalPlayer& localPlayer, VIEW_MATRIX vM);
	void _locateClosestToPlayer(LocalPlayer& localPlayer, Entity& entity, Vec3 aimpoint, int bone);
	void _locateClosestToCrosshair(LocalPlayer& localPlayer, Entity& entity, Vec3 aimpoint, int bone);

	inline std::vector<targetcmp> target_selection_method{ _locateClosestToCrosshair, _locateClosestToPlayer };
	inline std::vector<FOVchecker> range_restriction_method{ aimbot::fov::_pixelDistance, aimbot::fov::_relativeInGameDistance };

	FORCEINLINE void init() {
		MC = mouseController();
		aimTarget = 0;
		aimPoint = { 0.0f,0.0f,0.0f };
		targetEnt = nullptr;
		timer = TimeController();
	}
	FORCEINLINE void reset() {
		min = FLT_MAX;
		shared::aimTarget = aimTarget;
		shared::aimPoint = aimPoint;
		aimTarget = -1;
		closestBone = -1;
		aimPoint = { 0.0f,0.0f,0.0f };
		targetEnt = nullptr;
		center = Vec2(window_res::width / 2, window_res::height / 2);
	}
	FORCEINLINE void uninit() {
		VirtualFree(MC.call, 0, MEM_RELEASE);
	}

	inline bool bVischeck() {
		return (shared::map_parser.vischeckPossible && shared::config.visconfig.gState && shared::config.aimconfig.visCheck);
	}

	inline Vec3 normalizeAngles(Vec3& angles);
	inline Vec3 calculateAngles(Vec3& v1, Vec3& v2);
}