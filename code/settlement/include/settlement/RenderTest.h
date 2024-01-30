#ifndef SETTLEMENT_RENDER_TEST_H
#define SETTLEMENT_RENDER_TEST_H

#include <map>

#include "SDL2/SDL.h"
#include "flecs.h"

#include "scene.h"

#include "settlement_core/Application.h"
#include "rendering/Vulkan/settlement_vk.h"

namespace settlement
{
	class RenderTest : public core::Application
	{
		flecs::world world;
		flecs::table windowTable;
		std::map<std::string, std::unique_ptr<Scene>> scenes;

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
		void CreateTestScene();

		virtual cstring GetApplicationName() const { return "Settlement Engine Render Test"; }
	};
}

#endif // !SETTLEMENT_RENDER_TEST_H
