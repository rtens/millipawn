#include "../include/Chess/Print.h"

#include <sstream>

#include "../include/Chess/Board.h"
using namespace Chess;

string Print::square(Square s) {
	stringstream ss;
	ss << char(s % 8 + 'a') << 8 - s / 8;
	return ss.str();
}

char Print::piece(Piece p) {
	Type t = type(p);
	char c = '?';
	if (t == Pawn) c = 'p';
	if (t == Rook) c = 'r';
	if (t == Knight) c = 'n';
	if (t == Bishop) c = 'b';
	if (t == Queen) c = 'q';
	if (t == King) c = 'k';

	if (color(p) == White) c = c - 'a' + 'A';
	return c;
}

string Print::move(Move move) {
	if (move.from == Nowhere || move.to == Nowhere) {
		return "--";
	}

	string s = square(move.from) + square(move.to);
	if (move.promote) {
		s += piece(Chess::piece(Black, move.promote));
	}
	return s;
}

string Print::moves(vector<Move> moves) {
	if (!moves.size()) return "";

	stringstream ss;

	for (Move m : moves) {
		ss << " " << move(m);
	}
	return ss.str().substr(1);
}

string Print::fen(Board& b) {
	stringstream ss;

	uint8_t empties = 0;
	for (uint8_t i = 0; i < 64; i++) {
		if (i > 0 && i % 8 == 0) {
			if (empties) {
				ss << (int)empties;
				empties = 0;
			}
			ss << "/";
		}

		uint8_t p = b.pieces[i];
		if (p == Empty) {
			empties++;

		} else {
			if (empties) {
				ss << to_string(empties);
				empties = 0;
			}

			ss << piece(p);
		}
	}

	if (empties) {
		ss << (int)empties;
	}

	if (b.turn == White) {
		ss << " w";
	} else {
		ss << " b";
	}

	ss << " ";
	if (b.state.castle == Board::NoCastling) {
		ss << "-";
	} else {
		if (b.state.castle & Board::WhiteKing) {
			ss << "K";
		}
		if (b.state.castle & Board::WhiteQueen) {
			ss << "Q";
		}
		if (b.state.castle & Board::BlackKing) {
			ss << "k";
		}
		if (b.state.castle & Board::BlackQueen) {
			ss << "q";
		}
	}

	ss << " ";

	if (b.state.passant == Nowhere) {
		ss << "-";
	} else {
		ss << square(b.state.passant);
	}

	ss << " 0 1";
	return ss.str();
}
