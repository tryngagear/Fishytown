#include "ecs/window.h"

flecs::entity settlement::CreateWindowEntity(flecs::world& world, cstring entityName, WindowSettings& settings)
{
    auto entity = world.entity(entityName);
    auto window = entity.get_mut<components::Window>();

    window->handle = SDL_CreateWindow(
		settings.title,
		SDL_WINDOWPOS_UNDEFINED,
		SDL_WINDOWPOS_UNDEFINED,
		settings.width,
		settings.height,
		settings.flags
	);

    window->focused = true;
	window->windownId = SDL_GetWindowID(window->handle);

    return entity;
}

void settlement::SetMainWindow(flecs::entity& e)
{
    e.add<components::MainWindow>();
}