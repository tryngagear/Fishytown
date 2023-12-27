#ifndef SETTLEMENT_COMPONENTS_RENDERING_H
#define SETTLEMENT_COMPONENTS_RENDERING_H

#include "headers/rendering.h"

#define MAX_SHADERS 255

namespace settlement
{
	namespace components
	{
		/*
		* Renderer component
		* Singleton component that holds all the data needed for rendering
		*/
		struct Renderer
		{
			//render globals
			settlement::math::Mat4x4 projectionMatrix;
			settlement::math::Mat4x4 viewMatrix;
		};

		/*
		*bunch of fucking tags
		*/
		struct WindowRef{};
		struct Renderable{};
		struct MainCamera{};
		struct DrawTarget{};
		/*
		* DrawObject component
		* Holds the data needed for rendering
		* An entity can have multiple of these
		*/
		struct DrawObject
		{

		};
		void RegisterRenderingComponents(flecs::world& world);

		flecs::entity CreateRenderEntity(flecs::world& world, cstring entityName, flecs::entity& windowEntity);
		flecs::entity CreateDrawObjectEntity(flecs::world& world, cstring entityName, flecs::entity& material, flecs::entity& parent);
	}
}


#endif // SETTLEMENT_COMPONENTS_RENDERING_H