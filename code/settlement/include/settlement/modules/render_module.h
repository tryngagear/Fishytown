#ifndef SETTLEMENT_MODULES_RENDERING_H
#define SETTLEMENT_MODULES_RENDERING_H

#include "flecs.h"

#include "common.h"

namespace settlement
{
	namespace modules
	{
		/*
		* Rendering module
		* Module with all the components and systems related to rendering
		*/
		struct RenderModule
		{
			RenderModule(flecs::world& world);
		};
	}
}

#endif //SETTLEMENT_MODULES_RENDERING_H