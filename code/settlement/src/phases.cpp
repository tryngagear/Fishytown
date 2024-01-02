#include "headers/phases.h"

using namespace settlement;

void systems::RegisterPhaseKind(flecs::world& world)
{
	world.component<TransformPhase>();
	world.component<RenderPhase>();
	world.component<ScreenUpdate>();
}

void systems::RegisterPhaseSystems(flecs::world& world)
{
	world.entity<TransformPhase>()
		.add(flecs::Phase)
		.add(flecs::DependsOn, flecs::OnUpdate);
	world.entity<RenderPhase>()
		.add(flecs::Phase)
		.add(flecs::DependsOn, world.entity<TransformPhase>());
	world.entity<ScreenUpdate>()
		.add(flecs::Phase)
		.add(flecs::DependsOn, world.entity<RenderPhase>());
}

modules::PhasesModule::PhasesModule(flecs::world& world)
{
	world.module<modules::PhasesModule>();
	
	systems::RegisterPhaseKind(world);
	systems::RegisterPhaseSystems(world);
}