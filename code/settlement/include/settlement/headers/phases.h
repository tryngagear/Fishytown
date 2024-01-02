#ifndef SETTLEMENT_PHASES_H
#define SETTLEMENT_PHASES_H

#include "flecs.h"

namespace settlement
{
	//this is the only way to get global phases without bootstrapping
	struct TransformPhase {};
	struct RenderPhase {};
	struct ScreenUpdate {};
	namespace systems
	{
		void RegisterPhaseKind(flecs::world& world);
		void RegisterPhaseSystems(flecs::world& world);
	}

	namespace modules
	{
		struct PhasesModule
		{
			PhasesModule(flecs::world& world);
		};
	}
}

#endif //SETTLEMENT_MODULES_PHASES_H