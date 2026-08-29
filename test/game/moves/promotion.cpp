#include "../../../lib/include/Board.h"
#include "../../../lib/include/Game.h"
#include "../../../lib/include/Parse.h"
#include "../../../lib/include/Print.h"
#include "../../lib.h"
using namespace Chess;

it(lists_white_pawn_move_with_promotion) {
	Board b = Board::atPosition("8/1P");
	Game g(&b);
	eq(Print::moves(g.moves(Parse::square("b7"))), "b7b8q b7b8r b7b8n b7b8b");
}

it(lists_black_pawn_moves_with_promotion) {
	Board b = Board::atPosition("8//////1p/");
	Game g(&b);
	eq(Print::moves(g.moves(Parse::square("b2"))), "b2b1q b2b1r b2b1n b2b1b");
}

it(lists_white_pawn_captures_with_promition) {
	Board b = Board::atPosition("ppp/1P");
	Game g(&b);
	eq(Print::moves(g.moves(Parse::square("b7"))),
		 "b7a8q b7a8r b7a8n b7a8b b7c8q b7c8r b7c8n b7c8b");
}

it(lists_black_pawn_captures_with_promition) {
	Board b = Board::atPosition("//////1p/PPP");
	Game g(&b);
	eq(Print::moves(g.moves(Parse::square("b2"))),
		 "b2a1q b2a1r b2a1n b2a1b b2c1q b2c1r b2c1n b2c1b");
}