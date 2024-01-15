#define WIN32_LEAN_AND_MEAN

#include <windows.h>

#include <iostream>
#include <memory>
#include <optional>

#include "SDL2/SDL.h"

#include "settlement/RenderTest.h"

#include "config.h"
#include "settlement_core/logger.h"

using namespace settlement;

std::unique_ptr<RenderTest> renderTest;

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
	renderTest = std::make_unique<RenderTest>();

	core::ApplicationConfig config{};
	config.windowTitle = GAME_NAME;
	config.width = 800;
	config.height = 600;

	if (renderTest->Initialize(config))
	{
		renderTest->Update();
		renderTest->Shutdown();
	}

	return renderTest->GetExitCode();
}