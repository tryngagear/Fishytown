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
	if (SDL_Init(SDL_INIT_EVERYTHING) < 0)
	{
		auto error = SDL_GetError();
		return false;
	}


	//Create window
	window = std::make_unique<Core::Window>();
	window->Initialize();


	//Logger::info("Application initialized");

	state = ApplicationState::Running;
	return true;
}

void Application::Run()
{
	while(state == ApplicationState::Running)
	{
		if (requestedExit) {
			break;
		}

		HandleEvents();

		for(const auto& task : tasks)
			task->Run();
	}
}

void Application::HandleEvents()
{
	SDL_Event event;
	while (SDL_PollEvent(&event))
	{
		switch (event.type)
		{
			case SDL_QUIT:
				requestedExit = true;
				break;

			case SDL_WINDOWEVENT:
				window->OnEvent(event);
				break;
		}
	}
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



