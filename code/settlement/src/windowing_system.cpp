#include "systems/windowing_system.h"

using namespace settlement;

void settlement::systems::WindwingSystem(flecs::entity e, const components::MainWindow& mainWindow, core::Window& window)
{
	int a = 0;
}

void settlement::systems::AddWindowingSystem(flecs::world& world)
{
	world.system<components::MainWindow, core::Window>()
		.each(WindwingSystem);
}
