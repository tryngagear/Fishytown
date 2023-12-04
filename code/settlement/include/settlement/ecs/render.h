#ifndef SETTLEMENT_ECS_RENDER_H
#define SETTLEMENT_ECS_RENDER_H

#include "bgfx/bgfx.h"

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
}

#endif // SETTLEMENT_ECS_RENDER_H