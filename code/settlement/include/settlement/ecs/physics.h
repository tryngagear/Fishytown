#ifndef SETTLEMENT_ECS_PHYSICS_H
#define SETTLEMENT_ECS_PHYSICS_H

#include <flecs.h>

#include "common.h"
#include "math_common.h"

namespace settlement
{
	namespace components
	{
		struct Position { settlement::math::Vec3f position; };
		struct Rotation { settlement::math::Vec3f rotation; };
		struct Scale { settlement::math::Vec3f scale; };

		struct Velocity { settlement::math::Vec3f velocity; };
		struct Acceleration { settlement::math::Vec3f acceleration; };

		//tags
		struct PhysicsObject {};
		struct Collidable {};
	}

	namespace modules
	{
		struct PhysicsModule
		{
			PhysicsModule(flecs::world& world);
		protected:
			void RegisterComponents(flecs::world& world);
			void RegisterSystems(flecs::world& world);
			void RegisterEvents(flecs::world& world);
		}
	}

#endif // !SETTLEMENT_ECS_PHYSICS_H
