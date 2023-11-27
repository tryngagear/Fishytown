#include "systems/windowing_system.h"
#include "SDL2/SDL.h"

using namespace settlement;


void systems::WindowUpdateSystem(flecs::entity e, components::Window& window)
{
	
}

void systems::WindowOnAddSystem(flecs::entity e, const components::WindowSettings& settings, components::Window& window)
{
	// Create window
	window.handle = SDL_CreateWindow(
		settings.title,
		SDL_WINDOWPOS_UNDEFINED,
		SDL_WINDOWPOS_UNDEFINED,
		settings.width,
		settings.height,
		SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE
	);

	window.focused = true;
	window.windownId = SDL_GetWindowID(window.handle);
}

void systems::WindowOnEventSystem(flecs::iter& it, size_t i, components::Window& window)
{
	auto event = static_cast<WindowEvent*>(it.param());
	if(event->windowId != window.windownId)
		return;

	auto eventType = it.event().name();
	if (eventType == events::OnWindowResize::Name())
	{
		//auto resizeEvent = static_cast<events::OnWindowResize*>(event);
	}
}

void systems::RegisterWindowSystems(flecs::world& world)
{
	world.system<components::Window>()
		.kind(flecs::OnUpdate)
		.each(systems::WindowUpdateSystem);
}

void systems::RegisterWindowEvents(flecs::world &world)
{
	world.observer<components::WindowSettings, components::Window>("OnWindowAdd")
		.event(flecs::OnAdd)
		.each(systems::WindowOnAddSystem);
	
	world.observer<components::Window>("OnWindowEvent")
		.event<events::OnWindowResize>()
		.each(systems::WindowOnEventSystem);
}