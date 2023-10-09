#ifndef ISUBSYSTEM_H
#define ISUBSYSTEM_H

#include <memory>

#include "SDL.h"

#include "settlement_core/Timer.h"

namespace Settlement
{
	namespace Core
	{
		// Typedef for a shared pointer to a task
		typedef std::shared_ptr<class ISubsystem> SubsystemPtr;


		/*
		* Interface for task configuration
		*/
		struct ISubsystemConfig {};

		/*
		* Interface for all tasks
		*/
		class ISubsystem
		{
		public:
			virtual bool Initialize(ISubsystemConfig& config) = 0;
			virtual void Update(Time time) = 0;
			virtual void Terminate() = 0;

			virtual void OnEvent(SDL_Event event) = 0;
		};
	}
}

#endif // !ISUBSYSTEM_H

