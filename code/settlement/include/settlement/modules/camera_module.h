#ifndef SETTLEMENT_MODULES_CAMERA_H
#define SETTLEMENT_MODULES_CAMERA_H

#include "headers/_camera.h"

namespace settlement
{
	namespace modules
	{
		/*
		* Camera module
		*/
		struct CameraModule
		{
			CameraModule(flecs::world& world);
		protected:
			void RegisterComponents(flecs::world& world);
			void RegisterSystems(flecs::world& world);
			void RegisterEvents(flecs::world& world);
		};
	}
}

#endif // !SETTLEMENT_MODULES_PHYSICS_H