#pragma once

#include "Board.h"
#include "Game.h"

namespace Chess {

class Engine {
 public:
	Engine(Board* board) : board(board), game(board) {}

	void respond();

 private:
	Board* board;
	Game game;
};

}	 // namespace Chess