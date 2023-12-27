#include <memory>

#include "SDL2/SDL.h"

#include "settlement/Game.h"

#include "config.h"

using namespace settlement;

std::unique_ptr<Game> game;

//SDL2 main
int main(int argc, char* argv[])
{
	game = std::make_unique<Game>();

	core::ApplicationConfig config{};
	config.windowTitle = GAME_NAME;
	config.width = 800;
	config.height = 600;
	config.glMajorVersion = 3;
	config.glMinorVersion = 3;
	
	if (game->Initialize(config))
	{
		game->Update();
		game->Shutdown();
	}

	return game->GetExitCode();
	
}