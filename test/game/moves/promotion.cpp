#include "../../../lib/include/Chess/Board.h"
#include "../../../lib/include/Chess/Game.h"
#include "../../../lib/include/Chess/Parse.h"
#include "../../../lib/include/Chess/Print.h"
#include "../../lib.h"
using namespace Chess;

it(lists_white_pawn_move_with_promotion) {
	Board b;
	Game g(&b);
	Parse::fen("8/1P", b);
	eq(Print::moves(g.moves(Parse::square("b7"))), "b7b8q b7b8r b7b8n b7b8b");

	auto moves = g.moves(9);

	b.make(moves[0]);
	eq(Print::fen(b).substr(0, 6), "1Q6/8/");
	Parse::fen("8/1P", b);
	b.make(moves[1]);
	eq(Print::fen(b).substr(0, 6), "1R6/8/");
	Parse::fen("8/1P", b);
	b.make(moves[2]);
	eq(Print::fen(b).substr(0, 6), "1N6/8/");
	Parse::fen("8/1P", b);
	b.make(moves[3]);
	eq(Print::fen(b).substr(0, 6), "1B6/8/");
}

it(lists_black_pawn_moves_with_promotion) {
	Board b;
	Game g(&b);
	Parse::fen("8//////1p/", b);
	eq(Print::moves(g.moves(Parse::square("b2"))), "b2b1q b2b1r b2b1n b2b1b");

	auto moves = g.moves(49);

	b.make(moves[0]);
	eq(Print::fen(b).substr(11, 6), "/8/1q6");
	Parse::fen("//////1p/8", b);
	b.make(moves[1]);
	eq(Print::fen(b).substr(11, 6), "/8/1r6");
	Parse::fen("//////1p/8", b);
	b.make(moves[2]);
	eq(Print::fen(b).substr(11, 6), "/8/1n6");
	Parse::fen("//////1p/8", b);
	b.make(moves[3]);
	eq(Print::fen(b).substr(11, 6), "/8/1b6");
}

it(lists_white_pawn_captures_with_promition) {
	Board b;
	Game g(&b);
	Parse::fen("ppp/1P", b);
	eq(Print::moves(g.moves(Parse::square("b7"))),
		 "b7a8q b7a8r b7a8n b7a8b b7c8q b7c8r b7c8n b7c8b");
}

it(lists_black_pawn_captures_with_promition) {
	Board b;
	Game g(&b);
	Parse::fen("//////1p/PPP", b);
	eq(Print::moves(g.moves(Parse::square("b2"))),
		 "b2a1q b2a1r b2a1n b2a1b b2c1q b2c1r b2c1n b2c1b");
}