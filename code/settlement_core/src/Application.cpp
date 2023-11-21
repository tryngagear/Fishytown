#include "Application.h"
#include "SDL2/SDL.h"

using namespace core;


Application::Application()
{
	exitCode = 0;
	state = ApplicationState::Standby;
}

Application::~Application()
{
}

bool Application::InitSDL(u32 flags)
{
	// Initialize SDL
	if (SDL_Init(flags) < 0)
	{
		auto error = SDL_GetError();
		//TODO: Log error
		return false;
	}

	return true;
}

void Application::QuitSDL()
{
	SDL_Quit();
}


