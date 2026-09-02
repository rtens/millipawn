#include "../../lib/include/Chess/Parse.h"
#include "../lib.h"

using namespace Chess;

it(parses_valid_squares) {
	eq(Parse::square("a8"), 0);
	eq(Parse::square("d5"), 27);
	eq(Parse::square("g3"), 46);
	eq(Parse::square("h1"), 63);
}

it(ignores_invalid_squares) {
	eq(Parse::square("n1"), Nowhere);
	eq(Parse::square("a9"), Nowhere);
}
