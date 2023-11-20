#include "modules/rendering_module.h"
#include "components/rendering_component.h"

using namespace settlement::modules;

RenderingModule::RenderingModule(flecs::world& world)
{
	world.module<RenderingModule>();

	// Register components
	world.component<components::Renderable>();

}
