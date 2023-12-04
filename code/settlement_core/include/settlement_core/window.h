#ifndef CORE_WINDOW_H
#define CORE_WINDOW_H

#include "SDL2/SDL.h"
#include "SDL2/SDL_syswm.h"

namespace core
{
    typedef HWND WindowHandle;

    WindowHandle window_gethandle(SDL_Window* window);
}

#endif // CORE_WINDOW_H