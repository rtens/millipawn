#include "../../../lib/include/Board.h"
#include "../../../lib/include/Game.h"
#include "../../../lib/include/Parse.h"
#include "../../../lib/include/Print.h"
#include "../../lib.h"
using namespace Chess;

it(lists_moves_for_a_free_bishop) {
	Board b = Board::atPosition("///3B");
	Game g(&b);
	eq(Print::moves(g.moves(Parse::square("d5"))),
		 "d5c6 d5b7 d5a8 "
		 "d5e6 d5f7 d5g8 "
		 "d5c4 d5b3 d5a2 "
		 "d5e4 d5f3 d5g2 d5h1");
}

it(lists_moves_for_a_blocked_bishop) {
	Board b = Board::atPosition("P//4P/3B//1P3P//");
	Game g(&b);
	eq(Print::moves(g.moves(Parse::square("d5"))), "d5c6 d5b7 d5c4 d5e4");
}

it(lists_moves_with_captures_for_a_bishop) {
	Board b = Board::atPosition("p//4p/3B//1p3p//");
	Game g(&b);
	eq(Print::moves(g.moves(Parse::square("d5"))),
		 "d5c6 d5b7 d5a8 d5e6 d5c4 d5b3 d5e4 d5f3");
}
