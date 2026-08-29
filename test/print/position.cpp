#include "../../lib/include/Parse.h"
#include "../../lib/include/Print.h"
#include "../lib.h"

using namespace Chess;

it(prints_the_starting_position) {
	Board b = Board::atStartingPosition();
	eq(Print::position(b), StartingPosition);
}

it(prints_current_turn) {
	Board b;
	b.turn = White;
	eq(Print::position(b), "8/8/8/8/8/8/8/8 w - - 0 1");
	b.turn = Black;
	eq(Print::position(b), "8/8/8/8/8/8/8/8 b - - 0 1");
}

it(prints_castling_rights) {
	Board b;
	b.state.castle = Board::WhiteQueen | Board::BlackKing;
	eq(Print::position(b), "8/8/8/8/8/8/8/8 w Qk - 0 1");
	b.state.castle = Board::NoCastling;
	eq(Print::position(b), "8/8/8/8/8/8/8/8 w - - 0 1");
}

it(prints_en_passant_square) {
	Board b;
	b.state.passant = Parse::square("d3");
	eq(Print::position(b), "8/8/8/8/8/8/8/8 w - d3 0 1");
}