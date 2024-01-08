#ifndef SETTLEMENT_MODULES_MATERIAL_H
#define SETTLEMENT_MODULES_MATERIAL_H

#include "ecs/material.h"

namespace settlement
{
	namespace modules
	{
		/*
		* Material module
		*/
		struct MaterialModule
		{
			MaterialModule(flecs::world& world);
		protected:
			void RegisterComponents(flecs::world& world);
			void RegisterSystems(flecs::world& world);
			void RegisterEvents(flecs::world& world);
		};
	}
}

#endif // !SETTLEMENT_MODULES_MATERIAL_H
