#include "../../lib/include/Chess/Board.h"
#include "../../lib/include/Chess/Parse.h"
#include "../../lib/include/Chess/Print.h"
#include "../../lib/include/Chess/Puzzle.h"
#include "../lib.h"
using namespace Chess;

it(solves_the_puzzle_on_first_try) {
	Board b;
	Parse::fen("r3k2r/R w", b);
	Puzzle p(&b, {Parse::move("a7a8")});
	p.propose(Parse::move("a7a8"));
	eq(Print::fen(b).substr(0, 8), "R3k2r/8/");
	eq(p.state, Puzzle::FirstTry);
}

it(makes_a_correct_move) {
	Board b;
	Parse::fen("r3k2r/R w", b);
	Puzzle p(&b, {
									 Parse::move("a7a8"),
									 Parse::move("e8e7"),
									 Parse::move("a8h8"),
							 });
	p.propose(Parse::move("a7a8"));
	eq(Print::fen(b).substr(0, 8), "R3k2r/8/");
	eq(p.state, Puzzle::Correct);
}

it(makes_a_wrong_move) {
	Board b;
	Parse::fen("r3k2r/R w", b);
	Puzzle p(&b, {Parse::move("a7a8")});
	p.propose(Parse::move("a7b7"));
	eq(Print::fen(b).substr(0, 10), "r3k2r/1R6/");
	eq(p.state, Puzzle::Wrong);
}

it(corrects_a_wrong_move) {
	Board b;
	Parse::fen("r3k2r/R w", b);
	Puzzle p(&b, {
									 Parse::move("a7a8"),
									 Parse::move("e8e7"),
									 Parse::move("a8h8"),
							 });
	p.propose(Parse::move("a7b7"));
	p.undo();
	p.propose(Parse::move("a7a8"));
	eq(Print::fen(b).substr(0, 8), "R3k2r/8/");
	eq(p.state, Puzzle::Correct);
}

it(solves_the_puzzle_after_a_wrong_move) {
	Board b;
	Parse::fen("r3k2r/R w", b);
	Puzzle p(&b, {Parse::move("a7a8")});
	p.propose(Parse::move("a7b7"));
	p.undo();
	p.propose(Parse::move("a7a8"));
	eq(Print::fen(b).substr(0, 8), "R3k2r/8/");
	eq(p.state, Puzzle::Solved);
}

it(ignores_moves_after_a_wrong_move) {
	Board b;
	Parse::fen("r3k2r/R w", b);
	Puzzle p(&b, {Parse::move("a7a8")});
	p.propose(Parse::move("a7b7"));
	p.propose(Parse::move("b7a7"));
	eq(Print::fen(b).substr(0, 10), "r3k2r/1R6/");
	eq(p.state, Puzzle::Wrong);
}

it(solves_the_puzzle_on_first_try_with_any_checkmate) {
	Board b;
	Parse::fen("2k/R3R/ w", b);
	Puzzle p(&b, {Parse::move("a7a8")});
	p.propose(Parse::move("e7e8"));
	eq(p.state, Puzzle::FirstTry);
}

it(solves_the_puzzle_on_second_try_with_any_checkmate) {
	Board b;
	Parse::fen("2k/R3R/ w", b);
	Puzzle p(&b, {Parse::move("a7a8")});
	p.propose(Parse::move("e7c7"));
	p.undo();
	p.propose(Parse::move("e7e8"));
	eq(p.state, Puzzle::Solved);
}