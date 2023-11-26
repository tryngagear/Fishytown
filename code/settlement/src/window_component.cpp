#include "components/window_component.h"

using namespace settlement;
using namespace settlement::components;

void settlement::components::RegisterWindowComponents(flecs::world& world)
{
    world.component<MainWindow>();
    world.component<Window>();
    world.component<WindowEvent>();
    world.component<WindowSettings>();
}

flecs::entity settlement::components::CreateWindowEntity(flecs::world& world, cstring entityName, cstring title, u32 width, u32 height)
{
    auto win = world.entity(entityName);
    win.set<WindowSettings>({ title, width, height });
    win.add<Window>();

    return win;
}
