#include "../include/Board.h"
using namespace Chess;

void Board::make(Move move) {
	if (move.from > 63 || move.to > 63) return;
	Piece p = pieces[move.from];

	// Move and Capture
	pieces[move.to] = p;
	pieces[move.from] = Empty;

	// Promotion
	if (move.promote) {
		pieces[move.to] = piece(move.promote, color(p));
	}

	// En Passant
	state.passant = Nowhere;
	if (type(p) == Pawn) {
		if (move.to / 8 == 2) {
			pieces[move.to + 8] = Empty;
		} else if (move.to / 8 == 5) {
			pieces[move.to - 8] = Empty;
		} else if (move.to - move.from == 16) {
			state.passant = move.from + 8;
		} else if (move.from - move.to == 16) {
			state.passant = move.from - 8;
		}
	}

	// Castling
	if (type(p) == King) {
		if (move.from == 4) {
			state.castle &= ~BlackKing;
			state.castle &= ~BlackQueen;
			if (move.to == 6) {
				pieces[5] = pieces[7];
				pieces[7] = Empty;
			} else if (move.to == 2) {
				pieces[3] = pieces[0];
				pieces[0] = Empty;
			}
		} else if (move.from == 60) {
			state.castle &= ~WhiteKing;
			state.castle &= ~WhiteQueen;
			if (move.to == 62) {
				pieces[61] = pieces[63];
				pieces[63] = Empty;
			} else if (move.to == 58) {
				pieces[59] = pieces[56];
				pieces[56] = Empty;
			}
		}
	}
	if (move.from == 0 || move.to == 0) {
		state.castle &= ~BlackQueen;
	}
	if (move.from == 7 || move.to == 7) {
		state.castle &= ~BlackKing;
	}
	if (move.from == 56 || move.to == 56) {
		state.castle &= ~WhiteQueen;
	}
	if (move.from == 63 || move.to == 63) {
		state.castle &= ~WhiteKing;
	}

	// Next turn
	if (turn == White) {
		turn = Black;
	} else {
		turn = White;
	}
}

void Board::undo() {}

void Board::reset() {
	for (uint8_t i = 0; i < 64; i++) {
		pieces[i] = Empty;
	}
	state = State{};
	turn = White;
	last = Move{};
}
