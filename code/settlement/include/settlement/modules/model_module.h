#ifndef SETTLEMENT_MODULES_MODEL_H
#define SETTLEMENT_MODULES_MODEL_H

#include "flecs.h"

#include "common.h"

#include <GL/glew.h>

#include "modules/material_module.h"

namespace settlement
{
	namespace modules
	{
		struct ModelModule
		{
			ModelModule(flecs::world& world);
		};
	}
}

#endif // SETTLEMENT_MODULES_MODEL_H
