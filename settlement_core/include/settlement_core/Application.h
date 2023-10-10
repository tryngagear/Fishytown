#ifndef APPLICATION_H
#define APPLICATION_H

#include <memory>
#include <vector>

#include "SDL.h"

#include "common.h"
#include "Subsystem.h"
#include "Window.h"
#include "Timer.h"

namespace Settlement
{
	namespace Core
	{
		class Subsystem;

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

			std::vector<SubsystemPtr> subsystems;

		public:
			Application();
			~Application();

			bool Initialize(ApplicationConfig& config);
			void Run();
			void HandleEvents(Time time);
			void Terminate();

			template<typename T>
			SubsystemPtr CreateSubsystem(ISubsystemConfig config)
			{
				SubsystemPtr subsystem = std::make_shared<T>();
				if(!subsystem->Initialize(config))
				{
					Logger::error("Failed to initialize subsystem: {}", subsystem->GetName());
					return nullptr;
				}

				subsystems.push_back(subsystem);
				return subsystem;
			}

			s32 GetExitCode() const { return exitCode; }

			//Don't pass ownership of the window, return a reference
			Window& GetWindow() const { return *window; }
		};
	}
}

#endif // APPLICATION_H

