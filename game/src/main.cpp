
#include <memory>

#include "SDL.h"

#include "settlement_core/Application.h"

using namespace Settlement;

std::unique_ptr<Core::Application> app;

//SDL2 main
int main(int argc, char* argv[])
{
	app = std::make_unique<Core::Application>();

	Core::ApplicationConfig config{};
	config.title = "Fishy Town";
	config.width = 800;
	config.height = 600;

	if (app->Initialize(config))
	{
		app->Run();
		app->Terminate();
	}

	return app->GetExitCode();
}