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

	Puzzle(Board* b, string position, vector<Move> solution);

	void propose(Move m);
	void respond();
	void undo();
	void reset();
	Move hint();

 private:
	Board* board;
	Game game;
	string position;
	vector<Move> solution;
	int step = 0;
	bool firstTry = true;
};

}	 // namespace Chess
