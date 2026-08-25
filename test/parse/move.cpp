#include "../../lib/include/Parse.h"
#include "../lib.h"

using namespace Chess;

it(parses_valid_move) {
	eq(Parse::move("a8h1").from, 0);
	eq(Parse::move("a8h1").to, 63);
}

it(ignore_invalid_move) {
	eq(Parse::move("n1a9").from, 69);
	eq(Parse::move("n1a9").to, 248);
}

it(parses_move_with_promotion) {
	eq(Parse::move("a8h1").promote, Nobody);
	eq(Parse::move("d7d8q").promote, Queen);
	eq(Parse::move("d7d8r").promote, Rook);
}