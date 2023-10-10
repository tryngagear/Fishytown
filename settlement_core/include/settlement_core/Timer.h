#ifndef TIMER_H
#define TIMER_H

#include <functional>

#include "SDL2/SDL.h"

#include "types.h"

namespace Settlement
{
	namespace Core
	{
		/*
		* Time struct
		* Used to store time information
		*/
		struct Time
		{
			u64 currentTime; //Current time in milliseconds
			f64 deltaTime; //Time since last frame in milliseconds
		};

		/*
		* Timer class
		* Manager class that handles time
		*/
		class Timer
		{
			u64 lastTime;
			f64 deltaTime;
			f64 performanceFrequency;

		public:
			Timer();
			~Timer();

			bool Initialize();
			Time Tick();

			//Number of milliseconds since SDL was initialized
			f64 GetTime() const { return SDL_GetTicks64(); }


		};

		/*
		* Clock struct
		* Used to create a clock that will call a function after a certain amount of time
		*/
		struct Clock
		{
			f64 creationTime;
			f64 targetTime;
			std::function<void(Time)> callback;
		};
	}
}

#endif // !TIMER_H
