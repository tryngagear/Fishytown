#include"ecs/camera.h"

using namespace settlement;

void settlement::CameraGetViewMatrix(const components::Position& p,const components::Camera& camera, mat4 dest)
{
	vec3 eye = { p.position.x, p.position.y, p.position.z };
	math::Vec3f target = camera.LookAt - p.position;
	vec3 at = { target.x, target.y, target.z }; //add xyz returns to vec
	vec3 up = { camera.Up.x, camera.Up.y, camera.Up.z };
	glm_lookat(eye, at, up, dest);
}

flecs::entity settlement::CreateCameraEntity(flecs::world& world, math::Vec3f position, float fov, float aspect, float near, float far, float yaw, float pitch)
{
	flecs::entity cameraEntity = world.entity("Camera");
	cameraEntity.set<components::Position>({position});
	//cameraEntity.set<components::Rotation>({ rotation });
	cameraEntity.set<components::Camera>({fov, aspect, near, far, yaw, pitch});
	auto camera = cameraEntity.get_mut<components::Camera>();
	//camera->Right = fuck it
	camera->Up = { 0.0f, 1.0f, 0.0f };
	camera->LookAt = { 0.0f, 0.0f, 1.0f };
	return cameraEntity;
}