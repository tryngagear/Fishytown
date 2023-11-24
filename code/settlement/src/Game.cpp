#include "settlement/Game.h"
#include "SDL2/SDL.h"

#include "modules/core_module.h"
#include "components/core_component.h"

using namespace settlement;

bool Game::InitializeSimulation()
{
	world.import<modules::CoreModule>();

	// Create main window entity
	auto window = world.entity("MainWindow");

	window.add<components::MainWindow>();
	window.set<components::Window>({ mainWindow, true });

	return true;
}

void Game::TerminateSimulation()
{

}

void Game::HandleEvents()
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
	mainWindow = nullptr;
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

	// Create main window
	mainWindow = SDL_CreateWindow(config.windowTitle, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, config.width, config.height, SDL_WINDOW_SHOWN);
	if (!mainWindow) {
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
		HandleEvents();
		world.progress();
	}
}

void Game::Shutdown()
{
	TerminateSimulation();
	QuitSDL();
}


