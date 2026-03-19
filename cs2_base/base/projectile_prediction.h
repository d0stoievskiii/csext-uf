#pragma once

#include <stack>
#include "../util/mat.h"
#include "includes.h"

namespace prediction {

	typedef struct traj {
		Vec3 initialPos{};
		Vec3 m_vInitialPos{};
		Vec3 m_vInitialVelocity{};

		std::vector<Vec3> predicted;
	} TRAJECTORY;

	typedef struct sphere {
		Vec3 center{};
		float radius{};
	} SPHERE;

	inline TRAJECTORY traj;

	inline bool sphereIntersectsTriangle(KDNode* node, const SPHERE& sphere, Triangle& triangle) {
		Vec3 edge1 = Vec3(triangle.p2) - triangle.p1;
		Vec3 edge2 = Vec3(triangle.p3) - triangle.p1;
		Vec3 normal = crossProduct(edge1, edge2).normalize();

		float dist = Dot((Vec3(sphere.center) - triangle.p1), normal);

		if (std::fabs(dist) > sphere.radius)
			return false;

		Vec3 projectedCenter = Vec3(sphere.center) - normal * dist;

		float u, v, w;
		Vec3 closestPoint = closestPointOnTriangle(projectedCenter, triangle, u, v, w);

		float distToClosestPoint = (closestPoint - sphere.center).length();
		return distToClosestPoint <= sphere.radius;
	}

	inline bool sphereIntersectsKDTree(KDNode* node, const SPHERE& sphere) {
		if (node == nullptr) return false;

		if (!node->bbox.intersectsSphere(sphere.center, sphere.radius)) {
			return false;
		}

		for (auto& tri : node->triangle) {
			if (sphereIntersectsTriangle(node, sphere, tri))
				return true;
		}

		bool hitLeft = sphereIntersectsKDTree(node->left, sphere);
		bool hitRight = sphereIntersectsKDTree(node->right, sphere);

		return hitLeft || hitRight;
	}

	inline bool tracehullsphere(SPHERE sphere) {
		return sphereIntersectsKDTree(shared::map_parser.kd_tree[shared::map_parser.currIndex], sphere);
	}

	inline void traverseKDThree(KDNode* node, const Vec3& pos, std::vector<Triangle>& intersectedTriangles) {
		if (node == nullptr) return;

		constexpr float radius = 10.0f;

		SPHERE sp;

		sp.radius = radius;
		sp.center = pos;

		auto intersectsBoundingBox = [&](BoundingBox& bbox) {
			return bbox.intersectsSphere(pos, radius);
			};

		if (!intersectsBoundingBox(node->bbox))
			return;

		for (auto& Triangle : node->triangle) {
			if (sphereIntersectsTriangle(node, sp, Triangle))
				intersectedTriangles.push_back(Triangle);
		}

		std::stack<KDNode*> nodeStack;
		nodeStack.push(node->left);
		nodeStack.push(node->right);

		while (!nodeStack.empty()) {
			KDNode* currentNode = nodeStack.top();
			nodeStack.pop();

			if (currentNode != nullptr && intersectsBoundingBox(currentNode->bbox)) {
				for (auto& triangle : currentNode->triangle) {
					if (sphereIntersectsTriangle(currentNode, sp, triangle)) {
						intersectedTriangles.push_back(triangle);
					}
				}
			}

			nodeStack.push(currentNode->left);
			nodeStack.push(currentNode->right);
		}
	}

	inline bool GetSurfaceNormal(Vec3& interpolatedPos, Vec3& collisionNormal) {
		std::vector<Triangle> intersectedTriangles;
		intersectedTriangles.reserve(100);
		auto kd_tree = shared::map_parser.kd_tree[shared::map_parser.currIndex];
		traverseKDThree(kd_tree, interpolatedPos, intersectedTriangles);

		if (intersectedTriangles.empty())
			return false;

		Vec3 accumulatedNormal(0.0f, 0.0f, 0.0f);
		int validTriangleCount = 0;
		//reference triangle
		Vec3 edge1 = intersectedTriangles[0].p2 - intersectedTriangles[0].p1;
		Vec3 edge2 = intersectedTriangles[0].p3 - intersectedTriangles[0].p1;
		Vec3 firstNormal = crossProduct(edge1, edge2);

		if (firstNormal.length() < 1e-6f)
			return false;

		firstNormal = firstNormal.normalize();

		const float threshold = 1.0f;
		for (auto& triangle : intersectedTriangles) {
			edge1 = triangle.p2 - triangle.p1;
			edge2 = triangle.p3 - triangle.p1;
			Vec3 normal = crossProduct(edge1, edge2);

			if (normal.length() < 1e-6f) {
				continue;
			}
			normal = normal.normalize();

			if (Dot(normal, firstNormal) >= threshold) {
				accumulatedNormal = accumulatedNormal + normal;
				++validTriangleCount;
			}
		}
		if (validTriangleCount == 0) {
			collisionNormal = firstNormal;
		}
		else {
			collisionNormal = accumulatedNormal.normalize();
		}
		return true;
	}

	namespace projectile {

		constexpr auto MAX_STEPS = 800;
		constexpr auto GRAVITY = 800.0f;
		constexpr auto TICK_INTERVAL = 1.0f / 64.0f;
		constexpr auto INTERPOLATION_STEPS = 10;

