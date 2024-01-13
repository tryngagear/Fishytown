#ifndef SETTLEMENT_RENDER_OGL_H
#define SETTLEMENT_RENDER_OGL_H

#include <GL/glew.h>
#include <settlement_core/window.h>
#include "headers/_shader.h"

#include "common.h"
#include "math_common.h"

#include "ecs/window.h"
#include "ecs/material.h"
#include "ecs/mesh.h"

static bool oglInitialized(u32 width, u32 height, SDL_Window* window);
void oglMaterialInit(settlement::components::Material& m);
void oglMeshInit(settlement::components::Mesh& m);
#endif // !SETTLEMENT_RENDER_OGL_H
