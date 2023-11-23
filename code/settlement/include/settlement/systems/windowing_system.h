#ifndef SETTLEMENT_SYSTEMS_WINDOW_H
#define SETTLEMENT_SYSTEMS_WINDOW_H

#include "flecs.h"

#include "settlement_core/window.h"
#include "components/core_component.h"

namespace settlement
{
	namespace systems
	{

		void WindwingSystem(flecs::entity e, const components::MainWindow& mainWindow, core::Window& window);


		// Helper functions
		void AddWindowingSystem(flecs::world& world);
	}
}

#endif // SETTLEMENT_SYSTEMS_WINDOW_H