#ifndef SETTLEMENT_COMPONENTS_CORE_H
#define SETTLEMENT_COMPONENTS_CORE_H

#include "SDL2/SDL.h"
#include "settlement_core/window.h"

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

		struct Window : public core::Window
		{
			bool focused;
		};
	}
}

#endif // SETTLEMENT_COMPONENTS_CORE_H