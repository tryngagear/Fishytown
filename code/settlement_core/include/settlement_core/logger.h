#ifndef CORE_LOGGING_H
#define CORE_LOGGING_H

#include "SDL2/SDL_log.h"

namespace core
{
	template<typename... Args>
	void LogDebug(const char* fmt, Args... args)
	{
		SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, fmt, args...);
	}

	template<typename... Args>
	void LogError(const char* fmt, Args... args)
	{
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, fmt, args...);
	}

	template<typename... Args>
	void LogWarn(const char* fmt, Args... args)
	{
		SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, fmt, args...);
	}
}

#endif // CORE_LOGGING_H