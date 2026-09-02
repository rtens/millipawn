#include "../../lib/include/Chess/Parse.h"
#include "../lib.h"

using namespace Chess;

it(parses_white_pieces) {
	eq(Parse::piece('P'), piece(White, Pawn));
	eq(Parse::piece('R'), piece(White, Rook));
	eq(Parse::piece('N'), piece(White, Knight));
	eq(Parse::piece('B'), piece(White, Bishop));
	eq(Parse::piece('Q'), piece(White, Queen));
	eq(Parse::piece('K'), piece(White, King));
}

it(parses_black_pieces) {
	eq(Parse::piece('p'), piece(Black, Pawn));
	eq(Parse::piece('r'), piece(Black, Rook));
	eq(Parse::piece('n'), piece(Black, Knight));
	eq(Parse::piece('b'), piece(Black, Bishop));
	eq(Parse::piece('q'), piece(Black, Queen));
	eq(Parse::piece('k'), piece(Black, King));
}