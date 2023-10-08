#ifndef APPLICATION_H
#define APPLICATION_H

#include <memory>
#include <vector>

#include "SDL.h"

#include "settlement/common.h"
#include "settlement/task/ITask.h"
#include "settlement/task/TaskManager.h"
#include "settlement/task/RenderTask.h"
#include "settlement/task/GameplayTask.h"

#include "Window.h"
#include "Timer.h"

namespace Settlement
{
	namespace Engine
	{
		enum class ApplicationState
		{
			Standby,
			Running,
			Terminated
		};

		struct ApplicationConfig
		{
			const char* title;
			s32 width;
			s32 height;
		};

		class Application
		{
			ApplicationState state;
			s32 exitCode;

			bool requestedExit = false;

			//Member objects
			std::unique_ptr<Engine::Window> window;
			std::unique_ptr<Engine::Timer> timer;
			std::unique_ptr<Task::TaskManager> taskManager;

			void CreateDefaultTasks();
		public:
			Application();
			~Application();

			bool Initialize(ApplicationConfig& config);
			void Run();
			void HandleEvents(Time time);
			void Terminate();

			s32 GetExitCode() const { return exitCode; }

			//Don't pass ownership of the window, return a reference
			Engine::Window& GetWindow() const { return *window; }
		};
	}
}

#endif // APPLICATION_H

