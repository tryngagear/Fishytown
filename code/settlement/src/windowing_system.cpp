#include "headers/phases.h"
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
		SDL_WINDOW_SHOWN | SDL_WINDOW_OPENGL
	);
	window.context = SDL_GL_CreateContext(window.handle);
	SDL_GL_MakeCurrent(window.handle, window.context);
	if (!window.context) {
		printf("Failed to create OpenGL context: %s\n", SDL_GetError());
	}
	glViewport(0, 0, settings.width, settings.height);
}

void systems::WindowSystem(flecs::entity e, components::Window& window)
{
	SDL_GL_SwapWindow(window.handle);
}

void systems::RegisterWindowSystems(flecs::world& world)
{
	world.system<components::Window>()
		.kind<settlement::ScreenUpdate>()
		.each(systems::WindowSystem);
}

void systems::RegisterWindowEvents(flecs::world &world)
{
	world.observer<components::WindowSettings, components::Window>()
		.event(flecs::OnAdd)
		.each(systems::WindowOnAddSystem);
}