#include "../../../lib/include/Board.h"
#include "../../../lib/include/Parse.h"
#include "../../../lib/include/Print.h"
#include "../../lib.h"
using namespace Chess;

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