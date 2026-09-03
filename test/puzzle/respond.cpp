#include "../../lib/include/Chess/Board.h"
#include "../../lib/include/Chess/Parse.h"
#include "../../lib/include/Chess/Print.h"
#include "../../lib/include/Chess/Puzzle.h"
#include "../lib.h"
using namespace Chess;

it(makes_the_next_move_of_the_solution) {
	Board b;
	Parse::fen("r3k2r/R w", b);
	Puzzle p(&b, {
									 Parse::move("a7a8"),
									 Parse::move("e8e7"),
									 Parse::move("a8h8"),
							 });
	p.propose(Parse::move("a7a8"));
	p.respond();
	eq(Print::fen(b).substr(0, 8), "R6r/4k3/");
	eq(p.state, Puzzle::Correct);
}

it(forwards_the_puzzle_to_the_next_step) {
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
	eq(p.state, Puzzle::FirstTry);
}

it(is_ignored_if_last_move_was_wrong) {
	Board b;
	Parse::fen("r3k2r/R w", b);
	Puzzle p(&b, {
									 Parse::move("a7a8"),
									 Parse::move("e8e7"),
									 Parse::move("a8h8"),
							 });
	p.propose(Parse::move("a7b7"));
	p.respond();
	eq(Print::fen(b).substr(0, 8), "r3k2r/1R");
	eq(p.state, Puzzle::Wrong);
}

it(does_nothing_if_puzzle_is_solved) {
	Board b;
	Parse::fen("r3k2r/R w", b);
	Puzzle p(&b, {Parse::move("a7a8")});
	p.propose(Parse::move("a7a8"));
	p.respond();
	eq(Print::fen(b).substr(0, 8), "R3k2r/8/");
	eq(p.state, Puzzle::FirstTry);
}