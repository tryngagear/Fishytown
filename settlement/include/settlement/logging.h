#ifndef LOGGING_H
#define LOGGING_H

#include "SDL2/SDL.h"
#include "spdlog/spdlog.h"

namespace Settlement
{
	namespace Logger
	{
		template<typename... Args>
		void info(const char* fmt, Args&&... args)
		{
			spdlog::info(fmt, args...);
		}

		template<typename... Args>
		void warn(const char* fmt, Args&&... args)
		{
			spdlog::warn(fmt, args...);
		}

		template<typename... Args>
		void error(const char* fmt, Args&&... args)
		{
			spdlog::error(fmt, args...);
		}

		template<typename... Args>
		void critical(const char* fmt, Args&&... args)
		{
			spdlog::critical(fmt, args...);
		}

		/*
		* Debug functions
		*/

		template<typename... Args>
		void debug(const char* fmt, Args&&... args)
		{
			spdlog::debug(fmt, args...);
		}

		template<typename... Args>
		void settlement_assert(bool condition)
		{
			if (condition)
				return;

			SDL_assert(condition);
		}

		template<typename... Args>
		void settlement_assert(bool condition, const char* fmt, Args&&... args)
		{
			if (condition)
				return;

			spdlog::critical(fmt, args...);
			engine_assert(condition);
		}
	}
}

#endif // !LOGGING_H
