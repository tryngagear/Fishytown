#include "systems/windowing_system.h"
#include "SDL2/SDL.h"

using namespace settlement;

void systems::WindowOnAddSystem(flecs::entity e, const components::WindowSettings& settings, components::Window& window)
{
	// Create window
	window.handle = SDL_CreateWindow(
		settings.title,
		SDL_WINDOWPOS_UNDEFINED,
		SDL_WINDOWPOS_UNDEFINED,
		settings.width,
		settings.height,
		SDL_WINDOW_SHOWN
	);
}

void systems::WindowSystem(flecs::entity e, components::Window& window)
{
	
}

void systems::RegisterWindowSystems(flecs::world& world)
{
	world.system<components::Window>()
		.kind(flecs::OnUpdate)
		.each(systems::WindowSystem);
}

void systems::RegisterWindowEvents(flecs::world &world)
{
	world.observer<components::WindowSettings, components::Window>()
		.event(flecs::OnAdd)
		.each(systems::WindowOnAddSystem);
}