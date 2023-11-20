#include <memory>

#include "SDL2/SDL.h"

#include "settlement/Game.h"

using namespace settlement;

std::unique_ptr<Game> game;

//SDL2 main
int main(int argc, char* argv[])
{
	game = std::make_unique<Game>();
}