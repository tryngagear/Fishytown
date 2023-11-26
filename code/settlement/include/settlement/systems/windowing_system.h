#ifndef SETTLEMENT_SYSTEMS_WINDOW_H
#define SETTLEMENT_SYSTEMS_WINDOW_H

#include "flecs.h"

#include "components/window_component.h"

namespace settlement
{
	namespace systems
	{
		
		void WindowOnAddSystem(flecs::entity e, const components::WindowSettings& settings, components::Window& window);

		/*
		* Window system
		* Handles all window events
		*/
		void WindowSystem(flecs::entity e, components::Window& window);

		/*
		* Adds window systems to world
		*/
		void RegisterWindowSystems(flecs::world& world);

		/*
		* Adds window events to world
		*/
		void RegisterWindowEvents(flecs::world& world);
	}
}

#endif // SETTLEMENT_SYSTEMS_WINDOW_H