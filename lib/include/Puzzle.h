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

	Puzzle(string position, vector<Move> solution);

	void propose(Move m);
	Move next();
};

}	 // namespace Chess
