#include "settlement/engine/Timer.h"

using namespace Settlement::Engine;

Timer::Timer()
{
	lastTime = 0;
	deltaTime = 0;
	performanceFrequency = (f64)SDL_GetPerformanceFrequency();
}

Timer::~Timer()
{
}

bool Timer::Initialize()
{
	lastTime = SDL_GetPerformanceCounter();
	return true;
}

Time Timer::Tick()
{
	u64 currentTime = SDL_GetPerformanceCounter();
	deltaTime = ((currentTime - lastTime) * 1000) / performanceFrequency;

	Time time{};
	time.currentTime = SDL_GetTicks64();
	time.deltaTime = deltaTime;

	lastTime = currentTime;
	return time;
}




