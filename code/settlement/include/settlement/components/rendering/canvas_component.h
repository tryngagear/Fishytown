#ifndef SETTLEMENT_COMPONENT_CANVAS_H
#define SETTLEMENT_COMPONENT_CANVAS_H

#include "flecs.h"

#include "common.h"
#include "math_common.h"

namespace settlement
{
	namespace components 
	{
		struct Canvas
		{
			cstring title;
			u32 width, height;
		};
		//tag to diffrenetiate between texture and window
		struct CanvasTarget{};

		void RegisterCanvasComponents(flecs::world& world);

		flecs::entity CreateCanvasEntity(flecs::world& world, cstring title, u32 width, u32 height);
	}
}

#endif // !SETTLEMENT_COMPONENT_CANVAS_H
