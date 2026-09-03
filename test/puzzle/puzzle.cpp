#include "../../lib/include/Chess/Puzzle.h"

#include "../../lib/include/Chess/Board.h"
#include "../../lib/include/Chess/Parse.h"
#include "../../lib/include/Chess/Print.h"
#include "../lib.h"
using namespace Chess;

it(starts_with_being_correct) {
	Board b;
	Parse::fen("", b);
	Puzzle p(&b, {});
	eq(p.state, Puzzle::Correct);
}

it(sets_up_the_board) {
	Board b;
	Parse::fen("r3k2r/R w", b);
	Puzzle p(&b, {});
	eq(Print::fen(b).substr(0, 9), "r3k2r/R7/");
}