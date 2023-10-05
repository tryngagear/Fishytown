#ifndef APPLICATION_H
#define APPLICATION_H

#include <memory>

#include "SDL.h"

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
			int exitCode;

			bool requestedExit = false;

			//Member objects
			std::unique_ptr<Core::Window> window;

		public:
			Application();
			~Application();

			bool Initialize();
			void Run();
			void HandleEvents();
			void Terminate();

			int GetExitCode() const { return exitCode; }

			//Don't pass ownership of the window, return a reference
			Core::Window& GetWindow() const { return *window; }
		};
	}
}

#endif // APPLICATION_H

