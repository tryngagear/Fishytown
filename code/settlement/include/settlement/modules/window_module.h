#ifndef SETTLEMENT_MODULES_WINDOW_H
#define SETTLEMENT_MODULES_WINDOW_H

#include "common.h"
#include "flecs.h"

namespace settlement
{
	namespace modules
	{
		/*
		* Window Module
		* Handles all window related components, systems and events
		*/
		struct WindowModule
		{
			WindowModule(flecs::world& world);

		protected:
			void RegisterComponents(flecs::world& world);
			void RegisterSystems(flecs::world& world);
			void RegisterEvents(flecs::world& world);
		};
	}
}


#endif //SETTLEMENT_MODULES_WINDOW_H
