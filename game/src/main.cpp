
#include <memory>

#include "SDL.h"
#include "settlement/core/Application.h"

using namespace Settlement;

std::unique_ptr<Core::Application> app;

//SDL2 main
int main(int argc, char* argv[])
{
	app = std::make_unique<Core::Application>();
	if (app->Initialize())
	{
		app->Run();
		app->Terminate();
	}

	return app->GetExitCode();
}