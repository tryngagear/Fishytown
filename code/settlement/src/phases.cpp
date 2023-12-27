#include "headers/phases.h"

using namespace settlement;

void systems::RegisterPhaseSystems(flecs::world& world)
{
	TransformPhase = world.entity()
		.add(flecs::Phase)
		.depends_on(flecs::OnUpdate);
	RenderPhase = world.entity()
		.add(flecs::Phase)
		.depends_on(TransformPhase);
	ScreenUpdate = world.entity()
		.add(flecs::Phase)
		.depends_on(RenderPhase);
}

modules::PhasesModule::PhasesModule(flecs::world& world)
{
	world.module<modules::PhasesModule>();
}