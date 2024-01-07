#ifndef SETTLEMENT_MODULES_RENDERING_H
#define SETTLEMENT_MODULES_RENDERING_H

#include "headers/rendering.h"

namespace settlement
{
	namespace modules
	{
		struct RenderModule
		{
			/*
			* Render Module
			*/
			RenderModule(flecs::world& world);
		protected:
			void RegisterComponents(flecs::world& world);
			void RegisterSystems(flecs::world& world);
			void RegisterEvents(flecs::world& world);
		};
	}
}

#endif //SETTLEMENT_MODULES_RENDERING_H