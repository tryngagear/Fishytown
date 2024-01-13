#include "ecs/phases.h"

using namespace settlement;

void modules::PhasesModule::RegisterComponents(flecs::world& world)
{
	world.component<components::TransformPhase>();
	world.component<components::RenderDrawPhase>();
	world.component<components::ScreenUpdatePhase>();
}

void modules::PhasesModule::RegisterPhases(flecs::world& world)
{
	world.entity<components::TransformPhase>()
		.add(flecs::Phase)
		.add(flecs::DependsOn, flecs::OnUpdate);
	world.entity<components::RenderDrawPhase>()
		.add(flecs::Phase)
		.add(flecs::DependsOn, world.entity<components::TransformPhase>());
	world.entity<components::ScreenUpdatePhase>()
		.add(flecs::Phase)
		.add(flecs::DependsOn, world.entity<components::RenderDrawPhase>());
}

modules::PhasesModule::PhasesModule(flecs::world& world)
{
	world.module<modules::PhasesModule>();
	
	RegisterComponents(world);
	RegisterPhases(world);
}