#ifndef SETTLEMENT_SYTEMS_CAMERA_H
#define SETTLEMENT_SYTEMS_CAMERA_H

#include "components/camera_component.h"

namespace settlement {

	namespace systems {
		void CameraOnAddSystem(flecs::entity e);

		void CameraSystem(flecs::entity e, components::Camera& camera);

		void RegisterCameraSystems(flecs::world& world);

		void RegisterCameraEvents(flecs::world& world);

		void AddCamera(flecs::entity e);

		void CameraOnChangeSystem(flecs::entity e, components::Camera& camera);
	}
}

#endif // !SETTLEMENT_SYTEMS_CAMERA_H
