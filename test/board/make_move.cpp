#include "../lib.h"

#include "../../lib/include/Board.h"
#include "../../lib/include/Parse.h"
#include "../../lib/include/Print.h"
using namespace Chess;

it(alternates_turns) {
	Board b;
	eq(b.turn, White);
	b.make(Move{0,0});
	eq(b.turn, Black);
	b.make(Move{0,0});
	eq(b.turn, White);
}

it(ignores_invalid_move) {
	Board b;
	b.make(Move{Nowhere});
	b.make(Move{0, Nowhere});
}

it(moves_freely) {
	Board b;
	Parse::board("/3r", b);
	b.make(Parse::move("d7f5"));
	eq(Print::board(b).substr(0, 10), "8/8/8/5r2/");
}

it(captures_pieces) {
	Board b;
	Parse::board("/2p/4n", b);
	b.make(Parse::move("e6c7"));
	eq(Print::board(b).substr(0, 8), "8/2n5/8/");
}

it(promotes_black_pieces) {
	Board b;
	Parse::board("/3r", b);
	b.make(Parse::move("d7e8q"));
	eq(Print::board(b).substr(0, 2), "4q");
}

it(promotes_white_pieces) {
	Board b;
	Parse::board("/3R", b);
	b.make(Parse::move("d7e8n"));
	eq(Print::board(b).substr(0, 2), "4N");
}

it(captures_with_black_pawns_en_passant) {
	Board b;
	Parse::board("///4r/p", b);
	b.make(Parse::move("a4e6"));
	eq(Print::board(b).substr(0, 12), "8/8/4p3/8/8/");
}

it(captures_with_white_pawns_en_passant) {
	Board b;
	Parse::board("/P///6b/", b);
	b.make(Parse::move("a7g3"));
	eq(Print::board(b).substr(0, 14), "8/8/8/8/8/6P1/");
}

it(does_not_capture_with_other_pieces_en_passant) {
	Board b;
	Parse::board("/N//4rq/6b/", b);
	b.make(Parse::move("a7g3"));
	b.make(Parse::move("f5e6"));
	eq(Print::board(b).substr(0, 20), "8/8/4q3/4r3/6b1/6N1/");
}

it(sets_en_passant_when_black_pawn_moves) {
	Board b;
	Parse::board("/3p", b);
	b.make(Parse::move("d7d5"));
	eq(b.state.passant, Parse::square("d6"));
}

it(sets_en_passant_when_white_pawn_moves) {
	Board b;
	Parse::board("//////3p", b);
	b.make(Parse::move("d2d4"));
	eq(b.state.passant, Parse::square("d3"));
}

it(clears_en_passant_on_next_move) {
	Board b;
	Parse::board("/3p", b);
	b.make(Parse::move("d7d5"));
	b.make(Parse::move("a1a1"));
	eq(b.state.passant, Nowhere);
}

it(does_not_set_en_passant_when_other_piece_moves) {
	Board b;
	Parse::board("/3r", b);
	b.make(Parse::move("d7d5"));
	eq(b.state.passant, Nowhere);
}

it(castles_on_black_king_side) {
	Board b;
	Parse::board("4k2r", b);
	b.make(Parse::move("e8g8"));
	eq(Print::board(b).substr(0, 5), "5rk1/");
}

it(castles_on_black_queen_side) {
	Board b;
	Parse::board("r3k2", b);
	b.make(Parse::move("e8c8"));
	eq(Print::board(b).substr(0, 5), "2kr4/");
}

it(castles_on_white_king_side) {
	Board b;
	Parse::board("///////4K2R", b);
	b.make(Parse::move("e1g1"));
	eq(Print::board(b).substr(13, 6), "/5RK1 ");
}

it(castles_on_white_queen_side) {
	Board b;
	Parse::board("///////R3K", b);
	b.make(Parse::move("e1c1"));
	eq(Print::board(b).substr(13, 6), "/2KR4 ");
}

it(does_not_castle_if_not_king) {
	Board b;
	Parse::board("4b2r", b);
	b.make(Parse::move("e8g8"));
	eq(Print::board(b).substr(0, 4), "6br/");
}

it(removes_castling_rights_when_black_king_moves) {
	Board b;
	Parse::board("4k/ b KQkq", b);
	b.make(Parse::move("e8e7"));
	eq(Print::board(b).substr(19, 4), " KQ ");
}

it(removes_castling_rights_when_white_king_moves) {
	Board b;
	Parse::board("///////4K b KQkq", b);
	b.make(Parse::move("e1e2"));
	eq(Print::board(b).substr(19, 4), " kq ");
}

it(removes_castling_rights_when_rook_moves) {
	Board b;
	Parse::board("r3k2r///////R3K2R w KQkq", b);
	eq(Print::board(b).substr(25, 6), " KQkq ");
	b.make(Parse::move("a8d8"));
	eq(Print::board(b).substr(25, 5), " KQk ");
	b.make(Parse::move("h8f8"));
	eq(Print::board(b).substr(25, 4), " KQ ");
	b.make(Parse::move("a1d1"));
	eq(Print::board(b).substr(25, 3), " K ");
	b.make(Parse::move("h1f1"));
	eq(Print::board(b).substr(25, 3), " - ");
}

it(removes_castling_rights_when_rook_is_captured) {
	Board b;
	Parse::board("r3k2r/R6R/////r6r/R3K2R w KQkq", b);
	eq(Print::board(b).substr(29, 6), " KQkq ");
	b.make(Parse::move("a7a8"));
	eq(Print::board(b).substr(28, 5), " KQk ");
	b.make(Parse::move("h7h8"));
	eq(Print::board(b).substr(27, 4), " KQ ");
	b.make(Parse::move("a2a1"));
	eq(Print::board(b).substr(26, 3), " K ");
	b.make(Parse::move("h2h1"));
	eq(Print::board(b).substr(25, 3), " - ");
}
