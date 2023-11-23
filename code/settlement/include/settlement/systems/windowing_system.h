#ifndef SETTLEMENT_SYSTEMS_WINDOW_H
#define SETTLEMENT_SYSTEMS_WINDOW_H

#include "flecs.h"

#include "components/core_component.h"

namespace settlement
{
	namespace systems
	{
		/*
		* Window system
		* Handles all window events
		*/
		void WindowSystem(flecs::entity e, components::Window& window);


		// Helper functions
		inline void AddWindowSystem(flecs::world& world)
		{
			world.system<components::Window>("WindowSystem")
				.each(WindowSystem);
		}

	}
}

#endif // SETTLEMENT_SYSTEMS_WINDOW_H