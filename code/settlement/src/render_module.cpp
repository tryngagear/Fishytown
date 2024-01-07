#include "modules/render_module.h"
#include "settlement/ecs/render.h"

using namespace settlement;

void modules:::RenderModule::RegisterComponents(flecs::world& world)
{
	// Register components
	world.component<components::Renderer>();
	world.component<components::Renderable>();
	//world.component<components::BgfxSingleton>();
	world.component<components::WindowRef>();

}

void modules::RenderModule::RegisterSystems(flecs::world& world)
{

}

void modules::RenderModule::RegisterEvents(flecs::world& world)
{

}

modules::RenderModule::RenderModule(flecs::world& world)
{
	world.module<RenderModule>();

	RegisterComponents(world);
	RegisterSystems(world);
	RegisterEvents(world);
}
