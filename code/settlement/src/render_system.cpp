#include "settlement/ecs/render.h"

using namespace settlement;

void systems::RenderUpdateSystem(flecs::entity& e, components::Renderer& renderer)
{

}

void systems::RenderableUpdateSystem(flecs::entity& e, components::Renderable& renderable)
{

}

void systems::RenderOnEventSystem(flecs::iter& it, size_t i, components::Renderer& renderer)
{
	auto eventType = it.event().name();
	if (eventType == events::OnAddMaterial::Name())
	{
		oglMaterialInit(*it.event().get_mut<components::Material>());//for the time being this is statically here
	}
}

