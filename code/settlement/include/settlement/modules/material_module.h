#ifndef SETTLEMENT_MODULES_MATERIAL_H
#define SETTLEMENT_MODULES_MATERIAL_H

#include "systems/rendering/material_system.h"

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
/*
material other ideas:
material are entities that then have all draw objects that rely on them as a child and/or pair
then use a complex query to get all draw objects that rely on a material to batch render them with the renderer
*/

#endif // !SETTLEMENT_MODULES_MATERIAL_H
