#include "../../lib/include/Chess/Parse.h"
#include "../lib.h"

using namespace Chess;

it(parses_valid_move) {
	eq(Parse::move("a8h1").from, 0);
	eq(Parse::move("a8h1").to, 63);
}

it(ignore_invalid_move) {
	eq(Parse::move("5").from, Nowhere);
	eq(Parse::move("b5").from, Nowhere);
	eq(Parse::move("b9").from, Nowhere);
	eq(Parse::move("b51").to, Nowhere);
	eq(Parse::move("n12a9").from, Nowhere);
	eq(Parse::move("n12a9").to, Nowhere);
	eq(Parse::move("n12a9").promote, Nobody);
}

it(parses_move_with_promotion) {
	eq(Parse::move("a8h1").promote, Nobody);
	eq(Parse::move("d7d8q").promote, Queen);
	eq(Parse::move("d7d8r").promote, Rook);
}
