#include "Application.h"
#include "SDL2/SDL.h"
#include "GL/glew.h"

using namespace core;

bool Application::InitSDL(u32 flags)
{
	// Initialize SDL
	if (SDL_Init(flags) < 0)
	{
		auto error = SDL_GetError();
		//TODO: Log error
		return false;
	}

	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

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





