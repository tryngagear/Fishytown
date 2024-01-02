#include "modules/render_module.h"
#include "settlement/ecs/render.h"

using namespace settlement;
using namespace settlement::modules;

RenderModule::RenderModule(flecs::world& world)
{
	world.module<RenderModule>();

	// Register components
	world.component<components::Renderable>();
	world.component<components::BgfxSingleton>();

}
