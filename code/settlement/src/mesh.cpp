#include "ecs/mesh.h"
#include "rendering/settlement_ogl.h"
using namespace settlement;

flecs::entity settlement::CreateMeshEntity(flecs::world& world, u32 meshFlags)
{
	auto entity = world.entity()
		.add<components::Mesh>();
	return entity;
}

flecs::entity settlement::CreateMeshCubeEntity(flecs::world& world, flecs::entity& material, u32 meshFlags)
{
	auto entity = world.entity()
		.add<components::Mesh>();
	components::Mesh& getMesh = *entity.get_mut<components::Mesh>();
	//getMesh.vertices.assign(geometry::cube_indicies, geometry::cube_indicies + 288);
	//getMesh.indices.assign(geometry::cube_vertices, geometry::cube_vertices + 36);

	return entity;
}

void settlement::MeshInit(flecs::entity& e)
{
	//oglMeshInit(*e.get_mut<components::Mesh>());//just hardcode this here for now
}

void settlement::DrawMesh(flecs::entity& e)
{
	
}