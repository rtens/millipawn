#include "../include/Chess/Engine.h"
using namespace Chess;

#include <cstdlib>
#include <ctime>
using namespace std;

void Engine::respond() {
	auto moves = game.moves();
	srand(time(0));
	board->make(moves[rand() % moves.size()]);
}