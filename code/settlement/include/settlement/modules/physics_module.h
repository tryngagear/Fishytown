#ifndef SETTLEMENT_MODULES_PHYSICS_H
#define SETTLEMENT_MODULES_PHYSICS_H

#include "ecs/physics.h"

namespace settlement
{
	namespace modules
	{
		/*
		* Physics module
		*/
		struct PhysicsModule {
			PhysicsModule(flecs::world& world);
		protected:
			void RegisterComponents(flecs::world& world);
			void RegisterSystems(flecs::world& world);
			void RegisterEvents(flecs::world& world);
		};
	}
}

#endif // !SETTLEMENT_MODULES_PHYSICS_H
