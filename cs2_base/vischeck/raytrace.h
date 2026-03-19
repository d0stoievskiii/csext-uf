#pragma once

#include <iostream>
#include <vector>
#include <fstream>
#include <chrono>
#include <algorithm>
#include "vector.h"

#define INRANGE(x, a, b) (x >= a && x <= b)
#define getBits(x) (INRANGE(x, '0', '9') ? (x - 0) : ((x&(~0x20)) - 'A' + 0xa))
#define get_byte(x) (getBits(x[0]) << 4 | getBits(x[1]))

typedef struct _BB {
	Vec3 min, max;

	bool intersect(Vec3& ray_origin, Vec3& ray_end) const {
		Vec3 dir = ray_end - ray_origin;
		dir = dir.normalize();

		float t1 = (min.x - ray_origin.x) / dir.x;
		float t2 = (max.x - ray_origin.x) / dir.x;
		float t3 = (min.y - ray_origin.y) / dir.y;
		float t4 = (max.y - ray_origin.y) / dir.y;
		float t5 = (min.z - ray_origin.z) / dir.z;
		float t6 = (max.z - ray_origin.z) / dir.z;

		float tmin = std::max(std::max(std::min(t1, t2), std::min(t3, t4)), std::min(t5, t6));
		float tmax = std::min(std::min(std::max(t1, t2), std::max(t3, t4)), std::max(t5, t6));

		if (tmax < 0) return false;
		if (tmin > tmax) return false;

		return true;
	}
	inline bool intersectsSphere(const Vec3& center, float radius) {

		float closestX = ((min.x) > ((((center.x) < (max.x)) ? (center.x) : (max.x)))) ? (min.x) : ((((center.x) < (max.x)) ? (center.x) : (max.x)));
		float closestY = ((min.y) > ((((center.y) < (max.y)) ? (center.y) : (max.y)))) ? (min.y) : ((((center.y) < (max.y)) ? (center.y) : (max.y)));
		float closestZ = ((min.z) > ((((center.z) < (max.z)) ? (center.z) : (max.z)))) ? (min.z) : ((((center.z) < (max.z)) ? (center.z) : (max.z)));

		Vec3 closestPoint(closestX, closestY, closestZ);
		Vec3 diff = closestPoint - center;

		return diff.length() <= radius;
	}


} BoundingBox;

typedef struct _Triangle {
	Vec3 p1, p2, p3;

	bool intersect(Vec3 ray_origin, Vec3 ray_end, float* distance_to_plane) const {
		const float EPSILON = 0.0000001f;
		Vec3 edge1, edge2, h, s, q, _p2, _p3, normal, orig_to_p1;
		float a, f, u, v, t;
		//hate this
		_p2 = p2;
		_p3 = p3;
		
		edge1 = _p2 - p1;
		edge2 = _p3 - p1;

		h = crossProduct(ray_end - ray_origin, edge2);
		a = Dot(edge1, h);
		
		if (a > -EPSILON && a < EPSILON)
			return false;

		f = 1.0f / a;
		s = ray_origin - p1;
		u = f * Dot(s, h);

		if (u < 0.0f || u > 1.0f)
			return false;

		q = crossProduct(s, edge1);
		v = f * Dot((ray_end - ray_origin), q);

		if (v < 0.0f || u + v > 1.0f)
			return false;

		t = f * Dot(edge2, q);

		if (t > EPSILON && t < 1.0f) {
			return true;
		}

		return false;
	}

} Triangle;

inline void getClosestPoint(Vec3& point, Vec3& a, Vec3& b, _Out_ Vec3& closestPoint, float& minDist) {
	Vec3 ab = (b - a);

	//|pa|*cos(pâb) = dot(ap,ab)/dot(ab,ab)
	float t = Dot((point - a), ab) / ab.length() * ab.length();
	if (t > 1.0f)
		t = 1.0f;
	if (t < 0.f)
		t = 0.0f;
	Vec3 projection = a + ab * t;

	float dist = (point - projection).length();

	if (dist < minDist) {
		minDist = dist;
		closestPoint = projection;
	}
}

