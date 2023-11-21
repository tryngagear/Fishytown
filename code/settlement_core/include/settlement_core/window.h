#ifndef CORE_WINDOW_H
#define CORE_WINDOW_H

#include "SDL2/SDL.h"
#include "SDL2/SDL_syswm.h"

#include "types.h"


namespace core
{
	/*
	* Base Window struct with handle
	* Size: 4 bytes
	*/
	struct Window {
		SDL_Window* window;
	};

	/*
	* Canvas struct
	* Holds a frame buffer
	*/
	struct Canvas {
		s32 width, height;
		//FRAMEBUFFER HERE
	};

	struct WindowDimensions {
		s32 width, height;
		s32 posX, posY;
	};


	// Window functions
	bool window_isvalid(Window& window);

	Window window_create(cstring title, s32 width, s32 height, SDL_WindowFlags flags);
	void window_destroy(Window& window);

	HWND window_gethandle(Window& window);

	WindowDimensions window_getdimensions(Window& window);

	cstring window_gettitle(Window& window);
	void window_settitle(Window& window, cstring title);
}

#endif // CORE_WINDOW_H