#include "../../../lib/include/Board.h"
#include "../../../lib/include/Parse.h"
#include "../../../lib/include/Print.h"
#include "../../lib.h"
using namespace Chess;

it(castles_on_black_king_side) {
	Board b = Board::atPosition("4k2r");
	b.make(Parse::move("e8g8"));
	eq(Print::position(b).substr(0, 5), "5rk1/");
}

it(castles_on_black_queen_side) {
	Board b = Board::atPosition("r3k2");
	b.make(Parse::move("e8c8"));
	eq(Print::position(b).substr(0, 5), "2kr4/");
}

it(castles_on_white_king_side) {
	Board b = Board::atPosition("///////4K2R");
	b.make(Parse::move("e1g1"));
	eq(Print::position(b).substr(13, 6), "/5RK1 ");
}

it(castles_on_white_queen_side) {
	Board b = Board::atPosition("///////R3K");
	b.make(Parse::move("e1c1"));
	eq(Print::position(b).substr(13, 6), "/2KR4 ");
}

it(does_not_castle_if_not_king) {
	Board b = Board::atPosition("4b2r");
	b.make(Parse::move("e8g8"));
	eq(Print::position(b).substr(0, 4), "6br/");
}

it(removes_castling_rights_when_black_king_moves) {
	Board b = Board::atPosition("4k/ b KQkq");
	b.make(Parse::move("e8e7"));
	eq(Print::position(b).substr(19, 4), " KQ ");
}

it(removes_castling_rights_when_white_king_moves) {
	Board b = Board::atPosition("///////4K b KQkq");
	b.make(Parse::move("e1e2"));
	eq(Print::position(b).substr(19, 4), " kq ");
}

it(removes_castling_rights_when_rook_moves) {
	Board b = Board::atPosition("r3k2r///////R3K2R w KQkq");
	eq(Print::position(b).substr(25, 6), " KQkq ");
	b.make(Parse::move("a8d8"));
	eq(Print::position(b).substr(25, 5), " KQk ");
	b.make(Parse::move("h8f8"));
	eq(Print::position(b).substr(25, 4), " KQ ");
	b.make(Parse::move("a1d1"));
	eq(Print::position(b).substr(25, 3), " K ");
	b.make(Parse::move("h1f1"));
	eq(Print::position(b).substr(25, 3), " - ");
}

it(removes_castling_rights_when_rook_is_captured) {
	Board b = Board::atPosition("r3k2r/R6R/////r6r/R3K2R w KQkq");
	eq(Print::position(b).substr(29, 6), " KQkq ");
	b.make(Parse::move("a7a8"));
	eq(Print::position(b).substr(28, 5), " KQk ");
	b.make(Parse::move("h7h8"));
	eq(Print::position(b).substr(27, 4), " KQ ");
	b.make(Parse::move("a2a1"));
	eq(Print::position(b).substr(26, 3), " K ");
	b.make(Parse::move("h2h1"));
	eq(Print::position(b).substr(25, 3), " - ");
}
