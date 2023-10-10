#ifndef SUBSYSTEM_H
#define SUBSYSTEM_H

#include <memory>

#include "SDL.h"

#include "types.h"
#include "settlement_core/Timer.h"

namespace Settlement
{
	namespace Core
	{
		class Application;

		// Typedef for a shared pointer to a task
		typedef std::shared_ptr<class Subsystem> SubsystemPtr;


		/*
		* Interface for task configuration
		*/
		struct ISubsystemConfig {};

		/*
		* Interface for all tasks
		*/
		class Subsystem
		{
		public:
			Subsystem(ISubsystemConfig& config) {}

			virtual cstring GetName() const = 0;

			virtual bool Initialize() = 0;
			virtual void Update(Time time) = 0;
			virtual void Terminate() = 0;

			virtual void OnEvent(SDL_Event event) = 0;

			virtual void UpdateConfig(ISubsystemConfig& config) = 0;
		};
	}
}

#endif // !SUBSYSTEM_H

