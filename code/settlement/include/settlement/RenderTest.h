#ifndef SETTLEMENT_RENDER_TEST_H
#define SETTLEMENT_RENDER_TEST_H

#include "SDL2/SDL.h"
#include "flecs.h"

#include "settlement_core/Application.h"
#include "rendering/Vulkan/settlement_vk.h"

namespace settlement
{
	class RenderTest : public core::Application
	{
		flecs::world world;
		flecs::table windowTable;
		vulkan_renderer renderer;

	protected:

		bool InitializeSimulation();
		void TerminateSimulation();

		virtual void PoolEvents();

		void HandleWindowEvent(SDL_Event& event);

	public:
		RenderTest();
		virtual ~RenderTest();

		virtual bool Initialize(core::ApplicationConfig config);
		virtual void Update();
		virtual void Shutdown();

		virtual cstring GetApplicationName() const { return "Settlement Engine Render Test"; }
	};
}

#endif // !SETTLEMENT_RENDER_TEST_H
