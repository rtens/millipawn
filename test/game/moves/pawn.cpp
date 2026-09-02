#include "../../../lib/include/Chess/Board.h"
#include "../../../lib/include/Chess/Game.h"
#include "../../../lib/include/Chess/Parse.h"
#include "../../../lib/include/Chess/Print.h"
#include "../../lib.h"
using namespace Chess;

it(lists_pawn_start_moves) {
	Board b;
	Game g(&b);
	Parse::fen("/p/////P/", b);

	eq(Print::moves(g.moves(Parse::square("a2"))), "a2a3 a2a4");
	eq(Print::moves(g.moves(Parse::square("a7"))), "a7a6 a7a5");
}

it(lists_pawn_normal_move) {
	Board b;
	Game g(&b);
	Parse::fen("//p///P//", b);

	eq(Print::moves(g.moves(Parse::square("a3"))), "a3a4");
	eq(Print::moves(g.moves(Parse::square("a6"))), "a6a5");
}

it(lists_pawn_blocked_moves) {
	Board b;
	Game g(&b);
	Parse::fen("////PP/P/PP", b);

	eq(Print::moves(g.moves(Parse::square("a2"))), "");
	eq(Print::moves(g.moves(Parse::square("a3"))), "");
	eq(Print::moves(g.moves(Parse::square("b2"))), "b2b3");
}

it(lists_pawn_moves_with_captures) {
	Board b;
	Game g(&b);
	Parse::fen("/2ppp/3P//3p/2PPP", b);

	eq(Print::moves(g.moves(Parse::square("d6"))), "d6c7 d6e7");
	eq(Print::moves(g.moves(Parse::square("d4"))), "d4c3 d4e3");
}

it(lists_pawn_captures_on_left_edge) {
	Board b;
	Game g(&b);
	Parse::fen("7p/pp/P//p6P/PP", b);
	eq(Print::moves(g.moves(Parse::square("a6"))), "a6b7");
	eq(Print::moves(g.moves(Parse::square("a4"))), "a4b3");
}

it(lists_pawn_captures_on_right_edge) {
	Board b;
	Game g(&b);
	Parse::fen("/6pp/p6P//7p/6PP/P", b);
	eq(Print::moves(g.moves(Parse::square("h6"))), "h6g7");
	eq(Print::moves(g.moves(Parse::square("h4"))), "h4g3");
}