inline Vec3 closestPointOnTriangle(Vec3& point, Triangle& triangle, float& u, float& v, float& w)
{
	Vec3 edge1 = triangle.p2 - triangle.p1;
	Vec3 edge2 = triangle.p3 - triangle.p1;

	//get normal of triangle plane
	Vec3 normal = crossProduct(edge1, edge2).normalize();

	Vec3 p1_to_point = point - triangle.p1;
	//projection on the normal gives distance
	float distance = Dot(p1_to_point, normal);

	Vec3 projectedPoint = point - normal * distance;

	Vec3 v2 = projectedPoint - triangle.p1;

	float d00 = Dot(edge1, edge1);
	float d01 = Dot(edge1, edge2);
	float d11 = Dot(edge2, edge2);
	float d20 = Dot(v2, edge1);
	float d21 = Dot(v2, edge2);

	float denom = d00 * d01 - d01 * d01;
	if (std::fabs(denom) < 1e-8)
		return triangle.p1;

	v = (d11 * d20 - d01 * d21) / denom;
	w = (d00 * d21 - d01 * d20) / denom;
	u = 1.0f - u - w;

	if (u >= 0.0f && v >= 0.0f && w >= 0.0f) {
		return Vec3(triangle.p1 * u) + (triangle.p2 * v) + (triangle.p3 * w);
	}

	Vec3 closestPoint = triangle.p1;
	float minDist = (point - triangle.p1).length();

	getClosestPoint(point, triangle.p1, triangle.p2, closestPoint, minDist);
	getClosestPoint(point, triangle.p2, triangle.p3, closestPoint, minDist);
	getClosestPoint(point, triangle.p3, triangle.p1, closestPoint, minDist);

	return closestPoint;
}

struct KDNode {
	BoundingBox bbox;
	std::vector<Triangle> triangle;
	KDNode* left, * right = nullptr;
	int axis;

	void deleteKDTree(KDNode* node) {
		if (node == nullptr) return;

		deleteKDTree((KDNode*)node->left);
		deleteKDTree((KDNode*)node->right);

		delete node;
	}
};

inline bool rayIntersectsKDTree(KDNode* node, Vec3& ray_origin, Vec3& ray_end, float *hit_distance) {
	if (node == nullptr) return false;

	if (!node->bbox.intersect(ray_origin, ray_end))
		return false;
	if (node->triangle.size() > 0) {
		bool hit = false;
		for (auto& tri : node->triangle) {
			if (tri.intersect(ray_origin, ray_end, hit_distance)) {
				hit = true;
				if (hit_distance != nullptr) {
					Vec3 closestPoint;
					float u, v, w;
					closestPoint = closestPointOnTriangle(ray_origin, tri, u, v, w);
					*hit_distance = (closestPoint - ray_origin).length();
				}
				break;
			}
		}
		return hit;
	}
	bool hit_left = rayIntersectsKDTree(node->left, ray_origin, ray_end, hit_distance);
	bool hit_right = rayIntersectsKDTree(node->right, ray_origin, ray_end, hit_distance);

	return hit_left || hit_right;
}

inline BoundingBox calculateBoundingBox(const std::vector<Triangle>& triangles) {
	BoundingBox box;

	box.min = box.max = triangles[0].p1;
	for (const auto& tri : triangles) {
		for (const auto& p : { tri.p1, tri.p2, tri.p3 }) {
			box.min.x = std::min(box.min.x, p.x);
			box.min.y = std::min(box.min.y, p.y);
			box.min.z = std::min(box.min.z, p.z);
			box.max.x = std::max(box.max.x, p.x);
			box.max.y = std::max(box.max.y, p.y);
			box.max.z = std::max(box.max.z, p.z);
		}
	}
	return box;
}

inline KDNode* buildKDTree(std::vector<Triangle>& triangles, int depth = 0) {
	if (triangles.empty()) return nullptr;

	KDNode* node = new KDNode();
	node->bbox = calculateBoundingBox(triangles);
	node->axis = depth % 3;

	if (triangles.size() <= 3) {
		node->triangle = triangles;
		return node;
	}

	auto comparator = [axis = node->axis](const Triangle& a, const Triangle& b) {
		float a_center, b_center;
		switch (axis) {
		case 0:
			a_center = (a.p1.x + a.p2.x + a.p3.x) / 3;
			b_center = (b.p1.x + b.p2.x + b.p3.x) / 3;
			break;
		case 1:
			a_center = (a.p1.y + a.p2.y + a.p3.y) / 3;
			b_center = (b.p1.y + b.p2.y + b.p3.y) / 3;
			break;
		default:
			a_center = (a.p1.z + a.p2.z + a.p3.z) / 3;
			b_center = (b.p1.z + b.p2.z + b.p3.z) / 3;
			break;
		}
		return a_center < b_center;
	};
	std::nth_element(triangles.begin(), triangles.begin() + triangles.size() / 2, triangles.end(), comparator);

	std::vector<Triangle> left_triangles(triangles.begin(), triangles.begin() + triangles.size() / 2);
	std::vector<Triangle> right_triangles(triangles.begin() + triangles.size() / 2, triangles.end());

	node->left = buildKDTree(left_triangles, depth + 1);
	node->right = buildKDTree(right_triangles, depth + 1);

	return node;
}