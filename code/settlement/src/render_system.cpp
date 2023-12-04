#include "settlement/ecs/render.h"
#include "settlement_core/window.h"
#include "settlement_core/logger.h"
#include "SDL2/SDL.h"

using namespace settlement;

static bool bgfxInitialize(u32 width, u32 height, bgfx::RendererType::Enum backendType, SDL_Window* window)
{
    core::WindowHandle handle = core::window_gethandle(window);
    if(!handle) {
        core::LogError("Failed to get window handle");
        return false;
    }

    bgfx::PlatformData pd;
    pd.ndt = nullptr;
    pd.context = nullptr;
    pd.backBuffer = nullptr;
    pd.nwh = handle;

    bgfx::Init init;
    init.type = backendType;
    init.platformData = pd;
    init.resolution.width = width;
    init.resolution.height = height;

    bgfx::init(init);
    return true;
}


