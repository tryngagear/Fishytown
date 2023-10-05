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

bool Application::Initialize(ApplicationConfig& config)
{
	if (SDL_Init(SDL_INIT_EVERYTHING) < 0)
	{
		auto error = SDL_GetError();
		return false;
	}


	//Create window
	window = std::make_unique<Core::Window>();
	window->SetTitle(config.title);
	window->SetSize(config.width, config.height);
	window->Initialize();

	//Create console if debug
#ifdef SETTLEMENT_DEBUG
	AllocConsole();
	freopen("CONOUT$", "w", stdout);
	freopen("CONOUT$", "w", stderr);
#endif

	//Create render task
	auto renderTask = std::make_shared<Task::RenderTask>();
	auto renderConfig = Task::RenderTaskConfig{};
	renderConfig.nativeHandle = window->GetNativeHandle();
	renderConfig.width = window->GetWidth();
	renderConfig.height = window->GetHeight();


	AddTask(renderConfig, renderTask);


	Logger::info("Engine initialized");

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
#ifdef SETTLEMENT_DEBUG
	FreeConsole();
#endif // SETTLEMENT_DEBUG



	//Terminate tasks
	for (const auto& task : tasks)
		task->Terminate();


	//Terminate window
	window->Destroy();

	//Terminate SDL
	SDL_Quit();

	state = ApplicationState::Terminated;
}

bool Application::AddTask(Task::ITaskConfig& config, Task::TaskPtr task)
{
	if (!task->Initialize(config))
		return false;

	tasks.push_back(task);
	return true;
}



