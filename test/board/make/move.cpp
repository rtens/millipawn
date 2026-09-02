#include "../../../lib/include/Chess/Board.h"
#include "../../../lib/include/Chess/Parse.h"
#include "../../../lib/include/Chess/Print.h"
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
	Parse::fen("/3r", b);
	b.make(Parse::move("d7f5"));
	eq(Print::fen(b).substr(0, 10), "8/8/8/5r2/");
}

it(captures_pieces) {
	Board b;
	Parse::fen("/2p/4n", b);
	b.make(Parse::move("e6c7"));
	eq(Print::fen(b).substr(0, 8), "8/2n5/8/");
}