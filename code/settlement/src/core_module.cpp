#include "modules/core_module.h"
#include "settlement_core/window.h"

using namespace settlement::modules;

CoreModule::CoreModule(flecs::world& world) : RenderingModule(world)
{
	// Register components
	world.component<core::Window>();
}
