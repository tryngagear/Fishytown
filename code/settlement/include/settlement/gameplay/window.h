#ifndef SETTLEMENT_GAMEPLAY_WINDOW_H
#define SETTLEMENT_GAMEPLAY_WINDOW_H

#include "SDL2/SDL.h"
#include "flecs.h"

#include "common.h"
#include "event.h"

namespace settlement
{
	namespace components
	{
		/*
		* Tag component for the main window
		*/
		struct MainWindow {};

		/*
		* Contains initial window settings
		* This component is only used during initialization
		*/
		struct WindowSettings
		{
			cstring title;
			u32 width, height;
		};

		/*
		* This component is used to store window state
		*/
		struct Window
		{
			u32 windownId;
			bool focused;
			SDL_Window* handle;
		};
	}

	namespace systems
	{
		/*
		* Window system
		* Handles all window events
		*/
		void WindowUpdateSystem(flecs::entity e, components::Window& window);

		/*
		* Window event : OnAdd
		* Ran when a window component is added
		* It creates a new SDL2 window for the entity
		*/
		void WindowOnAddSystem(flecs::entity e, const components::WindowSettings& settings, components::Window& window);

		/*
		* Window event system
		* Handles SDL2 window events
		*/
		void WindowOnEventSystem(flecs::iter& it, size_t event, components::Window& window);
	}

	namespace events
	{
		struct OnWindowResize : public WindowEvent
		{
            u32 width, height;

			static cstring Name() { return "OnWindowResize"; }
        };
	}

	/*
	* Creates a new window entity along it's associated window.
	* @param world The world to create the entity in
	* @param entityName The name of the entity
	* @param title The title of the window
	* @param width The width of the window
	* @param height The height of the window
	*/
	flecs::entity CreateWindowEntity(flecs::world& world, cstring entityName, cstring title, u32 width, u32 height);
}

#endif // SETTLEMENT_GAMEPLAY_WINDOW_H