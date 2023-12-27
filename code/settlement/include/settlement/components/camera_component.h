#ifndef SETTLEMENT_COMPONENT_CAMERA_H
#define SETTLEMENT_COMPONENT_CAMERA_H

#include "headers/camera.h"

namespace settlement
{
	namespace components {
		struct Camera
		{
			float fov;
			float aspect;
			float camNear;
			float camFar;
			float yaw;
			float pitch;
			float zoom;
			//transform is added as a component

			settlement::math::Vec3f LookAt;
			settlement::math::Vec3f Up;
			settlement::math::Vec3f Right;
		};
		settlement::math::Mat4x4 CameraGetViewMatrix(const Position& p, const Camera& camera);

		void RegisterCameraComponents(flecs::world& world);

		flecs::entity CreateCameraEntity(flecs::world& world, math::Vec3f position = VEC3F_ZERO, float fov = 75, float aspect = 1.8, float near = 1, float far = 10);
	}
}

#endif // !SETTLEMENT_COMPONENT_CAMERA_H
