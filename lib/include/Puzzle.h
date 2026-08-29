#pragma once

#include <string>
#include <vector>
using namespace std;

#include "Board.h"

namespace Chess {

class Puzzle {
 public:
	bool correct = true;
	bool solved = false;
	bool firstTry = true;

	Puzzle(Board b, string position, vector<Move> solution);

	void propose(Move m);
	void respond();
	void undo();
	void reset();
	Move hint();
};

}	 // namespace Chess