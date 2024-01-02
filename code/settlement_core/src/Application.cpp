#include "Application.h"
#include "SDL2/SDL.h"
#include "GL/glew.h"
#include "settlement_core/logger.h"

using namespace core;

bool Application::InitSDL(u32 flags)
{
	// Initialize SDL
	if (SDL_Init(flags) < 0)
	{
		auto error = SDL_GetError();
		core::LogError("SDL_Init failed: %s", error);
		return false;
	}

	//TODO: add ifdef for debug
	SDL_LogSetAllPriority(SDL_LOG_PRIORITY_DEBUG);

	return true;
}

bool Application::InitOpenGL()
{
	// Initialize OpenGL
	return true;
}

void Application::QuitSDL()
{
	SDL_Quit();
}

Application::Application()
{
	exitCode = 0;
	state = ApplicationState::Standby;
}

Application::~Application()
{
}

bool Application::Initialize(ApplicationConfig config)
{
	this->config = config;

	return true;
}





