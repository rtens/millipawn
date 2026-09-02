#include "../include/Chess/Board.h"
using namespace Chess;

void Board::make(Move move) {
	if (move.from > 63 || move.to > 63) return;
	last = move;

	Piece p = pieces[move.from];
	Piece captured = pieces[move.to];
	history.push_back(Event{move, p, captured, state});

	// Move and Capture
	pieces[move.to] = p;
	pieces[move.from] = Empty;

	// Promotion
	if (move.promote) {
		pieces[move.to] = piece(color(p), move.promote);
	}

	// Capture en passant
	if (type(p) == Pawn) {
		if (move.to == state.passant) {
			if (move.from > move.to) {
				pieces[move.to + 8] = Empty;
			} else {
				pieces[move.to - 8] = Empty;
			}
		}
	}

	// Reset and set en passant
	state.passant = Nowhere;
	if (type(p) == Pawn) {
		if (move.to - move.from == 16) {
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
	turn = other(turn);
}

void Board::undo() {
	if (!history.size()) return;

	Event e = history.back();
	history.pop_back();

	if (history.size()) {
		last = history.back().move;
	} else {
		last = Move{};
	}

	// Move, capture, and promotion
	pieces[e.move.from] = e.moved;
	pieces[e.move.to] = e.capture;

	// State
	state = e.state;

	// En Passant
	if (state.passant != Nowhere) {
		if (color(pieces[e.move.from]) == White) {
			pieces[state.passant + 8] = piece(Black, Pawn);
		} else {
			pieces[state.passant - 8] = piece(White, Pawn);
		}
	}

	// Castling
	if (e.move.from == 4 && e.moved == piece(Black, King)) {
		if (e.move.to == 2) {
			pieces[0] = pieces[3];
			pieces[3] = Empty;
		}
		if (e.move.to == 6) {
			pieces[7] = pieces[5];
			pieces[5] = Empty;
		}
	}
	if (e.move.from == 60 && e.moved == piece(White, King)) {
		if (e.move.to == 58) {
			pieces[56] = pieces[59];
			pieces[59] = Empty;
		}
		if (e.move.to == 62) {
			pieces[63] = pieces[61];
			pieces[61] = Empty;
		}
	}

	// Previous turn
	turn = other(turn);
}

void Board::reset() {
	for (uint8_t i = 0; i < 64; i++) {
		pieces[i] = Empty;
	}
	state = State{};
	turn = White;
	last = Move{};
	history = {};
}
