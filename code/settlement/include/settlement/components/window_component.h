#ifndef SETTLEMENT_COMPONENTS_WINDOW_H
#define SETTLEMENT_COMPONENTS_WINDOW_H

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

		/*
		* Creates a new window entity along it's associated window.
		* @param world The world to create the entity in
		* @param entityName The name of the entity
		* @param title The title of the window
		* @param width The width of the window
		* @param height The height of the window
		*/
		flecs::entity CreateWindowEntity(flecs::world& world, cstring entityName, cstring title, u32 width, u32 height);
	
		void RegisterWindowComponents(flecs::world& world);
	}

	namespace events
	{
		struct OnWindowResize : public WindowEvent
		{
            u32 width, height;

			static cstring Name() { return "OnWindowResize"; }
        };
	}
}

#endif // SETTLEMENT_COMPONENTS_WINDOW_H