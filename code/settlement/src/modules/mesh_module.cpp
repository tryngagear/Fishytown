#include "modules/mesh_module.h"
#include "ecs/mesh.h"

using namespace settlement;

void modules::MeshModule::RegisterComponents(flecs::world& world)
{
	// Register components
	world.component<components::Mesh>();
	world.component<components::StaticMeshTag>();
	world.component<components::DynamicMeshTag>();
	world.component<components::MaterialRef>();
}

void modules::MeshModule::RegisterSystems(flecs::world& world)
{

}

void modules::MeshModule::RegisterEvents(flecs::world& world)
{

}

modules::MeshModule::MeshModule(flecs::world& world)
{
	world.module<MeshModule>();

	RegisterComponents(world);
	RegisterSystems(world);
	RegisterEvents(world);
}