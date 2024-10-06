#ifndef SETTLEMENT_MESH_LOAD
#define SETTLEMENT_MESH_LOAD


#include "fastgltf/core.hpp"
#include "fastgltf/types.hpp"
#include "settlement/rendering/Vulkan/settlement_vk_mesh.h"
#include "settlement/rendering/Vulkan/settlement_vk_types.h"
#include "settlement/math_common.h"
#include <string>
#include <vector>
#include <memory>


struct SurfaceDataTransferUnit
{
	u32 startIndex;
	u32 indexCount;
};

struct MeshDataTransferUnit
{
	std::string name;

	std::vector<SurfaceDataTransferUnit> surfaces;
	gpu_mesh_buffer meshBuffer;
	/*	
	std::vector<u32> indices;
	std::vector<u32> vertex;
	std::vector<settlement::math::Vec3f> pos;
	std::vector<settlement::math::Vec3f> normal;
	std::vector<settlement::math::Vec3f> color;
	std::vector<float> uvx;
	std::vector<float> uvy;
	*/
};

bool load_mesh(const std::string& filepath, std::vector<std::shared_ptr<MeshDataTransferUnit>>&, VkDevice, VmaAllocator);
bool vk_upload_mesh(gpu_mesh_buffer&, VkDevice, VmaAllocator, std::vector<vertex_test>&, std::vector<u32>&);

#endif // !SETTLEMENT_MESH_LOAD
