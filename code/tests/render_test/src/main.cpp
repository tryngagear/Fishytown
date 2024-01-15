#define WIN32_LEAN_AND_MEAN

#include <windows.h>

#include <iostream>
#include <memory>
#include <optional>

#include "SDL2/SDL.h"

#include "config.h"
#include "settlement_core/logger.h"

#include "settlement/Game.h"

using namespace settlement;

std::unique_ptr<Game> game;

int CreateConsole()
{
	AllocConsole();
	FILE* dummy;
	freopen_s(&dummy, "CONIN$", "r", stdin);
	freopen_s(&dummy, "CONOUT$", "w", stderr);
	freopen_s(&dummy, "CONOUT$", "w", stdout);

	return 0;

}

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