#ifndef SETTLEMENT_GAME_H
#define SETTLEMENT_GAME_H

#include "SDL2/SDL.h"
#include "flecs.h"

#include "settlement_core/Application.h"

namespace settlement
{
	// Forward declarations
	namespace components
	{
		struct Window;
	}

	class Game : public core::Application
	{
		flecs::world world;
		flecs::table windowTable;

	protected:

		bool InitializeSimulation();
		void TerminateSimulation();

		virtual void PoolEvents();

		void HandleWindowEvent(SDL_Event& event);

	public:
		Game();
		virtual ~Game();

		virtual bool Initialize(core::ApplicationConfig config);
		virtual void Update();
		virtual void Shutdown();

		virtual cstring GetApplicationName() const { return "Settlement Engine"; }
	};
}


#endif // SETTLEMENT_GAME_H


