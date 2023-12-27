#ifndef SETTLEMENT_MODULES_RENDERING_H
#define SETTLEMENT_MODULES_RENDERING_H

#include "headers/rendering.h"

namespace settlement
{
	namespace modules
	{
		/*
		* Rendering module
		* Module with all the components and systems related to rendering
		*/
		struct RenderingModule
		{
			RenderingModule(flecs::world& world);
		};
	}
}

#endif //SETTLEMENT_MODULES_RENDERING_H