#ifndef SETTLEMENT_ECS_MESH_H
#define SEELEMENT_ECS_MESH_H

#include <vector>
#include <flecs.h>

#include "common.h"
#include "math_common.h"
#include "geometry_common.h"

#include "material_component.h"
namespace settlement 
{
	enum MeshFlags
	{
		//for later
	};
	namespace components
	{	/*
		* Vertex Struct for Mesh Component
		*/
		struct Vertex
		{
			settlement::math::Vec3f position;
			settlement::math::Vec3f normal;
			settlement::math::Vec2f texCoords;
		};
		/*
		* Mesh Component
		* Contains the vertices, indices, and material reference of a mesh
		*/
		struct Mesh
		{
			std::vector<Vertex> vertices;
			std::vector<unsigned int> indices;
			u32 vao, vbo, ebo;
		};
		/*
		* Tags
		* StaticMeshTag - Indicates that the entity is a static mesh
		* DynamicMeshTag - Indicates that the entity is a dynamic mesh
		* MaterialRef - Relational reference to a material entity
		*/
		struct StaticMeshTag {};
		struct DynamicMeshTag {};
		struct MaterialRef {};
	}
	
	namespace systems
	{
		void MeshUpdateSystem(flecs::entity e, components::Mesh& mesh);
		void MeshOnEventSystem(flecs::iter& it, size_t event, components::Mesh& mesh);
	}

	namespace events
	{
	}
	flecs::entity CreateMeshEntity(flecs::world& world, u32 meshFlags);
	flecs::entity CreateMeshCubeEntity(flecs::world& world, flecs::entity& material, u32 meshFlags);
	
protected:
	void MeshInit(flecs::entity& entity); //initialize values of mesh in render system
	void DrawMesh(flecs::entity& entity); //draw mesh in render system
}
#endif // !SETTLEMENT_ECS_MESH_H
