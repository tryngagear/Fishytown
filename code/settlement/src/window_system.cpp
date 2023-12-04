#include "ecs/window.h"
#include "SDL2/SDL.h"

using namespace settlement;


void systems::WindowUpdateSystem(flecs::entity e, components::Window& window)
{
	
}

void systems::WindowOnAddSystem(flecs::entity e, components::WindowSettings& settings, components::Window& window)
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

	//delete settings component	
	e.remove<components::WindowSettings>();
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

flecs::entity settlement::CreateWindowEntity(flecs::world& world, cstring entityName, cstring title, u32 width, u32 height)
{
    auto win = world.entity(entityName);
    win.set<components::WindowSettings>({ title, width, height });
    win.add<components::Window>();

    return win;
}