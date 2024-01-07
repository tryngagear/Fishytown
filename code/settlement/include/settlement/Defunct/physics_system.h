#ifndef SETTLEMENT_SYSTEMS_PHYSICS_H
#define SETTLEMENT_SYSTEMS_PHYSICS_H

#include "flecs.h"

#include "components/physics_component.h"

namespace settlement
{
	namespace systems
	{
		void RegisterPhysicsSystem(flecs::world& world);
	}
}

#endif // !SETTLEMENT_SYSTEMS_PHYSICS_H
