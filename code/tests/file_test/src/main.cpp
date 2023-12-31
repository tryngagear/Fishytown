#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <iostream>
#include <memory>

#include "SDL2/SDL.h"

#include "config.h"
#include "settlement_core/filesystem.h"
#include "settlement_core/logger.h"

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
	CreateConsole();
	core::InitializePhysFS();

	printf("Game Name: %s\n", GAME_NAME);
	printf("Asset directory: %s\n", ASSET_DIR);

	//Wait
	std::cin.get();

	return 0;
}