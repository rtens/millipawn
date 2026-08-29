#include "../../../lib/include/Board.h"
#include "../../../lib/include/Game.h"
#include "../../../lib/include/Parse.h"
#include "../../../lib/include/Print.h"
#include "../../lib.h"
using namespace Chess;

it(lists_moves_for_a_free_queen) {
	Board b = Board::atPosition("///3Q");
	Game g(&b);
	eq(Print::moves(g.moves(Parse::square("d5"))),
		 "d5d6 d5d7 d5d8 "
		 "d5c5 d5b5 d5a5 "
		 "d5e5 d5f5 d5g5 d5h5 "
		 "d5d4 d5d3 d5d2 d5d1 "
		 "d5c6 d5b7 d5a8 "
		 "d5e6 d5f7 d5g8 "
		 "d5c4 d5b3 d5a2 "
		 "d5e4 d5f3 d5g2 d5h1");
}

it(lists_moves_for_a_blocked_queen) {
	Board b = Board::atPosition("/3P/2P1P/1P1Q2P/3P/5P/P7/");
	Game g(&b);
	eq(Print::moves(g.moves(Parse::square("d5"))),
		 "d5d6 "
		 "d5c5 "
		 "d5e5 d5f5 "
		 "d5c4 d5b3 "
		 "d5e4");
}

it(lists_moves_with_captures_for_a_queen) {
	Board b = Board::atPosition("/3P/2P1P/1P1q2P/3P/5P/P7/");
	Game g(&b);
	eq(Print::moves(g.moves(Parse::square("d5"))),
		 "d5d6 d5d7 "
		 "d5c5 d5b5 "
		 "d5e5 d5f5 d5g5 "
		 "d5d4 "
		 "d5c6 "
		 "d5e6 "
		 "d5c4 d5b3 d5a2 "
		 "d5e4 d5f3");
}
