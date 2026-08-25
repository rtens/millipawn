#include "../../lib/include/Parse.h"
#include "../lib.h"

using namespace Chess;

it(parses_white_pieces) {
	eq(Parse::piece('P'), piece(Pawn, White));
	eq(Parse::piece('R'), piece(Rook, White));
	eq(Parse::piece('N'), piece(Knight, White));
	eq(Parse::piece('B'), piece(Bishop, White));
	eq(Parse::piece('Q'), piece(Queen, White));
	eq(Parse::piece('K'), piece(King, White));
}

it(parses_black_pieces) {
	eq(Parse::piece('p'), piece(Pawn, Black));
	eq(Parse::piece('r'), piece(Rook, Black));
	eq(Parse::piece('n'), piece(Knight, Black));
	eq(Parse::piece('b'), piece(Bishop, Black));
	eq(Parse::piece('q'), piece(Queen, Black));
	eq(Parse::piece('k'), piece(King, Black));
}