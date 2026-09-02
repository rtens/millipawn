#include "../include/Puzzle.h"

#include "../include/Parse.h"
#include "../include/Print.h"
using namespace Chess;

Puzzle::Puzzle(Board* b, string p, vector<Move> s) : game(b) {
	board = b;
	position = p;
	solution = s;

	reset();
}

void Puzzle::propose(Move m) {
	if (state == Wrong) return;

	board->make(m);

	if (game.result() == Game::Checkmate) {
		step++;
		state = firstTry ? FirstTry : Solved;

	} else if (Print::move(m) != Print::move(solution[step])) {
		firstTry = false;
		state = Wrong;

	} else if (step + 1 == solution.size()) {
		step++;
		state = firstTry ? FirstTry : Solved;

	} else {
		step++;
		state = Correct;
	}
}

void Puzzle::undo() {
	board->undo();
	state = Correct;
}

void Puzzle::respond() {
	if (state != Correct) return;

	board->make(solution[step]);
	step++;
}

void Puzzle::reset() {
	step = 0;
	state = Correct;

	Parse::board(position, *board);
}

Move Puzzle::hint() {
	if (step == solution.size()) return Move{};
	return solution[step];
}