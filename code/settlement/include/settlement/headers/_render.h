#ifndef SETTLEMENT_HEADERS_RENDER_H
#define SETTLEMENT_HEADERS_RENDER_H

#include <vector>
#include "flecs.h"

#include "event.h"
#include "common.h"
#include "math_common.h"
#include "geometry_common.h"

#include "ecs/phases.h"
#include "ecs/material.h"
#include "ecs/mesh.h"
#include "ecs/camera.h"
#include "ecs/window.h"


#define RENDER_BACKEND_VULKAN

#if defined(RENDER_BACKEND_BGFX)
#include "rendering/settlement_bgfx.h"
#elif defined(RENDER_BACKEND_OPENGL)
#include "rendering/settlement_ogl.h"
#endif

#endif // !SETTLEMENT_HEADERS_RENDER_H