		inline SPHERE granade;

		inline Vec3 CalculateThrowVelocity(Vec3& viewAngles, float throwStrenght, Vec3& playerVelocity) {

			Vec3 adjustedAngs = viewAngles;
			//adjustedAngs.x = -adjustedAngs.x;

			adjustedAngs.x = -adjustedAngs.x;
			if (adjustedAngs.x < -89.f) 
				adjustedAngs.x += 360.0f;
			else if (adjustedAngs.x > 89.f)
				adjustedAngs.x -= 360.0f;
			//??
			adjustedAngs.x -= (90.0 - std::fabsf(adjustedAngs.x)) * 10.0f / 90.0f;
			
			adjustedAngs = adjustedAngs.fromAngles();

			Vec3 dir = adjustedAngs.normalize();

			Vec3 throwVelocity = dir * ((throwStrenght * 0.7f + 0.3f) * 1115.0f);

			throwVelocity =  throwVelocity + playerVelocity * 1.25f;

			return throwVelocity;
		}

		inline std::vector<Vec3> SimulateGrenadeTrajectory(
			Vec3& startPos,
			Vec3& velocity,
			float CoR = 0.45f,
			float friction = 0.4f
		) 
		{
			Vec3 currentPos = startPos;
			Vec3 currentVel = velocity;
			std::vector<Vec3> path;
			path.reserve(1000);

			granade.radius = 5.0f;
			int bounceCount = 0;

			for (int step = 0; step < MAX_STEPS && bounceCount < 10; step++) {
				path.emplace_back(currentPos);

				currentVel.z -= GRAVITY * TICK_INTERVAL;
				Vec3 nextPos = currentPos + (currentVel * TICK_INTERVAL);
				bool collided = false;

				for (int i = 1; i <= INTERPOLATION_STEPS; i++) {
					float t = static_cast<float>(i) / INTERPOLATION_STEPS;
					Vec3 interpolatedPos = currentPos + (nextPos - currentPos) * t;
					granade.center = interpolatedPos;

					if (tracehullsphere(granade)) {
						path.emplace_back(interpolatedPos);

						Vec3 surfaceNormal;
						if (!GetSurfaceNormal(interpolatedPos, surfaceNormal))
							break;
						surfaceNormal = surfaceNormal.normalize();
						float normalVelocityMagnitude = Dot(currentVel, surfaceNormal);
						Vec3 normalVel = surfaceNormal * normalVelocityMagnitude;
						Vec3 velocityTg = currentVel - normalVel;
						
						normalVel = normalVel * (CoR * -1.0f);
						velocityTg = velocityTg * friction;
						currentVel = normalVel + velocityTg;
						currentPos = interpolatedPos + surfaceNormal;
						collided = true;
						bounceCount++;
						break;
					}
				}
				if (!collided) {
					currentPos = nextPos;
				}
				if (std::fabsf(currentVel.x) < 0.1f && std::fabsf(currentVel.y) < 0.1f && std::fabsf(currentVel.z) < 0.1f)
					break;
			}

			return path;
		}

		inline void DrawPredictedTrajectory(std::vector<Vec3>& path, VIEW_MATRIX& viewMatrix) {
			for (size_t i = 1; i < path.size(); i++) {
				Vec3 start, end;
				Vec2 screenPos1, screenPos2;

				start = path[i-1];
				end = path[i];
				
				if (start.world2screen(viewMatrix, &screenPos1) && end.world2screen(viewMatrix, &screenPos2)) {
					imWrapper::ImArtist::get().line(screenPos1, screenPos2, floatToColor(shared::config.espconfig.targetColors), shared::config.espconfig.width);
				}
				else {
					std::cout << "not Visible! [draw_predic_traj]" << std::endl;
				}
			}
			std::vector<Vec3>().swap(path);
		}
	}

	inline void GrenadePred(LocalPlayer& localPlayer) {
		if (localPlayer.weaponID == weapons::weapons::weapon_hegrenade ||
			localPlayer.weaponID == weapons::weapons::weapon_incgrenade ||
			localPlayer.weaponID == weapons::weapons::weapon_smokegrenade ||
			localPlayer.weaponID == weapons::weapons::weapon_flashbang || 
			localPlayer.weaponID == weapons::weapons::weapon_molotov)
		{
			std::cout << "in [grenade_pred]" << std::endl;
			if (mouseActive()) {
				std::cout << "mouse is active" << std::endl;
				shared::throw_str = localPlayer.throwStrenght();
				float throw_strenght = 1.0f;
				Vec3 playerVel = localPlayer.vecVelocity();
				localPlayer.getViewAngles();
				traj.m_vInitialVelocity = projectile::CalculateThrowVelocity(localPlayer.viewAngles, throw_strenght, playerVel);
				traj.m_vInitialPos = localPlayer.origin + localPlayer.vecView();
				

				traj.predicted = projectile::SimulateGrenadeTrajectory(traj.m_vInitialVelocity, traj.initialPos);
			}
		}
	}

	inline void draw(VIEW_MATRIX& vM) {
		projectile::DrawPredictedTrajectory(traj.predicted, vM);
	}
}