#ifndef SETTLEMENT_COMPONENTS_CORE_H
#define SETTLEMENT_COMPONENTS_CORE_H

#include "SDL2/SDL.h"
#include "flecs.h"

#include "settlement/common.h"

namespace settlement
{
	namespace components
	{
		/*
		* Main window component
		* Tag component for the main window
		*/
		struct MainWindow {};

		struct WindowEvent
		{
			SDL_Event event;
		};

		struct WindowSettings
		{
			cstring title;
			u32 width, height;
		};

		struct Window
		{
			SDL_Window* handle;
			bool focused;
			void* context;
		};

		void RegisterWindowComponents(flecs::world& world);

		flecs::entity CreateWindowEntity(flecs::world& world, cstring entityName, cstring title, u32 width, u32 height);
	}
}

#endif // SETTLEMENT_COMPONENTS_CORE_H