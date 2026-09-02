#include "../../lib/include/Chess/Board.h"
#include "../../lib/include/Chess/Parse.h"
#include "../../lib/include/Chess/Print.h"
#include "../../lib/include/Chess/Puzzle.h"
#include "../lib.h"
using namespace Chess;

it(gives_first_move_of_solution) {
	Board b;
	Puzzle p(&b, "r3k2r/R w", {Parse::move("a7a8")});
	eq(Print::move(p.hint()), "a7a8");
}

it(gives_next_move_of_solution) {
	Board b;
	Puzzle p(&b, "r3k2r/R w",
					 {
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
	Puzzle p(&b, "r3k2r/R w",
					 {
							 Parse::move("a7a8"),
							 Parse::move("e8e7"),
							 Parse::move("a8h8"),
					 });
	p.propose(Parse::move("a7a8"));
	p.respond();
	p.propose(Parse::move("a8h8"));
	eq(Print::move(p.hint()), "--");
}