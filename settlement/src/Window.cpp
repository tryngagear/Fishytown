#include "settlement/engine/Window.h"

using namespace Settlement::Engine;

Window::Window()
{
	title = "Settlement";

	width = 800;
	height = 600;

	x = SDL_WINDOWPOS_UNDEFINED;
	y = SDL_WINDOWPOS_UNDEFINED;

	flags = SDL_WINDOW_SHOWN;

	window = nullptr;
}

Window::~Window()
{
	Destroy();
}

bool Window::Initialize()
{
	window = SDL_CreateWindow(title, x, y, width, height, flags);
	if (!window)
	{
		//ADD LOG HERE
		return false;
	}



	return true;
}

void Window::Destroy()
{
	SDL_DestroyWindow(window);
}

void Window::OnEvent(SDL_Event& event)
{

}

HWND Window::GetNativeHandle() const
{
	SDL_SysWMinfo wmInfo;
	SDL_VERSION(&wmInfo.version);
	SDL_GetWindowWMInfo(window, &wmInfo);

	return wmInfo.info.win.window;
}
