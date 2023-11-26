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
	window.add<components::MainWindow>();

	// Create window table
	//auto it = world.query<components::Window>();

	// auto table = ecs_get_table(world.c_ptr(), flecs::type_id<components::Window>());
	// this->windowTable = flecs::table(this->world, table);

	auto win2 = components::CreateWindowEntity(world, "bb", "aa", 700, 600);

	this->windowTable = window.table();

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
			case SDL_WINDOWEVENT:
			{
				HandleWindowEvent(event);
				break;
			}

		case SDL_QUIT:
			world.quit();
			exitRequested = true;
			break;
		}
	}
}

void Game::HandleWindowEvent(SDL_Event& event)
{
	auto it = world.query<components::Window>();
	switch (event.window.event)
	{
		case SDL_WINDOWEVENT_RESIZED:
		{
			auto resizeEvent = events::OnWindowResize();
			resizeEvent.windowId = event.window.windowID;
			resizeEvent.width = event.window.data1;
			resizeEvent.height = event.window.data2;
			
			this->world.event<events::OnWindowResize>()
				.id<components::Window>()
				.table(this->windowTable)
				.ctx(resizeEvent)
				.emit();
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


