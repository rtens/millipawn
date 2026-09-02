#include "../../lib/include/Chess/Parse.h"
#include "../lib.h"

using namespace Chess;

it(parses_mutliple_moves) {
	auto parsed = Parse::moves("a1e4 f3b7 c7c8q");
	eq(parsed[0].from, 56);
	eq(parsed[0].to, 36);
	eq(parsed[1].to, 9);
	eq(parsed[2].to, 2);
	eq(parsed[2].promote, Queen);
}