#ifndef SETTLEMENT_GAME_H
#define SETTLEMENT_GAME_H

#include "SDL2/SDL.h"
#include "flecs.h"

#include "settlement_core/Application.h"
#include "settlement_core/window.h"

namespace settlement
{
	class Game : public core::Application
	{
		flecs::world world;

	protected:
		bool InitializeSimulation();
		void TerminateSimulation();

		virtual void PoolEvents();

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


