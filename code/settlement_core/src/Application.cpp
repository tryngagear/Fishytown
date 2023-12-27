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

	return true;
}

bool Application::InitOpenGL()
{
	if (SDL_GL_SetSwapInterval(1) < 0)
	{
		auto error = SDL_GetError();
		//TODO: Log error
		return false;
	}
	glMatrixMode(GL_PROJECTION); //TODO: Render Config
	glLoadIdentity();
	if (glGetError() != GL_NO_ERROR)
	{
		//TODO: Log error
		return false;
	}
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	if (glGetError() != GL_NO_ERROR)
	{
		//TODO:: Log error
		return false;
	}

	//Initialize clear color
	glClearColor(0.f, 0.f, 0.f, 1.f);
	if (glGetError() != GL_NO_ERROR)
	{
		//TODO: Log error
		return false;
	}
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

	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, config.glMajorVersion);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, config.glMinorVersion);

	return true;
}





