#include "settlement/ecs/render.h"

using namespace settlement;

flecs::entity settlement::CreateRendererEntity(flecs::world& world, cstring entityName, flecs::entity windowEntity)
{
    auto entity = world.entity(entityName)
        .add<components::Renderer>();
    entity.add<components::WindowRef>(windowEntity);
    //camera???
    return entity;
}

flecs::entity settlement::CreateRenderableEntity(flecs::world& world)
{
	auto entity = world.entity()
		.add<components::Renderable>();//perhaps consider somesort of base 'gameobject' component
	return entity;
}

flecs::entity settlement::CreateDrawObjectEntity(flecs::world& world, flecs::entity& material, flecs::entity& parent)
{
    auto entity = world.entity()
		.add<components::DrawObject>()
		.add<components::MatRef>(material)
		.add(flecs::ChildOf, parent);
	return entity;
}

void settlement::Draw(flecs::entity& e, components::DrawObject& drawObject)
{
	//draw
}

void settlement::AddMaterial(flecs::world& world, flecs::entity& e)
{
	auto renderer = world.lookup("Renderer");
	if (renderer.has<components::Renderer>())
	{
		e.add(flecs::ChildOf, renderer);
		world.event<events::OnAddMaterial>()
			.id<components::Renderer>()
			.entity(e)
			.emit();//im not sure if this actually sends the material payload but lets assume it does
	}
}