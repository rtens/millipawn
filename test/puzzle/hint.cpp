#include "../../lib/include/Chess/Board.h"
#include "../../lib/include/Chess/Parse.h"
#include "../../lib/include/Chess/Print.h"
#include "../../lib/include/Chess/Puzzle.h"
#include "../lib.h"
using namespace Chess;

it(gives_first_move_of_solution) {
	Board b;
	Parse::fen("r3k2r/R w", b);
	Puzzle p(&b, {Parse::move("a7a8")});
	eq(Print::move(p.hint()), "a7a8");
}

it(gives_next_move_of_solution) {
	Board b;
	Parse::fen("r3k2r/R w", b);
	Puzzle p(&b, {
									 Parse::move("a7a8"),
									 Parse::move("e8e7"),
									 Parse::move("a8h8"),
							 });
	p.propose(Parse::move("a7a8"));
	p.respond();
	eq(Print::move(p.hint()), "a8h8");
}

it(gives_nowhere_move_when_solved) {
	Board b;
	Parse::fen("r3k2r/R w", b);
	Puzzle p(&b, {
									 Parse::move("a7a8"),
									 Parse::move("e8e7"),
									 Parse::move("a8h8"),
							 });
	p.propose(Parse::move("a7a8"));
	p.respond();
	p.propose(Parse::move("a8h8"));
	eq(Print::move(p.hint()), "--");
}

it(does_not_found_as_first_try_when_hint_was_used) {
	Board b;
	Parse::fen("r3k2r/R w", b);
	Puzzle p(&b, {Parse::move("a7a8")});
	p.hint();
	p.propose(Parse::move("a7a8"));
	eq(p.state, Puzzle::Solved);
}