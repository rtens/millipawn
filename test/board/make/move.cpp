#include "../../../lib/include/Board.h"
#include "../../../lib/include/Parse.h"
#include "../../../lib/include/Print.h"
#include "../../lib.h"
using namespace Chess;

it(alternates_turns) {
	Board b;
	eq(b.turn, White);
	b.make(Move{0, 0});
	eq(b.turn, Black);
	b.make(Move{0, 0});
	eq(b.turn, White);
}

it(ignores_invalid_move) {
	Board b;
	b.make(Move{Nowhere});
	b.make(Move{0, Nowhere});
}

it(moves_freely) {
	Board b;
	Parse::board("/3r", b);
	b.make(Parse::move("d7f5"));
	eq(Print::board(b).substr(0, 10), "8/8/8/5r2/");
}

it(captures_pieces) {
	Board b;
	Parse::board("/2p/4n", b);
	b.make(Parse::move("e6c7"));
	eq(Print::board(b).substr(0, 8), "8/2n5/8/");
}