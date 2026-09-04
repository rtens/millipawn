#pragma once

#include "Board.h"
#include "Game.h"

namespace Chess {

class Engine {
 public:
	enum Level { Random, Level1 };

	Engine(Board* board, Level level, int seed = 0);

	void respond();

 private:
	Board* board;
	Game game;
	Level level;
};

}	 // namespace Chess