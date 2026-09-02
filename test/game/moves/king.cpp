#include "../../../lib/include/Chess/Board.h"
#include "../../../lib/include/Chess/Game.h"
#include "../../../lib/include/Chess/Parse.h"
#include "../../../lib/include/Chess/Print.h"
#include "../../lib.h"
using namespace Chess;

it(lists_moves_for_a_free_king) {
	Board b;
	Game g(&b);
	Parse::fen("///3K", b);
	eq(Print::moves(g.moves(Parse::square("d5"))),
		 "d5c6 d5d6 d5e6 d5c5 d5e5 d5c4 d5d4 d5e4");
}

it(lists_moves_for_a_blocked_king) {
	Board b;
	Game g(&b);
	Parse::fen("//2PP/3KP/2PP", b);
	eq(Print::moves(g.moves(Parse::square("d5"))), "d5e6 d5c5 d5e4");
}

it(lists_moves_with_captures_for_a_king) {
	Board b;
	Game g(&b);
	Parse::fen("//2pP/3Kp/2PP", b);
	eq(Print::moves(g.moves(Parse::square("d5"))), "d5c6 d5e6 d5c5 d5e5 d5e4");
}
