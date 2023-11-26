#include "window.h"

HWND core::window_gethandle(SDL_Window* window)
    {
        SDL_SysWMinfo info;
        SDL_VERSION(&info.version);
        SDL_GetWindowWMInfo(window, &info);
        return info.info.win.window;
    }

