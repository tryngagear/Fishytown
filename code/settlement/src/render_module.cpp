#include "modules/render_module.h"
#include "settlement/ecs/render.h"

using namespace settlement;

RenderModule::RenderModule(flecs::world& world)
{
	// Register components
	world.component<components::Renderable>();
	world.component<components::BgfxSingleton>();

}
