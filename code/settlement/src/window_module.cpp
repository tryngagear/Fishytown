#include "headers/phases.h"
#include "modules/window_module.h"
#include "ecs/window.h"

using namespace settlement;

void modules::WindowModule::RegisterComponents(flecs::world& world)
{
    world.component<components::MainWindow>();
    world.component<components::Window>();
}

void modules::WindowModule::RegisterSystems(flecs::world& world)
{
	world.system<components::Window>()
		.each(systems::WindowUpdateSystem);
}

void modules::WindowModule::RegisterEvents(flecs::world &world)
{	
	world.observer<components::Window>("OnWindowEvent")
		.event<events::OnWindowResize>()
		.each(systems::WindowOnEventSystem);
}

modules::WindowModule::WindowModule(flecs::world& world)
{
	world.import<modules::PhasesModule>();
	world.module<modules::WindowModule>();

	RegisterComponents(world);
	RegisterSystems(world);
	RegisterEvents(world);
}
