#ifndef SETTLEMENT_MODULES_CORE_H
#define SETTLEMENT_MODULES_CORE_H

#include "common.h"
#include "flecs.h"

#include "rendering_module.h"

namespace settlement
{
	namespace modules
	{
		/*
		* Core Module
		* Module imports all core stuff. Ex: Window, Renderer, etc.
		*/
		struct CoreModule : public RenderingModule
		{
			CoreModule(flecs::world& world);
		};
	}
}


#endif //SETTLEMENT_MODULES_CORE_H
