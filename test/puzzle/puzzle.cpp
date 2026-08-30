#include "../../lib/include/Puzzle.h"

#include "../../lib/include/Board.h"
#include "../../lib/include/Parse.h"
#include "../../lib/include/Print.h"
#include "../lib.h"
using namespace Chess;

it(starts_with_being_correct) {
	Board b;
	Puzzle p(&b, "", {});
	eq(p.state, Puzzle::Correct);
}

it(sets_up_the_board) {
	Board b;
	Puzzle p(&b, "r3k2r/R w", {});
	eq(Print::board(b).substr(0, 9), "r3k2r/R7/");
}