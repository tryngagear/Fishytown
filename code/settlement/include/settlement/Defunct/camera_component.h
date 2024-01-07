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
			//transform is added as a component

			settlement::math::Vec3f LookAt;
			settlement::math::Vec3f Up;
			settlement::math::Vec3f Right;
		};

		void RegisterCameraComponents(flecs::world& world);

		void CameraGetViewMatrix(const components::Position& p, const components::Camera& camera, mat4 dest);

		flecs::entity CreateCameraEntity(flecs::world& world, math::Vec3f position = VEC3F_ZERO, float fov = 45, float aspect = 1.8, float near = 1, float far = 10, float yaw = -90.0f, float pitch = 0.0f);
		
		void CameraInit(Camera& cam);
	}
}

#endif // !SETTLEMENT_COMPONENT_CAMERA_H
