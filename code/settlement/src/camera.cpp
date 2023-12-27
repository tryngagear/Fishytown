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

settlement::math::Mat4x4 components::CameraGetViewMatrix(const components::Position& p,const components::Camera& camera)
{
	settlement::math::Mat4x4 viewMatrix;
	viewMatrix = settlement::math::lookAt(p.position, p.position + camera.LookAt, camera.Up);
	return viewMatrix;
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

flecs::entity components::CreateCameraEntity(flecs::world& world, math::Vec3f position, float fov, float aspect, float near, float far)
{
	flecs::entity cameraEntity = world.entity("Camera");
	cameraEntity.set<components::Position>({position});
	//cameraEntity.set<components::Rotation>({ rotation });
	cameraEntity.set<components::Camera>({fov, aspect, near, far});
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