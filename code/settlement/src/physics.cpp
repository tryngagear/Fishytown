#include "components/physics_component.h"
#include "systems/physics_system.h"
#include "modules/physics_module.h"

using namespace settlement;

void components::RegisterPhysicsComponents(flecs::world& world){
	world.component<components::Position>();
	world.component<components::Rotation>();
	world.component<components::Scale>();
	world.component<components::Velocity>();
	world.component<components::Acceleration>();
	
	world.component<components::PhysicsObject>();
	world.component<components::Collidable>();
}

modules::PhysicsModule::PhysicsModule(flecs::world& world) {
	world.module<modules::PhysicsModule>();
	components::RegisterPhysicsComponents(world);
}