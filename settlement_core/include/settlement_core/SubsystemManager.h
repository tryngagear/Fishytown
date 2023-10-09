#ifndef SUBSYSTEM_MANAGER_H
#define SUBSYSTEM_MANAGER_H

#include "Timer.h"
#include "ISubsystem.h"

namespace Settlement
{
	namespace Core
	{
		class SubsystemManager : public ISubsystem
		{
		public:
			bool Initialize(ISubsystemConfig& config);
			void Update(Time time);
			void Terminate();

			void OnEvent(SDL_Event event);
		};
	}
}


#endif // !SUBSYSTEM_MANAGER_H
