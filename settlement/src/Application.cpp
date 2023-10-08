#include "settlement/engine/Application.h"

using namespace Settlement::Engine;

void Application::CreateDefaultTasks()
{
	//Create render task
	auto renderConfig = Task::RenderTaskConfig{};
	renderConfig.nativeHandle = window->GetNativeHandle();
	renderConfig.width = window->GetWidth();
	renderConfig.height = window->GetHeight();
	renderConfig.rendererBackend = bgfx::RendererType::Direct3D11;

	auto renderTask = taskManager->CreateTask<Task::RenderTask>(renderConfig);
	if(!renderTask)
		Logger::critical("Failed to create render task");

	//Assign render task to window
	window->SetRenderTask(renderTask);


	//Create gameplay task
	auto gameplayConfig = Task::GameplayTaskConfig{};

	auto gameplayTask = taskManager->CreateTask<Task::GameplayTask>(gameplayConfig);
	if (!gameplayTask)
			Logger::critical("Failed to create gameplay task");
}

Application::Application()
{
	state = ApplicationState::Standby;
	exitCode = 0;

	//Objects should be created but initialized later
	window = std::make_unique<Engine::Window>();
	timer = std::make_unique<Engine::Timer>();
	taskManager = std::make_unique<Task::TaskManager>();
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

	//Initialize window
	window->SetTitle(config.title);
	window->SetSize(config.width, config.height);
	window->Initialize();

	//Create console if debug
#if SETTLEMENT_DEBUG
	AllocConsole();
	freopen("CONOUT$", "w", stdout);
	freopen("CONOUT$", "w", stderr);
#endif

	//Initialize timer
	if (!timer->Initialize()) {
		Logger::critical("Failed to initialize timer");
		return false;
	}

	//Create default tasks
	CreateDefaultTasks();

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

		auto time = timer->Tick();

		HandleEvents(time);
		taskManager->Update(time);
	}
}

void Application::HandleEvents(Time time)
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
#if SETTLEMENT_DEBUG
	FreeConsole();
#endif // SETTLEMENT_DEBUG

	taskManager->Terminate();

	//Terminate window
	window->Destroy();

	//Terminate SDL
	SDL_Quit();

	state = ApplicationState::Terminated;
}


