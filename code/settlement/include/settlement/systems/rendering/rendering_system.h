#ifndef SETTLEMENT_SYSTEMS_RENDERING_H
#define SETTLEMENT_SYSTEMS_RENDERING_H

#include "flecs.h"

#include "components/rendering/rendering_component.h"
#include "settlement_core/configs.h"
#include "common.h"

#include "model_system.h"
#include "systems/windowing_system.h"
#ifdef OPENGL

namespace settlement
{
	namespace systems
	{
		void RendererOnAddSystem(flecs::entity e, const components::Renderer& renderer);

		void RenderingSystem(flecs::entity& e, components::Renderer& renderer);
		
		void DrawObject(flecs::iter& it);
		
		void RegisterRenderingSystems(flecs::world& world);

		void RegisterRenderingEvents(flecs::world& world);

		void AddMaterial(flecs::world& world, cstring entityName, components::MaterialData& data);

		
		
	}
}

#endif //SETTLEMENT_OPENGL
#endif //SETTLEMENT_SYSTEMS_RENDERING_H