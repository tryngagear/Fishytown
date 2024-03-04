#ifndef SETTLEMENT_ECS_WINDOW_H
#define SETTLEMENT_ECS_WINDOW_H

#include "SDL2/SDL.h"
#include "flecs.h"

#include "settlement/common.h"
#include "settlement/event.h"

namespace settlement
{
	namespace components
	{
		/*
		* Tag component for the main window
		*/
		struct MainWindow {};

		/*
		* This component is used to store window state
		*/
		struct Window
		{
			u32 windownId;
			bool focused;
			SDL_Window* handle;
			void* context;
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
	* Contains initial window settings
	* This component is only used during initialization
	*/
	struct WindowSettings
	{
		cstring title;
		u32 width, height;
		Uint32 flags;
	};

	/*
	* Creates a window entity.
	* @param world The world to create the entity in
	* @param entityName The name of the entity
	* @param title The title of the window
	* @param width The width of the window
	* @param height The height of the window
	*/
	flecs::entity CreateWindowEntity(flecs::world& world, cstring entityName, WindowSettings& settings);
	void SetMainWindow(flecs::entity& e);
}

#endif // SETTLEMENT_ECS_WINDOW_H