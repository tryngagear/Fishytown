#ifndef SETTLEMENT_MODULES_MODEL_H
#define SETTLEMENT_MODULES_MODEL_H

#include "flecs.h"

#include "common.h"

namespace settlement
{
	namespace modules
	{
		struct ModelModule
		{
			ModelModule(flecs::world& world);
		protected:
			void RegisterComponents(flecs::world& world);
			void RegisterSystems(flecs::world& world);
			void RegisterEvents(flecs::world& world);
		};
	}
}

#endif // SETTLEMENT_MODULES_MODEL_H
