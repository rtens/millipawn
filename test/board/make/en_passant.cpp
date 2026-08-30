#include "../../../lib/include/Board.h"
#include "../../../lib/include/Parse.h"
#include "../../../lib/include/Print.h"
#include "../../lib.h"
using namespace Chess;

it(captures_with_white_pawns_en_passant) {
	Board b;
	Parse::board("///2Pp/ w - d6", b);
	b.make(Parse::move("c5d6"));
	eq(Print::board(b).substr(0, 10), "8/8/3P4/8/");
}

it(captures_with_black_pawns_en_passant) {
	Board b;
	Parse::board("////2pP/ w - d3", b);
	b.make(Parse::move("c4d3"));
	eq(Print::board(b).substr(0, 14), "8/8/8/8/8/3p4/");
}

it(does_not_capture_with_other_pieces_en_passant) {
	Board b;
	Parse::board("///2Bp/ w - d6", b);
	b.make(Parse::move("c5d6"));
	eq(Print::board(b).substr(0, 14), "8/8/3B4/3p4/8/");
}

it(does_not_capture_without_en_passant_set) {
	Board b;
	Parse::board("///2Pp/ w - -", b);
	b.make(Parse::move("c5d6"));
	eq(Print::board(b).substr(0, 14), "8/8/3P4/3p4/8/");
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