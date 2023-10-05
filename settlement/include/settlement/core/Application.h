#ifndef APPLICATION_H
#define APPLICATION_H

#include <memory>
#include <vector>

#include "SDL.h"

#include "settlement/common.h"
#include "settlement/task/ITask.h"
#include "settlement/task/RenderTask.h"

#include "Window.h"
#include "Timer.h"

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
			std::unique_ptr<Core::Window> window;
			std::unique_ptr<Core::Timer> timer;
			
			//Save all tasks in a vector smart pointer
			std::vector<Task::TaskPtr> tasks;

			void CreateDefaultTasks();
		public:
			Application();
			~Application();

			bool Initialize(ApplicationConfig& config);
			void Run();
			void HandleEvents(Time time);
			void Terminate();

			bool AddTask(Task::ITaskConfig& config, Task::TaskPtr task);

			template<typename T>
			Task::TaskPtr GetTask()
			{
				for (const auto& task : tasks)
				{
					if (dynamic_cast<T*>(task.get()) == nullptr)
						continue;

					return task;
				}

				return nullptr;
			}

			s32 GetExitCode() const { return exitCode; }

			//Don't pass ownership of the window, return a reference
			Core::Window& GetWindow() const { return *window; }
		};
	}
}

#endif // APPLICATION_H

