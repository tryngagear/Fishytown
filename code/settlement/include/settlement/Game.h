#ifndef SETTLEMENT_GAME_H
#define SETTLEMENT_GAME_H

#include "settlement_core/Application.h"

namespace settlement
{
	class Game : public core::Application
	{
	public:
		Game();
		virtual ~Game();

		virtual bool Initialize(core::ApplicationConfig& config);
		virtual void Update();
		virtual void Shutdown();

		virtual cstring GetApplicationName() const { return "Settlement Engine"; }
	};
}


#endif // SETTLEMENT_GAME_H


