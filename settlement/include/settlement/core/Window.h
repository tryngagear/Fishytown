#ifndef WINDOW_H
#define WINDOW_H

#include <memory>

#include "SDL.h"

#include "settlement/common.h"

namespace Settlement
{
	namespace Core
	{
		/*
		* Window class
		* Wrapper for SDL_Window
		*/
		class Window
		{
			const char* title;

			s32 x, y;
			s32 width, height;
			SDL_WindowFlags flags;

			SDL_Window* window;

		public:
			Window();
			~Window();

			bool Initialize();
			void Destroy();

			void OnEvent(SDL_Event& event);

			void SetTitle(const char* title) { this->title = title; }
			void SetPosition(s32 x, s32 y) { this->x = x; this->y = y; }
			void SetSize(s32 w, s32 h) { width = w; height = h; }

			bool IsInitialized() const { return window != nullptr; }
			SDL_Window* GetWindow() const { return window; }
		};
	}
}

#endif // WINDOW_H