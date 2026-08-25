#include "../include/Board.h"
using namespace Chess;

void Board::make(Move move) {}

void Board::undo() {}

void Board::reset() {
	for (uint8_t i = 0; i < 64; i++) {
		pieces[i] = Empty;
	}
	state = State{};
	turn = White;
	last = Move{};
}
