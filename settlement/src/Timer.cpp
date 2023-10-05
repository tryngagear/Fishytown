#include "settlement/core/Timer.h"

using namespace Settlement::Core;

Timer::Timer()
{
	lastTime = 0;
}

Timer::~Timer()
{
}

bool Timer::Initialize()
{
	lastTime = SDL_GetTicks64();
	return true;
}

Time Timer::Tick()
{
	f64 currentTime = SDL_GetTicks64();
	f64 deltaTime = currentTime - lastTime;

	Time time{};
	time.currentTime = currentTime;
	time.deltaTime = deltaTime;

	lastTime = currentTime;
	return time;
}




