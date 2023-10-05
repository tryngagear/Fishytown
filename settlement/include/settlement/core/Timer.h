#ifndef TIMER_H
#define TIMER_H

#include "SDL2/SDL.h"

#include "settlement/common.h"

namespace Settlement
{
	namespace Core
	{
		struct Time
		{
			f32 currentTime;
			f32 deltaTime;
		};

		class Timer
		{
		public:
			Timer();
			~Timer();

			bool Initialize();
			Time Tick();
		};
	}
}

#endif // !TIMER_H
