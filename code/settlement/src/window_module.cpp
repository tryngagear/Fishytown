#include "headers/phases.h"
#include "modules/window_module.h"
#include "components/window_component.h"
#include "systems/windowing_system.h"

using namespace settlement;

modules::WindowModule::WindowModule(flecs::world& world)
{
	world.import<modules::PhasesModule>();
	world.module<modules::WindowModule>();
	// Register components
	components::RegisterWindowComponents(world);

	// Register systems
	systems::RegisterWindowSystems(world);

	// Register events
	systems::RegisterWindowEvents(world);
}
