#include "ecs/camera.h"

using namespace settlement;

void systems::CameraUpdateSystem(flecs::entity e, components::Camera& camera) 
{
	
}

/*
* void CameraOnChangeSystem(flecs::entity e, components::Camera& camera)
{
	camera.LookAt.x = cos(math::toRadians(camera.yaw)) * cos(math::toRadians(camera.pitch));
	camera.LookAt.y = sin(math::toRadians(camera.pitch));
	camera.LookAt.z = sin(math::toRadians(camera.yaw)) * cos(math::toRadians(camera.pitch));
	camera.LookAt = math::normalize(camera.LookAt);
	camera.Right = math::normalize(math::cross(camera.LookAt, math::Vec3Create(0.f, 1.0f, 0.f)));
	camera.Up = math::normalize(math::cross(camera.Right, camera.LookAt));
}
*/