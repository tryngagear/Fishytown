#include "settlement/Game.h"
#include "SDL2/SDL.h"
#include <iostream>

#include "modules/window_module.h"
#include "components/window_component.h"

#include "modules/rendering_module.h"
#include "components/rendering/rendering_component.h"

#include "components/physics_component.h"

using namespace settlement;

bool Game::InitializeSimulation()
{
	world.import<modules::RenderingModule>();

	//Create main window entity
	auto window = components::CreateWindowEntity(world, "MainWindow", config.windowTitle, config.width, config.height);
	// Create main renderer entity
	auto renderer = components::CreateRenderEntity(world, "Renderer", window);
	
	glEnable(GL_DEPTH_TEST);
	//Test scene
	components::MaterialData materialData{
		"C:\\Random Projects\\fishytown\\code\\settlement\\assets\\gcos.jpg",
		"C:\\Random Projects\\fishytown\\code\\settlement\\assets\\shaders\\basic_vert.vs",
		"C:\\Random Projects\\fishytown\\code\\settlement\\assets\\shaders\\basic_frag.fs"
	}; //absolute path for testing
	auto material = components::CreateMaterialEntity(world, "TestMat", materialData);
	renderer.add<components::MaterialRef>(material);
	auto entity = world.entity("TestEntity")
		.set<components::Position>({ {0.0f, 0.0f, 1.0f} })
		.add<components::Rotation>()
		.add<components::Renderable>();
	auto entity1 = world.entity("TestEntity1")
		.set<components::Position>({ {0.0f, 0.0f, -1.0f} })
		.add<components::Rotation>()
		.add<components::Renderable>();
	auto entity2 = world.entity("TestEntity2")
		.set<components::Position>({ {1.0f, 0.0f, 0.0f} })
		.add<components::Rotation>()
		.add<components::Renderable>();
	auto entity3 = world.entity("TestEntity3")
		.set<components::Position>({ {-1.0f, 0.0f, 0.0f} })
		.add<components::Rotation>()
		.add<components::Renderable>();
	auto drawObject = components::CreateDrawObjectEntity(world, "TestDrawObject", material, entity);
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
		return false;
	}
	
	// Initialize simulation
	if (!InitializeSimulation()) {
		//TODO: Log error
		printf("Error initializing simulation\n");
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


