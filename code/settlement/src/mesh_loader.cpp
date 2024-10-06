#include <fastgltf/glm_element_traits.hpp>
#include <fastgltf/types.hpp>
#include <fastgltf/core.hpp>
#include <fastgltf/util.hpp>
#include <fastgltf/tools.hpp>

#include "settlement/files/mesh_loader.h"
#include "rendering/Vulkan/settlement_vk.h"
bool load_mesh(const std::string& filepath, std::vector<std::shared_ptr<MeshDataTransferUnit>>& meshTransfer, VkDevice device, VmaAllocator allocator)
{
	fastgltf::GltfDataBuffer data;
	data.loadFromFile(filepath);

	constexpr auto gltfOptions = fastgltf::Options::LoadGLBBuffers
		| fastgltf::Options::LoadExternalBuffers;
	fastgltf::Asset gltf;
	fastgltf::Parser parser{};

	auto load = parser.loadGltfBinary(&data, filepath);
	if (!load)
	{
		return false;
	}
	else {
		gltf = std::move(load.get());
	}
	//std::vector<std::shared_ptr<MeshDataTransferUnit>> meshData;

	std::vector<u32> indices;
	std::vector<vertex_test> vertices;
	for (fastgltf::Mesh& mesh : gltf.meshes)
	{
		MeshDataTransferUnit mdtu;
		//std::vector<u32> geoIndices;
		//std::vector<u32> vertexIndices;
		mdtu.name = mesh.name;

		indices.clear();
		vertices.clear();

		for (auto&& p : mesh.primitives)
		{
			SurfaceDataTransferUnit sdtu;
			//auto& gltf = p;
			sdtu.startIndex = (u32)indices.size();
			sdtu.indexCount = (u32)gltf.accessors[p.indicesAccessor.value()].count;
			
			size_t initialVTXSize = vertices.size();

			fastgltf::Accessor& indexAccessor = gltf.accessors[p.indicesAccessor.value()];
			indices.reserve(indices.size() + indexAccessor.count);

			fastgltf::iterateAccessor<u32>(gltf, indexAccessor, [&](u32 idx) {
				indices.push_back(idx + initialVTXSize);
			});

			fastgltf::Accessor& positionAccessor = gltf.accessors[p.findAttribute("POSITION")->second];
			vertices.resize(vertices.size() + positionAccessor.count);

			fastgltf::iterateAccessorWithIndex<glm::vec3>( //forced to used glm for fastgltf
				gltf, positionAccessor, [&](glm::vec3 v, size_t index) {
				vertex_test vt;
				vt.pos = { v.x, v.y, v.z };
				vt.normal = { 1.0f, 0.0f, 0.0f };
				vt.color = settlement::math::Vec4f(1.0f, 1.0f, 1.0f, 1.0f);
				vt.uvx = 0.0f;
				vt.uvy = 0.0f;
				vertices[initialVTXSize + index] = vt;
			});

				auto v_normal = p.findAttribute("NORMAL");
				if (v_normal != p.attributes.end()) {
					fastgltf::iterateAccessorWithIndex<glm::vec3>(gltf, gltf.accessors[(*v_normal).second],
						[&](settlement::math::Vec3f v, size_t index) {
						vertices[initialVTXSize + index].normal = v;
					});
				}
				auto v_uv = p.findAttribute("TEXCOORD_0");
				if (v_uv != p.attributes.end()) {
					fastgltf::iterateAccessorWithIndex<glm::vec2>(gltf, gltf.accessors[(*v_uv).second],
						[&](settlement::math::Vec2f v, size_t index) {
						vertices[initialVTXSize + index].uvx = v.xy[0];
						vertices[initialVTXSize + index].uvy = v.xy[1];
					});
				
				auto v_color = p.findAttribute("COLOR_0");
				if (v_color != p.attributes.end()) {
					fastgltf::iterateAccessorWithIndex<glm::vec3>(gltf, gltf.accessors[(*v_color).second],
						[&](settlement::math::Vec4f v, size_t index) {
						vertices[initialVTXSize + index].color = v;
					});
				}
				//meshTransfer.push_back(std::make_shared<MeshDataTransferUnit>(mdtu));
				mdtu.surfaces.push_back(sdtu);
		};
		constexpr bool OverrideColors = true;
		if (OverrideColors) {
			for (auto& v : vertices) {
				v.color = { v.normal.r, v.normal.g, v.normal.b, 1.0f };
			}
		}
		if(vk_upload_mesh(mdtu.meshBuffer, device, allocator, vertices, indices))//move this away
			meshTransfer.push_back(std::make_shared<MeshDataTransferUnit>(mdtu));
		else
			return false;
	}
	return true;
	}