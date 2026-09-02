#include "../../lib/include/Chess/Print.h"
#include "../lib.h"

using namespace Chess;

it(prints_white_pieces) {
	eq(Print::piece(piece(White, Pawn)), 'P');
	eq(Print::piece(piece(White, Rook)), 'R');
	eq(Print::piece(piece(White, Knight)), 'N');
	eq(Print::piece(piece(White, Bishop)), 'B');
	eq(Print::piece(piece(White, Queen)), 'Q');
	eq(Print::piece(piece(White, King)), 'K');
}

it(prints_black_pieces) {
	eq(Print::piece(piece(Black, Pawn)), 'p');
	eq(Print::piece(piece(Black, Rook)), 'r');
	eq(Print::piece(piece(Black, Knight)), 'n');
	eq(Print::piece(piece(Black, Bishop)), 'b');
	eq(Print::piece(piece(Black, Queen)), 'q');
	eq(Print::piece(piece(Black, King)), 'k');
}