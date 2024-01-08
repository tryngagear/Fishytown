#include "modules/material_module.h"
#include "ecs/material.h"

using namespace settlement;

void modules::MaterialModule::RegisterComponents(flecs::world& world)
{
	// Register components
	world.component<components::Material>();
	world.component<components::MatRef>();
}

void modules::MaterialModule::RegisterSystems(flecs::world& world)
{

}

void modules::MaterialModule::RegisterEvents(flecs::world& world)
{

}

modules::MaterialModule::MaterialModule(flecs::world& world)
{
	world.module<MaterialModule>();

	RegisterComponents(world);
	RegisterSystems(world);
	RegisterEvents(world);
}