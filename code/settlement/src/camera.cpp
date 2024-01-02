#include "components/camera_component.h"
#include "systems/camera_system.h"
#include "modules/camera_module.h"

#include "modules/physics_module.h"
#include "headers/phases.h"
using namespace settlement;

void components::RegisterCameraComponents(flecs::world& world)
{
	world.component<components::Camera>();
}


void components::CameraGetViewMatrix(const components::Position& p,const components::Camera& camera, mat4 dest)
{
	vec3 eye = { p.position.x, p.position.y, p.position.z };
	math::Vec3f target = camera.LookAt - p.position;
	vec3 at = { target.x, target.y, target.z }; //add xyz returns to vec
	vec3 up = { camera.Up.x, camera.Up.y, camera.Up.z };
	glm_lookat(eye, at, up, dest);
}

void CameraOnAddSystem(flecs::entity e)
{

}

void systems::CameraSystem(flecs::entity e, components::Camera& camera)
{

}

void systems::RegisterCameraSystems(flecs::world& world)
{
	world.system<components::Camera>()
		.kind<TransformPhase>()
		.each(systems::CameraSystem);
}

void systems::RegisterCameraEvents(flecs::world& world)
{
/*world.observer<components::Camera>()
		.event(flecs::OnChange) figure out how to make events later
		.each(systems::CameraOnAddSystem);*/
}

void systems::AddCamera(flecs::entity e)
{
	e.add<components::Camera>();
}

void CameraOnChangeSystem(flecs::entity e, components::Camera& camera)
{
	camera.LookAt.x = cos(math::toRadians(camera.yaw)) * cos(math::toRadians(camera.pitch));
	camera.LookAt.y = sin(math::toRadians(camera.pitch));
	camera.LookAt.z = sin(math::toRadians(camera.yaw)) * cos(math::toRadians(camera.pitch));
	camera.LookAt = math::normalize(camera.LookAt);
	camera.Right = math::normalize(math::cross(camera.LookAt, math::Vec3Create(0.f, 1.0f, 0.f)));
	camera.Up = math::normalize(math::cross(camera.Right, camera.LookAt));
}

void components::CameraInit(components::Camera& camera) {
	camera.Right = math::normalize(math::cross(camera.LookAt, math::Vec3f{0.0f, 1.0f, 0.0f}));
	camera.Up = {0.0f, 1.0f, 0.0f};
	camera.LookAt = {0.0f, 0.0f, 1.0f};
}

flecs::entity components::CreateCameraEntity(flecs::world& world, math::Vec3f position, float fov, float aspect, float near, float far, float yaw, float pitch)
{
	flecs::entity cameraEntity = world.entity("Camera");
	cameraEntity.set<components::Position>({position});
	//cameraEntity.set<components::Rotation>({ rotation });
	cameraEntity.set<components::Camera>({fov, aspect, near, far, yaw, pitch});
	auto camera = cameraEntity.get_mut<components::Camera>();
	components::CameraInit(*camera);
	return cameraEntity;
}

modules::CameraModule::CameraModule(flecs::world& world)
{
	world.import<modules::PhasesModule>();
	world.import<modules::PhysicsModule>();
	world.import<modules::PhasesModule>();
	world.module<modules::CameraModule>();
	// Register components
	components::RegisterCameraComponents(world);
	// Register systems
	systems::RegisterCameraSystems(world);
	// Register events
	systems::RegisterCameraEvents(world);
}