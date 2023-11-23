#ifndef SETTLEMENT_WORLD_H
#define SETTLEMENT_WORLD_H

#include "flecs.h"

namespace settlement
{
	/*
	* World class
	* Wrapper for Flecs' world with some extra functionality
	*/
	class World
	{
		flecs::world _ecs;

	public:

		flecs::world& GetECS() { return _ecs; }
	};
}

#endif // SETTLEMENT_WORLD_H


