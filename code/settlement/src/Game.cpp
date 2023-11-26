#include "settlement/Game.h"
#include "SDL2/SDL.h"

#include "modules/window_module.h"
#include "components/window_component.h"

using namespace settlement;

bool Game::InitializeSimulation()
{
	world.import<modules::WindowModule>();

	// Create main window entity
	auto window = components::CreateWindowEntity(world, "MainWindow", config.windowTitle, config.width, config.height);

	return true;
}

void Game::TerminateSimulation()
{

}

void Game::PoolEvents()
{
	SDL_Event event;
	while (SDL_PollEvent(&event))
	{
		switch (event.type)
		{
		case SDL_QUIT:
			exitRequested = true;
			break;
		}
	}
}

Game::Game() : core::Application()
{

}

Game::~Game()
{

}

bool Game::Initialize(core::ApplicationConfig config)
{
	if (!Application::Initialize(config)) {
		return false;
	}

	// Init SDL2
	if (!InitSDL(SDL_INIT_EVERYTHING)) {
		//TODO: Log error
		return false;
	}

	// Initialize simulation
	if (!InitializeSimulation()) {
		//TODO: Log error
		return false;
	}

	return true;
}

void Game::Update()
{
	while (!exitRequested)
	{
		PoolEvents();
		world.progress();
	}
}

void Game::Shutdown()
{
	TerminateSimulation();
	QuitSDL();
}


