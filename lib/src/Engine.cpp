#include "../include/Chess/Engine.h"
using namespace Chess;

#include <cstdlib>
#include <ctime>
#include <iostream>
using namespace std;

Engine::Engine(Board* board, Level level, int seed)
		: board(board), game(board), level(level) {
	srand(seed ? seed : time(0));
}

void Engine::respond() {
	auto moves = game.moves();
	if (!moves.size()) return;

	board->make(moves[rand() % moves.size()]);
}