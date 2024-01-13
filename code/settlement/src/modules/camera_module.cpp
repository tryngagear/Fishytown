#include "modules/camera_module.h"
#include "ecs/camera.h"

using namespace settlement;

void modules::CameraModule::RegisterComponents(flecs::world& world)
{
	// Register components
	world.component<components::Camera>();
}

void modules::CameraModule::RegisterSystems(flecs::world& world)
{
	world.system<components::Camera>()
		.kind<components::TransformPhase>()
		.each(systems::CameraUpdateSystem);
}

void modules::CameraModule::RegisterEvents(flecs::world& world)
{

}

modules::CameraModule::CameraModule(flecs::world& world)
{

	world.import<PhasesModule>();
	world.module<CameraModule>();

	RegisterComponents(world);
	RegisterSystems(world);
	RegisterEvents(world);
}