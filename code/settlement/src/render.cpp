#include "settlement/ecs/render.h"

using namespace settlement;

flecs::entity settlement::CreateRendererEntity(flecs::world& world, cstring entityName, flecs::entity windowEntity)
{
    auto entity = world.entity(entityName);


    return entity;
}