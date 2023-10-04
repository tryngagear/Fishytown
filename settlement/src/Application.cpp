#include "core/Application.h"

using namespace Settlement::Core;

Application::Application()
{
	state = ApplicationState::Standby;
	exitCode = 0;
}

Application::~Application()
{

}

bool Application::Initialize()
{
	if (!SDL_Init(SDL_INIT_EVERYTHING))
	{
		return false;
	}


	//Create window
	window = std::make_unique<Core::Window>();
	window->Initialize();


	//Logger::info("Application initialized");
	return true;
}

void Application::Run()
{

}

void Application::Terminate()
{
	//Shuting down must be done in reverse order of initialization

	//Terminate window
	window->Destroy();

	//Terminate SDL
	SDL_Quit();

	state = ApplicationState::Terminated;
}
