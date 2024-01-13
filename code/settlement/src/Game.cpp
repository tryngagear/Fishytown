#include "settlement/Game.h"
#include "SDL2/SDL.h"
#include <iostream>

#include "modules/window_module.h"
#include "modules/render_module.h"
#include "ecs/window.h"
#include "ecs/render.h"

using namespace settlement;

bool Game::InitializeSimulation()
{
	world.import<modules::WindowModule>();
	world.import<modules::RenderModule>();

	// Create main window entity
	auto windowSettings = WindowSettings {
		config.windowTitle,
		config.width,
		config.height,
		SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE
	};

	auto window = CreateWindowEntity(world, "MainWindow", windowSettings);	
	SetMainWindow(window);

	core::LogDebug("Main Window created!");

	this->windowTable = window.table();

	//  Initialize rendering
	auto renderer = CreateRendererEntity(world, "MainRenderer", window);

	core::LogDebug("Main Renderer created!");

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
	printf("Initializing game\n");
	if (!Application::Initialize(config)) {
		printf("Error initializing application\n");
		return false;
	}
	
	// Init SDL2
	if (!InitSDL(SDL_INIT_EVERYTHING)) {
		//TODO: Log error
		return false;
	}
	// Init OpenGL
	if (!InitOpenGL()) {
		//TODO: Log error
		printf("Error initializing OpenGL\n");
		core::LogError("Failed to initialize SDL2");
		return false;
	}
	
	// Initialize simulation
	if (!InitializeSimulation()) {
		core::LogError("Failed to initialize simulation");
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


