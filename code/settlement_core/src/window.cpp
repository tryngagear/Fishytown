#include "window.h"

using namespace core;

bool core::window_isvalid(Window& window)
{
	return window.window != nullptr;
}

Window core::window_create(cstring title, s32 width, s32 height, SDL_WindowFlags flags)
{
	auto x = SDL_WINDOWPOS_UNDEFINED;
	auto y = SDL_WINDOWPOS_UNDEFINED;

	auto window = SDL_CreateWindow(title, x, y, width, height, flags);
	if (!window) {
		//LOG SOME ERROR
	}

	Window result{ window };
	return result;
}

void core::window_destroy(Window& window)
{
	SDL_DestroyWindow(window.window);
	window.window = nullptr;
}

HWND core::window_gethandle(Window& window)
{
	SDL_SysWMinfo wmInfo;
	SDL_VERSION(&wmInfo.version);
	SDL_GetWindowWMInfo(window.window, &wmInfo);

	return wmInfo.info.win.window;
}

WindowDimensions core::window_getdimensions(Window& window)
{
	WindowDimensions result;
	SDL_GetWindowSize(window.window, &result.width, &result.height);
	SDL_GetWindowPosition(window.window, &result.posX, &result.posY);

	return result;
}

cstring core::window_gettitle(Window& window)
{
	return SDL_GetWindowTitle(window.window);
}

void core::window_settitle(Window& window, cstring title)
{
	SDL_SetWindowTitle(window.window, title);
}
