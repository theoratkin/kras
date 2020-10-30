#pragma once

#include <string>
#include <vector>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtx/hash.hpp>

#include "tinyobjloader/tiny_obj_loader.h"
#include "../resource_manager.hpp"

namespace kr {
namespace res {

struct OBJVertex {
	glm::vec3 pos;
	glm::vec3 normal;
	glm::vec2 texcoord;
	glm::vec3 color;
	float material;

	bool operator==(const OBJVertex& other) const {
		return
			pos == other.pos &&
			normal == other.normal &&
			texcoord == other.texcoord &&
			color == other.color &&
			material == other.material;
	}
};

struct OBJModel {
	std::string path;
	std::vector<uint32_t> indices;
	std::vector<OBJVertex> vertices;
	std::vector<tinyobj::material_t> materials;

	size_t indices_sizeb() const
	{
		return indices.size() * sizeof(uint32_t);
	}

	size_t vertices_sizeb() const
	{
		return vertices.size() * sizeof(OBJVertex);
	}
};

class OBJLoader {
public:
	OBJLoader(ResourceManager* manager) : p_res_mngr(manager) {}

	OBJModel load(const std::string& path);

private:
	OBJVertex create_vertex(const tinyobj::attrib_t& attrib, const tinyobj::index_t& index);

	void print_debug_info(const OBJModel& model);

private:
	ResourceManager* p_res_mngr;
};

}}
