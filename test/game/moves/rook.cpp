#include "../../../lib/include/Chess/Board.h"
#include "../../../lib/include/Chess/Game.h"
#include "../../../lib/include/Chess/Parse.h"
#include "../../../lib/include/Chess/Print.h"
#include "../../lib.h"
using namespace Chess;

it(lists_moves_for_a_free_rook) {
	Board b;
	Game g(&b);
	Parse::fen("///3R", b);
	eq(Print::moves(g.moves(Parse::square("d5"))),
		 "d5d6 d5d7 d5d8 "
		 "d5c5 d5b5 d5a5 "
		 "d5e5 d5f5 d5g5 d5h5 "
		 "d5d4 d5d3 d5d2 d5d1");
}

it(lists_moves_for_a_blocked_rook) {
	Board b;
	Game g(&b);
	Parse::fen("/3P//1P1R2P/3P", b);
	eq(Print::moves(g.moves(Parse::square("d5"))),
		 "d5d6 "
		 "d5c5 "
		 "d5e5 d5f5");
}

it(lists_moves_with_captures_for_a_rook) {
	Board b;
	Game g(&b);
	Parse::fen("/3p//1p1R2p/3p", b);
	eq(Print::moves(g.moves(Parse::square("d5"))),
		 "d5d6 d5d7 "
		 "d5c5 d5b5 "
		 "d5e5 d5f5 d5g5 "
		 "d5d4");
}
