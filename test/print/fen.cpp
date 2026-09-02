#include "../../lib/include/Chess/Parse.h"
#include "../../lib/include/Chess/Print.h"
#include "../lib.h"

using namespace Chess;

it(prints_the_starting_position) {
	Board b;
	Parse::fen(StartingPosition, b);
	eq(Print::fen(b), StartingPosition);
}

it(prints_current_turn) {
	Board b;
	b.turn = White;
	eq(Print::fen(b), "8/8/8/8/8/8/8/8 w - - 0 1");
	b.turn = Black;
	eq(Print::fen(b), "8/8/8/8/8/8/8/8 b - - 0 1");
}

it(prints_castling_rights) {
	Board b;
	b.state.castle = Board::WhiteQueen | Board::BlackKing;
	eq(Print::fen(b), "8/8/8/8/8/8/8/8 w Qk - 0 1");
	b.state.castle = Board::NoCastling;
	eq(Print::fen(b), "8/8/8/8/8/8/8/8 w - - 0 1");
}

it(prints_en_passant_square) {
	Board b;
	b.state.passant = Parse::square("d3");
	eq(Print::fen(b), "8/8/8/8/8/8/8/8 w - d3 0 1");
}