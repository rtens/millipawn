#include "../../lib/include/Chess/Board.h"
#include "../../lib/include/Chess/Parse.h"
#include "../../lib/include/Chess/Print.h"
#include "../../lib/include/Chess/Puzzle.h"
#include "../lib.h"
using namespace Chess;

it(resets_board_to_puzzle_position) {
	Board b;
	Puzzle p(&b, "r3k2r/R w",
					 {
							 Parse::move("a7a8"),
							 Parse::move("e8e7"),
							 Parse::move("a8h8"),
					 });
	p.propose(Parse::move("a7a8"));
	p.respond();
	p.reset();
	eq(Print::fen(b).substr(0, 9), "r3k2r/R7/");
}

it(reset_state_to_correct) {
	Board b;
	Puzzle p(&b, "r3k2r/R w",
					 {
							 Parse::move("a7a8"),
							 Parse::move("e8e7"),
							 Parse::move("a8h8"),
					 });
	p.propose(Parse::move("a7b7"));
	p.reset();
	eq(p.state, Puzzle::Correct);
}

it(does_not_make_solution_count_as_first_try) {
	Board b;
	Puzzle p(&b, "r3k2r/R w", {Parse::move("a7a8")});
	p.propose(Parse::move("a7b7"));
	p.reset();
	p.propose(Parse::move("a7a8"));
	eq(p.state, Puzzle::Solved);
}