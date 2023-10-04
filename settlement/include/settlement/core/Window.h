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

			int x, y;
			int width, height;
			SDL_WindowFlags flags;

			SDL_Window* window;

		public:
			Window();
			~Window();

			bool Initialize();
			void Destroy();

			void SetTitle(const char* title) { this->title = title; }
			void SetPosition(int x, int y) { this->x = x; this->y = y; }
			void SetSize(int w, int h) { width = w; height = h; }

			bool IsInitialized() const { return window != nullptr; }
			SDL_Window* GetWindow() const { return window; }
		};
	}
}

#endif // WINDOW_H