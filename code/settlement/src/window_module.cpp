#include "modules/window_module.h"
#include "gameplay/window.h"

using namespace settlement;

void modules::WindowModule::RegisterComponents(flecs::world& world)
{
    world.component<components::MainWindow>();
    world.component<components::Window>();
    world.component<components::WindowSettings>();
}

void modules::WindowModule::RegisterSystems(flecs::world& world)
{
	world.system<components::Window>()
		.each(systems::WindowUpdateSystem);
}

void modules::WindowModule::RegisterEvents(flecs::world &world)
{
	world.observer<components::WindowSettings, components::Window>("OnWindowAdd")
		.event(flecs::OnAdd)
		.each(systems::WindowOnAddSystem);
	
	world.observer<components::Window>("OnWindowEvent")
		.event<events::OnWindowResize>()
		.each(systems::WindowOnEventSystem);
}

modules::WindowModule::WindowModule(flecs::world& world)
{
	world.module<modules::WindowModule>();

	RegisterComponents(world);
	RegisterSystems(world);
	RegisterEvents(world);
}
