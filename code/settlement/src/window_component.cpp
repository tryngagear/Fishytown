#include "components/window_component.h"

using namespace settlement;

void components::RegisterWindowComponents(flecs::world& world)
{
    world.component<components::MainWindow>();
    world.component<components::Window>();
    world.component<components::WindowEvent>();
    world.component<components::WindowSettings>();
}

flecs::entity components::CreateWindowEntity(flecs::world& world, cstring entityName, cstring title, u32 width, u32 height)
{
    auto win = world.entity(entityName);
    win.set<components::WindowSettings>({ title, width, height });
    win.add<components::Window>();

    return win;
}
