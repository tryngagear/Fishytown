#include "window.h"

using namespace settlement::core;

bool settlement::core::window_isvalid(Window& window)
{
	return window.window != nullptr;
}

Window settlement::core::window_create(cstring title, s32 width, s32 height, SDL_WindowFlags flags)
{
	auto x = SDL_WINDOWPOS_UNDEFINED;
	auto y = SDL_WINDOWPOS_UNDEFINED;

	auto window = SDL_CreateWindow(title, x, y, width, height, flags);
	if (!window) {
		//LOG SOME ERROR
	}

	SDL_SysWMinfo wmInfo;
	SDL_VERSION(&wmInfo.version);
	SDL_GetWindowWMInfo(window, &wmInfo);

	Window result{ window, wmInfo.info.win.window, width, height, x, y };
	return result;
}

void settlement::core::window_destroy(Window& window)
{
	SDL_DestroyWindow(window.window);
	window.window = nullptr;
}
