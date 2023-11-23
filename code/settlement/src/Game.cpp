#include "settlement/Game.h"
#include "SDL2/SDL.h"

using namespace settlement;

Game::Game() : core::Application()
{
}

Game::~Game()
{

}

bool Game::Initialize(core::ApplicationConfig& config)
{
	// Init SDL2
	if (!InitSDL(SDL_INIT_EVERYTHING)) {
		//TODO: Log error
		return false;
	}

	return true;
}

void Game::Update()
{

}

void Game::Shutdown()
{
	QuitSDL();
}


