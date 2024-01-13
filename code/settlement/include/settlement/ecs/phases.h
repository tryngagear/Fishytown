#ifndef SETTLEMENT_ECS_PHASES_H
#define SETTLEMENT_ECS_PHASES_H

#include "flecs.h"

namespace settlement
{
	namespace components {
		struct TransformPhase {};
		struct RenderDrawPhase {};
		struct ScreenUpdatePhase {};
	}
	namespace modules { //just keeping this here for now while its bare bones
		struct PhasesModule {
			PhasesModule(flecs::world& ecs);
		protected:
			void RegisterComponents(flecs::world& world);
			void RegisterPhases(flecs::world& world);
		};
	}
}
#endif // !SETTLEMENT_ECS_PHASES_H
