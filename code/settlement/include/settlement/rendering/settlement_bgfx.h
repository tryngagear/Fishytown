#ifndef SETTLEMENT_RENDER_BGFX_H
#define SETTLEMENT_RENDER_BGFX_H

#include <bgfx/bgfx.h>
#include <settlement_core/window.h>

#include "common.h"

static bool bgfxInitialize(u32 width, u32 height, bgfx::RendererType::Enum backendType, SDL_Window* window);

#endif // !SETTLEMENT_RENDER_BGFX_H
