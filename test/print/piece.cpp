#include "../../lib/include/Print.h"
#include "../lib.h"

using namespace Chess;

it(prints_white_pieces) {
	eq(Print::piece(piece(Pawn, White)), 'P');
	eq(Print::piece(piece(Rook, White)), 'R');
	eq(Print::piece(piece(Knight, White)), 'N');
	eq(Print::piece(piece(Bishop, White)), 'B');
	eq(Print::piece(piece(Queen, White)), 'Q');
	eq(Print::piece(piece(King, White)), 'K');
}

it(prints_black_pieces) {
	eq(Print::piece(piece(Pawn, Black)), 'p');
	eq(Print::piece(piece(Rook, Black)), 'r');
	eq(Print::piece(piece(Knight, Black)), 'n');
	eq(Print::piece(piece(Bishop, Black)), 'b');
	eq(Print::piece(piece(Queen, Black)), 'q');
	eq(Print::piece(piece(King, Black)), 'k');
}