#include "../../../lib/include/Board.h"
#include "../../../lib/include/Game.h"
#include "../../../lib/include/Parse.h"
#include "../../../lib/include/Print.h"
#include "../../lib.h"
using namespace Chess;

it(lists_pawn_start_moves) {
	Board b;
	Game g(&b);
	Parse::board("/p/////P/", b);

	eq(Print::moves(g.moves(Parse::square("a2"))), "a2a3 a2a4");
	eq(Print::moves(g.moves(Parse::square("a7"))), "a7a6 a7a5");
}

it(lists_pawn_normal_move) {
	Board b;
	Game g(&b);
	Parse::board("//p///P//", b);

	eq(Print::moves(g.moves(Parse::square("a3"))), "a3a4");
	eq(Print::moves(g.moves(Parse::square("a6"))), "a6a5");
}

it(lists_pawn_blocked_moves) {
	Board b;
	Game g(&b);
	Parse::board("////PP/P/PP", b);

	eq(Print::moves(g.moves(Parse::square("a2"))), "");
	eq(Print::moves(g.moves(Parse::square("a3"))), "");
	eq(Print::moves(g.moves(Parse::square("b2"))), "b2b3");
}

it(lists_pawn_moves_with_captures) {
	Board b;
	Game g(&b);
	Parse::board("/2ppp/3P//3p/2PPP", b);

	eq(Print::moves(g.moves(Parse::square("d6"))), "d6c7 d6e7");
	eq(Print::moves(g.moves(Parse::square("d4"))), "d4c3 d4e3");
}

it(lists_pawn_captures_on_left_edge) {
	Board b;
	Game g(&b);
	Parse::board("7p/pp/P//p6P/PP", b);
	eq(Print::moves(g.moves(Parse::square("a6"))), "a6b7");
	eq(Print::moves(g.moves(Parse::square("a4"))), "a4b3");
}

it(lists_pawn_captures_on_right_edge) {
	Board b;
	Game g(&b);
	Parse::board("/6pp/p6P//7p/6PP/P", b);
	eq(Print::moves(g.moves(Parse::square("h6"))), "h6g7");
	eq(Print::moves(g.moves(Parse::square("h4"))), "h4g3");
}

it(lists_white_pawn_move_with_promotion) {
	Board b;
	Game g(&b);
	Parse::board("8/1P", b);
	eq(Print::moves(g.moves(Parse::square("b7"))), "b7b8q b7b8r b7b8n b7b8b");

	auto moves = g.moves(9);

	b.make(moves[0]);
	eq(Print::board(b).substr(0, 6), "1Q6/8/");
	Parse::board("8/1P", b);
	b.make(moves[1]);
	eq(Print::board(b).substr(0, 6), "1R6/8/");
	Parse::board("8/1P", b);
	b.make(moves[2]);
	eq(Print::board(b).substr(0, 6), "1N6/8/");
	Parse::board("8/1P", b);
	b.make(moves[3]);
	eq(Print::board(b).substr(0, 6), "1B6/8/");
}

it(lists_black_pawn_moves_with_promotion) {
	Board b;
	Game g(&b);
	Parse::board("8//////1p/", b);
	eq(Print::moves(g.moves(Parse::square("b2"))), "b2b1q b2b1r b2b1n b2b1b");

	auto moves = g.moves(49);

	b.make(moves[0]);
	eq(Print::board(b).substr(11, 6), "/8/1q6");
	Parse::board("//////1p/8", b);
	b.make(moves[1]);
	eq(Print::board(b).substr(11, 6), "/8/1r6");
	Parse::board("//////1p/8", b);
	b.make(moves[2]);
	eq(Print::board(b).substr(11, 6), "/8/1n6");
	Parse::board("//////1p/8", b);
	b.make(moves[3]);
	eq(Print::board(b).substr(11, 6), "/8/1b6");
}

it(lists_white_pawn_captures_with_promition) {
	Board b;
	Game g(&b);
	Parse::board("ppp/1P", b);
	eq(Print::moves(g.moves(Parse::square("b7"))),
		 "b7a8q b7a8r b7a8n b7a8b b7c8q b7c8r b7c8n b7c8b");
}

it(lists_black_pawn_captures_with_promition) {
	Board b;
	Game g(&b);
	Parse::board("//////1p/PPP", b);
	eq(Print::moves(g.moves(Parse::square("b2"))),
		 "b2a1q b2a1r b2a1n b2a1b b2c1q b2c1r b2c1n b2c1b");
}