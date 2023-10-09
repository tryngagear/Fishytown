#ifndef APPLICATION_H
#define APPLICATION_H

#include <memory>
#include <vector>

#include "SDL.h"

#include "common.h"
#include "Window.h"
#include "Timer.h"
#include "SubsystemManager.h"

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
			std::unique_ptr<Window> window;
			std::unique_ptr<Timer> timer;
			std::unique_ptr<SubsystemManager> subsystemManager;

		public:
			Application();
			~Application();

			bool Initialize(ApplicationConfig& config);
			void Run();
			void HandleEvents(Time time);
			void Terminate();

			s32 GetExitCode() const { return exitCode; }

			//Don't pass ownership of the window, return a reference
			Window& GetWindow() const { return *window; }
		};
	}
}

#endif // APPLICATION_H

