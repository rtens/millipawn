#include "../../../lib/include/Board.h"
#include "../../../lib/include/Game.h"
#include "../../../lib/include/Parse.h"
#include "../../../lib/include/Print.h"
#include "../../lib.h"
using namespace Chess;

it(lists_castling_white_king_side) {
	Board b;
	Game g(&b);
	Parse::board("//////3PPP/3PK2R w K", b);
	eq(Print::moves(g.moves(Parse::square("e1"))), "e1f1 e1g1");
}

it(lists_castling_white_queen_side) {
	Board b;
	Game g(&b);
	Parse::board("//////3PPP2/R3KP w Q", b);
	eq(Print::moves(g.moves(Parse::square("e1"))), "e1d1 e1c1");
}

it(lists_castling_black_king_side) {
	Board b;
	Game g(&b);
	Parse::board("3pk2r/3ppp2 b k", b);
	eq(Print::moves(g.moves(Parse::square("e8"))), "e8f8 e8g8");
}

it(lists_castling_black_queen_side) {
	Board b;
	Game g(&b);
	Parse::board("r3kp2/3ppp2 b q", b);
	eq(Print::moves(g.moves(Parse::square("e8"))), "e8d8 e8c8");
}

it(lists_castling_both_side) {
	Board b;
	Game g(&b);
	Parse::board("r3k2r/3ppp/////3PPP/R3K2R w KQkq", b);
	eq(Print::moves(g.moves(Parse::square("e1"))), "e1d1 e1f1 e1c1 e1g1");
	eq(Print::moves(g.moves(Parse::square("e8"))), "e8d8 e8f8 e8c8 e8g8");
}

it(does_not_list_castling_without_the_rights) {
	Board b;
	Game g(&b);
	Parse::board("r3k2r/3ppp/////3PPP/R3K2R w - ", b);
	eq(Print::moves(g.moves(Parse::square("e1"))), "e1d1 e1f1");
	eq(Print::moves(g.moves(Parse::square("e8"))), "e8d8 e8f8");
}

it(does_not_allow_castling_through_pieces) {
	Board b;
	Game g(&b);
	Parse::board("r1b1kb1r/3ppp/////3PPP/R1B1KB1R w KQkq ", b);
	eq(Print::moves(g.moves(Parse::square("e1"))), "e1d1");
	eq(Print::moves(g.moves(Parse::square("e8"))), "e8d8");
}

it(does_not_allow_castline_while_in_check) {
	Board b;
	Game g(&b);
	Parse::board("3pk2r/4pp//1B/1b//4PP/3PK2R w Kk", b);
	eq(Print::moves(g.moves(Parse::square("e1"))), "e1f1");
	b.turn = Black;
	eq(Print::moves(g.moves(Parse::square("e8"))), "e8f8");
}

it(does_not_allow_castling_through_or_into_check) {
	Board b;
	Game g(&b);
	Parse::board("r3k2r/3ppp2/1B4R1/8/8/2n3q1/3PPP2/R3K2R w KQkq", b);
	eq(Print::moves(g.moves(Parse::square("e1"))), "e1f1");
	b.turn = Black;
	eq(Print::moves(g.moves(Parse::square("e8"))), "e8f8");
}