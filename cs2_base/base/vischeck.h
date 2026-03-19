#pragma once


#include <fstream>
#include <filesystem>
#include <map>
#include <vector>
#include "../vischeck/raytrace.h"
#include "gameobjs.h"
#include "../util/auxtypes.h"

#define SEARCHLENGTH 8128

namespace visibilityCheck {

	inline int nBones=0;
	inline float maxdistance = 1000;
	class map_parser {
	public:
		std::vector<Triangle> triangles;
		KDNode** kd_tree;

		std::string currentMap;
		std::vector<std::string> loadedMaps;
		std::vector<std::string> availableMaps;

		std::map<std::string, int> indexMap;
		int currIndex = 0;

		bool vischeckPossible = false;

		void _unload(int index) {
			kd_tree[index]->deleteKDTree(kd_tree[index]);
		}

		void unload() {
			for (int i = 0; i < loadedMaps.size(); i++) {
				_unload(i);
			}
			free(kd_tree);
		}

		void unload_by_name(std::string name) {
			auto begin = std::chrono::steady_clock::now();

			int index = indexMap[name];
			_unload(index);
			loadedMaps.erase(loadedMaps.begin() + index);
			indexMap.erase(name);

			auto i_end = std::chrono::steady_clock::now();
			std::cout << "[MAP] Unloaded {" << name << " }" << std::chrono::duration<double, std::milli>(i_end - begin).count() << "ms" << std::endl;
			if (currIndex == index) {
				vischeckPossible = false;
			}
		}

		void init() {
			availableMaps = checkGeometryFiles();
			kd_tree = (KDNode**)malloc(sizeof(KDNode*) * availableMaps.size());
			if (!kd_tree) printf("failure allocating geometry array\n");
		}

		void load_map(std::string map_name) {

			if (indexMap.contains(map_name)) {
				currIndex = indexMap[map_name];
				return;
			}

			static int currIdx = 0;
			

			std::ifstream in(map_name + ".g3o", std::ios::in | std::ios::binary);

			in.seekg(0, std::ios::end);
			std::streamsize fileSize = in.tellg();
			in.seekg(0, std::ios::beg);

			std::size_t num_elements = fileSize / sizeof(Triangle);
			triangles.resize(num_elements);
			if (!in.read(reinterpret_cast<char*>(triangles.data()), fileSize))
				throw std::runtime_error("Failed to read file: " + map_name + ".g3o");

			in.close();
			currIndex = currIdx;
			kd_tree[currIndex] = buildKDTree(triangles);
			indexMap.insert({ map_name, currIndex });
			loadedMaps.push_back(map_name);
			currIdx += 1;
			std::vector<Triangle>().swap(triangles);
		}

		bool is_visible(Vec3 ray_origin, Vec3 ray_end, float* forward = nullptr) {
			return !rayIntersectsKDTree(kd_tree[currIndex], ray_origin, ray_end, forward);
		}

		float raytraceCrosshairDistance(Vec3 ray_origin, Vec3 viewAngles) {
			viewAngles.x = -viewAngles.x;
			Vec3 direction = Vec3(viewAngles.fromAngles()).normalize();
			float dist = 100.0f;
			Vec3 ray_end = ray_origin + direction * 100;
			while (is_visible(ray_origin, ray_end)) {
				if (dist > maxdistance)
					break;
				ray_origin = ray_end;
				ray_end = ray_origin + direction * 100;
				dist += 100.0f;
			}
			Vec2 rs2s, re2s;
			//float ret;
		
			//if (is_visible(ray_origin, ray_end, &ret)) return 100.0f;
			
			return dist;
		}

		std::vector<std::string> checkGeometryFiles()
		{
			std::vector<std::string> triFiles;
			for (const auto& file : std::filesystem::directory_iterator(".")) {
				if (file.path().extension() == ".g3o") {
					std::string name = file.path().string();
					name = name.substr(2, name.length()-6);
					triFiles.push_back(name);
				}
			}
			return triFiles;
		}

		void handleMapChange(std::string map)
		{
			currentMap = std::string(map);
			bool geometryFound = false;
			for (auto loadedMap : availableMaps) {
				if (!loadedMap.compare(map)) {
					printf("map [%s] found\n", map.c_str());
					auto begin = std::chrono::steady_clock::now();
					try {
						load_map(map);
						geometryFound = true;
						auto i_end = std::chrono::steady_clock::now();
						std::cout << "[MAP] Loaded {" << map << " }" << std::chrono::duration<double, std::milli>(i_end - begin).count() << "ms" << std::endl;
						break;
					}
					catch (std::runtime_error& e) {
						printf(e.what());
					}
				}
			}
			if (!geometryFound) {
				vischeckPossible = false;
				return;
			}
			vischeckPossible = true;
		}
	};

	bool check(Entity& entity, Vec3 ray_start, std::vector<bones::bones> toCheck = std::vector<bones::bones>());
}