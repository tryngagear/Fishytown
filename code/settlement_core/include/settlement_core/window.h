#ifndef CORE_WINDOW_H
#define CORE_WINDOW_H

#include "SDL2/SDL.h"
#include "SDL2/SDL_syswm.h"

#include "types.h"

namespace settlement
{
	namespace core
	{
		/*
		* Base Window struct with handle
		* Size: 24 bytes
		*/
		struct Window {
			SDL_Window* window;
			HWND handle;
			s32 width, height;
			u32 x, y;
		};

		/*
		* Canvas struct
		* Holds a frame buffer
		*/
		struct Canvas {
			s32 width, height;
			//FRAMEBUFFER HERE
		};


		// Window functions
		bool window_isvalid(Window& window);

		Window window_create(cstring title, s32 width, s32 height, SDL_WindowFlags flags);
		void window_destroy(Window& window);
	}
}

#endif // CORE_WINDOW_H