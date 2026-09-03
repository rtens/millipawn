#pragma once

#include <string>
#include <vector>
using namespace std;

#include "Board.h"
#include "Game.h"

namespace Chess {

class Puzzle {
 public:
	enum State {
		Wrong = 0,
		Correct = 1,
		Solved = 3,
		FirstTry = 7,
	};

	State state = Correct;

	Puzzle(Board* b, vector<Move> solution);

	void propose(Move m);
	void respond();
	void undo();
	Move hint();

 private:
	Board* board;
	Game game;
	vector<Move> solution;
	int step = 0;
	bool firstTry = true;
};

}	 // namespace Chess
