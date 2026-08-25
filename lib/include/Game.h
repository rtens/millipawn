#pragma once

#include <vector>
using namespace std;

#include "Board.h"

namespace Chess {

class Game {
 public:
	enum Result : uint8_t {
		Ongoing = 0,
		Stalemate = 1,
		Checkmate = 2,
	};

	Game(Board b) {}

	vector<Move> moves() { return {}; }
	vector<Move> moves(Square square) { return {}; }
	Result result() { return Ongoing; }
	Color winner() { return White; }
};

}	 // namespace Chess