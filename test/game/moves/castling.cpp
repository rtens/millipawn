#include "../../../lib/include/Board.h"
#include "../../../lib/include/Game.h"
#include "../../../lib/include/Parse.h"
#include "../../../lib/include/Print.h"
#include "../../lib.h"
using namespace Chess;

it(lists_castling_white_king_side) {
	Board b = Board::atPosition("//////3PPP/3PK2R w K");
	Game g(&b);
	eq(Print::moves(g.moves(Parse::square("e1"))), "e1f1 e1g1");
}

it(lists_castling_white_queen_side) {
	Board b = Board::atPosition("//////3PPP2/R3KP w Q");
	Game g(&b);
	eq(Print::moves(g.moves(Parse::square("e1"))), "e1d1 e1c1");
}

it(lists_castling_black_king_side) {
	Board b = Board::atPosition("3pk2r/3ppp2 b k");
	Game g(&b);
	eq(Print::moves(g.moves(Parse::square("e8"))), "e8f8 e8g8");
}

it(lists_castling_black_queen_side) {
	Board b = Board::atPosition("r3kp2/3ppp2 b q");
	Game g(&b);
	eq(Print::moves(g.moves(Parse::square("e8"))), "e8d8 e8c8");
}

it(lists_castling_both_side) {
	Board b = Board::atPosition("r3k2r/3ppp/////3PPP/R3K2R w KQkq");
	Game g(&b);
	eq(Print::moves(g.moves(Parse::square("e1"))), "e1d1 e1f1 e1c1 e1g1");
	eq(Print::moves(g.moves(Parse::square("e8"))), "e8d8 e8f8 e8c8 e8g8");
}

it(does_not_list_castling_without_the_rights) {
	Board b = Board::atPosition("r3k2r/3ppp/////3PPP/R3K2R w - ");
	Game g(&b);
	eq(Print::moves(g.moves(Parse::square("e1"))), "e1d1 e1f1");
	eq(Print::moves(g.moves(Parse::square("e8"))), "e8d8 e8f8");
}

it(does_not_allow_castling_through_pieces) {
	Board b = Board::atPosition("r2bkb1r/3ppp2/8/8/8/8/3PPP2/R2BKB1R w KQkq");
	Game g(&b);
	eq(Print::moves(g.moves(Parse::square("e1"))), "");
	eq(Print::moves(g.moves(Parse::square("e8"))), "");

	b = Board::atPosition("r1b1k1br/3ppp2/8/8/8/8/3PPP2/R1B1K1BR w KQkq");
	g = Game(&b);
	eq(Print::moves(g.moves(Parse::square("e1"))), "e1d1 e1f1");
	eq(Print::moves(g.moves(Parse::square("e8"))), "e8d8 e8f8");

	b = Board::atPosition("rb2k3/3ppp2/8/8/8/8/3PPP2/RB2K3 w Qq - 0 1");
	g = Game(&b);
	eq(Print::moves(g.moves(Parse::square("e1"))), "e1d1 e1f1");
	eq(Print::moves(g.moves(Parse::square("e8"))), "e8d8 e8f8");
}

it(does_not_allow_castline_while_in_check) {
	Board b = Board::atPosition("3pk2r/4pp//1B/1b//4PP/3PK2R w Kk");
	Game g(&b);
	eq(Print::moves(g.moves(Parse::square("e1"))), "e1f1");
	b.turn = Black;
	eq(Print::moves(g.moves(Parse::square("e8"))), "e8f8");
}

it(does_not_allow_castling_through_or_into_check) {
	Board b =
			Board::atPosition("r3k2r/3ppp2/1B6/6R1/8/2n3q1/3PPP2/R3K2R w KQkq -");
	Game g(&b);
	eq(Print::moves(g.moves(Parse::square("e1"))), "e1f1");
	b.turn = Black;
	eq(Print::moves(g.moves(Parse::square("e8"))), "e8f8");
}

it(lets_pawn_check_empty_squares) {
	Board b = Board::atPosition("r3k2r/2PpppP1/8/8/8/8/2pPPPp1/R3K2R w KQkq -");
	Game g(&b);
	eq(Print::moves(g.moves(Parse::square("e1"))), "");
	b.turn = Black;
	eq(Print::moves(g.moves(Parse::square("e8"))), "");
}