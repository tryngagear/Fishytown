#include "modules/physics_module.h"
#include "ecs/physics.h"

using namespace settlement;

void modules::PhysicsModule::RegisterComponents(flecs::world& world) {
	world.component<components::Position>();
	world.component<components::Rotation>();
	world.component<components::Scale>();
	world.component<components::Velocity>();
	world.component<components::Acceleration>();
}

void modules::PhysicsModule::RegisterSystems(flecs::world& world) {

}

void modules::PhysicsModule::RegisterEvents(flecs::world& world) {

}

modules::PhysicsModule::PhysicsModule(flecs::world& world) {
	world.module<PhysicsModule>();

	RegisterComponents(world);
	RegisterSystems(world);
	RegisterEvents(world);
}