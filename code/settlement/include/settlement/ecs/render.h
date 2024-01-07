#ifndef SETTLEMENT_ECS_RENDER_H
#define SETTLEMENT_ECS_RENDER_H

#include "settlement/common.h"

#include "bgfx/bgfx.h"
#include "flecs.h"

#include "settlement/common.h"
#include "settlement_core/window.h"
#include "common.h"
#include "event.h"

namespace settlement
{
    namespace components
    {
        /*
        * Component for bgfx global state
        */
        struct BgfxSingleton {
            bgfx::RendererType::Enum rendererType;
        };

        /*
        * Component for bgfx renderer
        * A renderer should be attached to a window
        */
        struct Renderer
        {
            //bgfx::ViewId viewId;
            //global matrix store would be here
        };

        /*
		* Renderable component
		* Serves as a tag for the rendering system on which entities to render
		* No entity should have more than one of these
		*/
		struct Renderable{};
        /*
        *Tags
        * WindowRef: Relational tag for the window entity
        * Renderable: Tag for renderable entities, should only be one per entity
        * MainCamera: Tag for the main camera entity
        * DrawTarget: Relational tag for the draw target of entity
        */
        struct WindowRef {};
        struct Renderable {};
        struct MainCamera {};
        struct DrawTarget {};

        /*
        * DrawObject component
        * Contains the data for a draw object
        * an entity can have multiple draw objects
        */
        struct DrawObject
        {

        };
    }

    namespace systems
    {
        void RenderUpdateSystem(flecs::entity& e, components::Renderer& renderer);
        void RenderableUpdateSystem(flecs::entity& e, components::Renderable& renderable);
    }

    namespace events
    {
        struct OnAddMaterial : public events
        {
            static cstring Name() { return "OnAddMaterial"; }
        };
	}
    void Draw(flecs::entitiy& e, components::DrawObject& drawObject);
    void AddMaterial(flecs::entity& e, components::Material& material);
    flecs::entity CreateRendererEntity(flecs::world& world, cstring entityName, flecs::entity windowEntity);
    flecs::entity CreateRenderableEntity(flecs::world& world, cstring entityName, flecs::entity& windowEntity);
    flecs::entity CreateDrawObjectEntity(flecs::world& world, cstring entityName, flecs::entity& material, flecs::entity& parent);

}

#endif // SETTLEMENT_ECS_RENDER_H