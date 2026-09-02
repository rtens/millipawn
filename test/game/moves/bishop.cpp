#include "../../../lib/include/Chess/Board.h"
#include "../../../lib/include/Chess/Game.h"
#include "../../../lib/include/Chess/Parse.h"
#include "../../../lib/include/Chess/Print.h"
#include "../../lib.h"
using namespace Chess;

it(lists_moves_for_a_free_bishop) {
	Board b;
	Game g(&b);
	Parse::fen("///3B", b);
	eq(Print::moves(g.moves(Parse::square("d5"))),
		 "d5c6 d5b7 d5a8 "
		 "d5e6 d5f7 d5g8 "
		 "d5c4 d5b3 d5a2 "
		 "d5e4 d5f3 d5g2 d5h1");
}

it(lists_moves_for_a_blocked_bishop) {
	Board b;
	Game g(&b);
	Parse::fen("P//4P/3B//1P3P//", b);
	eq(Print::moves(g.moves(Parse::square("d5"))), "d5c6 d5b7 d5c4 d5e4");
}

it(lists_moves_with_captures_for_a_bishop) {
	Board b;
	Game g(&b);
	Parse::fen("p//4p/3B//1p3p//", b);
	eq(Print::moves(g.moves(Parse::square("d5"))),
		 "d5c6 d5b7 d5a8 d5e6 d5c4 d5b3 d5e4 d5f3");
}
