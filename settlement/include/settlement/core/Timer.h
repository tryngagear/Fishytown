#ifndef TIMER_H
#define TIMER_H

#include "SDL2/SDL.h"

#include "settlement/common.h"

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
			f64 currentTime; //Current time in milliseconds
			f64 deltaTime; //Time since last frame in milliseconds
		};

		/*
		* Timer class
		* Manager class that handles time
		*/
		class Timer
		{
			f64 lastTime;

		public:
			Timer();
			~Timer();

			bool Initialize();
			Time Tick();

			f64 GetTime() const { return lastTime; }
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
