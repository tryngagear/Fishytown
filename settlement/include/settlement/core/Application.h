#ifndef APPLICATION_H
#define APPLICATION_H

#include <memory>
#include <vector>

#include "SDL.h"

#include "settlement/common.h"
#include "settlement/Tasks/ITask.h"
#include "settlement/tasks/RenderTask.h"

#include "Window.h"

namespace Settlement
{
	namespace Core
	{
		enum class ApplicationState
		{
			Standby,
			Running,
			Terminated
		};

		class Application
		{
			ApplicationState state;
			s32 exitCode;

			bool requestedExit = false;

			//Member objects
			std::unique_ptr<Core::Window> window;
			
			//Save all tasks in a vector smart pointer
			std::vector<Task::TaskPtr> tasks;

		public:
			Application();
			~Application();

			bool Initialize();
			void Run();
			void HandleEvents();
			void Terminate();

			bool AddTask(Task::ITaskConfig& config, Task::TaskPtr task);

			s32 GetExitCode() const { return exitCode; }

			//Don't pass ownership of the window, return a reference
			Core::Window& GetWindow() const { return *window; }
		};
	}
}

#endif // APPLICATION_H

