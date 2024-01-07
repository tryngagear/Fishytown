#ifndef SETTLEMENT_COMPONENT_MESH_H
#define SETTLEMENT_COMPONENT_MESH_H

#include <vector>
#include <flecs.h>

#include "common.h"
#include "math_common.h"
#include "geometry_common.h"

#include "material_component.h"
namespace settlement
{
	namespace components
	{
	/*
	* Vertex component
	*/
		struct Vertex
		{
			settlement::math::Vec3f position;
			settlement::math::Vec3f normal;
			settlement::math::Vec2f texCoords;
			//settlement::math::Vec3f tangent;
			//settlement::math::Vec3f bitangent;
		};
	/*
	* Mesh component
	* Holds the data needed for rendering a mesh
	*/
		struct Mesh
		{
			std::vector<Vertex> vertices;
			std::vector<unsigned int> indices;
			u32 vao, vbo, ebo;
		};

		/*
		* Static mesh component
		* Used for meshes that do not change
		*/
		struct StaticMesh : public Mesh
		{

		};
		/*
		* tags
		*/
		struct HasMaterial{};

		void RegisterMeshComponents(flecs::world& world);
		Mesh CreateCube();
		Mesh CreateMesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices);
		void MeshInit(Mesh& mesh);
	}
}

#endif