#include "modules/core_module.h"
#include "components/core_component.h"
#include "systems/windowing_system.h"

using namespace settlement::modules;

CoreModule::CoreModule(flecs::world& world) : RenderingModule(world)
{
	// Register components
	world.component<components::MainWindow>();
	world.component<components::Window>();

	// Register systems
	systems::AddWindowSystem(world);

}
