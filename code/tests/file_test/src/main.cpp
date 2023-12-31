#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <iostream>
#include <memory>

#include "SDL2/SDL.h"

#include "config.h"
#include "settlement_core/logger.h"
#include "settlement_core/file/filesystem.h"
#include "settlement_core/file/Directory.h"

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

	// Initialize SDL2
	if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
		core::LogError("SDL_Init Error: %s", SDL_GetError());
		return 1;
	}

	printf("Game Name: %s\n", GAME_NAME);
	printf("Asset directory: %s\n", ASSET_DIR);

	core::Mount(ASSET_DIR, "/");

	auto assetFiles = core::GetDirectoryFileList("/");
	printf("Number of files in asset directory: %d\n", assetFiles.GetCount());

	if(core::Exists("lorem.txt")) {
		printf("lorem.txt exists!\n");
	}
	else {
		printf("lorem.txt does not exist! Something wrong on mounting?\n");
	}

	std::string fileContent = core::ReadFileText("lorem.txt");
	printf("lorem.txt content:\n%s\n", fileContent.c_str());

	//Wait
	std::cin.get();

	core::Unmount(ASSET_DIR);
	core::TerminatePhysFS();

	return 0;
}