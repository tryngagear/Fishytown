#ifndef SETTLEMENT_ECS_RENDER_H
#define SETTLEMENT_ECS_RENDER_H

#include "settlement/common.h"

#include "bgfx/bgfx.h"
#include "flecs.h"

#include "settlement/common.h"
#include "settlement_core/window.h"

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
            core::WindowHandle windowHandle;
            bgfx::ViewId viewId;
        };

        /*
		* Renderable component
		* Serves as a tag for the rendering system on which entities to render
		* No entity should have more than one of these
		*/
		struct Renderable{};
    }

    namespace systems
    {

    }

    flecs::entity CreateRendererEntity(flecs::world& world, cstring entityName, flecs::entity windowEntity);
}

#endif // SETTLEMENT_ECS_RENDER_H