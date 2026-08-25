#pragma once

#include <string>
#include <vector>
using namespace std;

#include "Board.h"

namespace Chess {

class Puzzle {
 public:
	bool correct;
	bool solved;
	bool firstTry;

	Puzzle(Board b, string position, vector<Move> solution) {}

	void propose(Move m) {}
	void respond() {}
	void undo() {}
	void reset() {}
	Move hint() { return Move{}; }
};

}	 // namespace Chess