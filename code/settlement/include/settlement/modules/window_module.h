#ifndef SETTLEMENT_MODULES_WINDOW_H
#define SETTLEMENT_MODULES_WINDOW_H

#include "common.h"
#include "flecs.h"

namespace settlement
{
	namespace modules
	{
		/*
		* Core Module
		* Module imports all core stuff. Ex: Window, Renderer, etc.
		*/
		struct WindowModule
		{
			WindowModule(flecs::world& world);
		};
	}
}


#endif //SETTLEMENT_MODULES_WINDOW_H
