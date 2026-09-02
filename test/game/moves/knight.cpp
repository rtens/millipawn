#include "../../../lib/include/Chess/Board.h"
#include "../../../lib/include/Chess/Game.h"
#include "../../../lib/include/Chess/Parse.h"
#include "../../../lib/include/Chess/Print.h"
#include "../../lib.h"
using namespace Chess;

it(lists_moves_for_a_free_knight) {
	Board b;
	Game g(&b);
	Parse::fen("///3N", b);
	eq(Print::moves(g.moves(Parse::square("d5"))),
		 "d5c7 d5e7 d5b6 d5f6 d5b4 d5f4 d5c3 d5e3");
}

it(lists_moves_for_a_knight_on_the_edge) {
	Board b;
	Game g(&b);
	Parse::fen("7n/1N//1n/7N//1N/7n", b);
	eq(Print::moves(g.moves(Parse::square("h8"))), "h8f7 h8g6");
	eq(Print::moves(g.moves(Parse::square("b7"))), "b7d8 b7d6 b7a5 b7c5");
	eq(Print::moves(g.moves(Parse::square("b5"))),
		 "b5a7 b5c7 b5d6 b5d4 b5a3 b5c3");
	eq(Print::moves(g.moves(Parse::square("h4"))), "h4g6 h4f5 h4f3 h4g2");
	eq(Print::moves(g.moves(Parse::square("b2"))), "b2a4 b2c4 b2d3 b2d1");
	eq(Print::moves(g.moves(Parse::square("h1"))), "h1g3 h1f2");
}

it(lists_moves_for_a_blocked_knight) {
	Board b;
	Game g(&b);
	Parse::fen("//2P1P/1P3P/3N/1P/2P1P/", b);
	eq(Print::moves(g.moves(Parse::square("d4"))), "d4f3");
}

it(lists_moves_with_captures_for_a_knight) {
	Board b;
	Game g(&b);
	Parse::fen("//2p1P/1P3P/3N/1P3P/2P1p/", b);
	eq(Print::moves(g.moves(Parse::square("d4"))), "d4c6 d4e2");
}
