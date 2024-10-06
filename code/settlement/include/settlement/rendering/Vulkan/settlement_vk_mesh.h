#ifndef SETTLEMENT_MESH_VK
#define SETTLEMENT_MESH_VK

#include "settlement_vk_types.h"

struct vertex_test {
	settlement::math::Vec3f pos;
	settlement::math::Vec3f normal;
	settlement::math::Vec4f color;
	float uvx;
	float uvy;
};

struct test_surface {
	std::vector<vertex_test> vertices;
	std::vector<uint32_t> indices;

	vulkan_buffer vertexBuffer;
	vulkan_buffer indexBuffer;

	bool load_from_obj(const char*);
};

struct mesh_test {
	std::vector<vertex_test> vertices;
	
	vulkan_buffer vertexBuffer;
	bool upload_mesh(std::vector<u32>, std::vector<u32>);
	bool load_from_gltf(const char*);
};

struct mesh_geometry {
	u32 vertexCount;
	u32 indexCount;
};

struct mest_asset {
	std::string name;
	mesh_geometry geometry;
	vulkan_buffer meshBuffer;
};

#endif