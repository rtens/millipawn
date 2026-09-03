#include "../../lib/include/Chess/Board.h"
#include "../../lib/include/Chess/Parse.h"
#include "../../lib/include/Chess/Print.h"
#include "../../lib/include/Chess/Puzzle.h"
#include "../lib.h"
using namespace Chess;

it(undoes_a_wrong_move) {
	Board b;
	Parse::fen("r3k2r/R w", b);
	Puzzle p(&b, {Parse::move("a7a8")});
	p.propose(Parse::move("a7b7"));
	p.undo();
	eq(Print::fen(b).substr(0, 9), "r3k2r/R7/");
}

it(returns_to_correct_state) {
	Board b;
	Parse::fen("r3k2r/R w", b);
	Puzzle p(&b, {Parse::move("a7a8")});
	p.propose(Parse::move("a7b7"));
	p.undo();
	eq(p.state, Puzzle::Correct);
}