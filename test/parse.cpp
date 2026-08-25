#include "../lib/include/Parse.h"

#include "lib.h"

using namespace Chess::Parse;

it(parses_squares) {
	eq(square("a8"), 0);
	eq(square("h1"), 63);
}