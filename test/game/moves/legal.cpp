#include "../../../lib/include/Board.h"
#include "../../../lib/include/Game.h"
#include "../../../lib/include/Parse.h"
#include "../../../lib/include/Print.h"
#include "../../lib.h"
using namespace Chess;

it(prevents_self_check) {
	Board b = Board::atPosition("///3r4///4PP2/4K3");
	Game g(&b);
	eq(Print::moves(g.moves(Parse::square("e1"))), "e1f1");
}

it(prevents_pinned_piece_to_move) {
	Board b = Board::atPosition("///4r///4R/4K");
	Game g(&b);
	eq(Print::moves(g.moves(Parse::square("e2"))), "e2e3 e2e4 e2e5");
}

it(deals_with_pinned_checker) {
	Board b = Board::atPosition("8/8/3k2bR/8/8/P2K4/8/8 w");
	Game g(&b);
	eq(Print::moves(g.moves(Parse::square("d3"))),
		 "d3c4 d3d4 d3c3 d3e3 d3d2 d3e2");
	eq(Print::moves(g.moves(Parse::square("a3"))), "");
}

it(knows_pawns_capture_diagonally) {
	Board b = Board::atPosition("///2ppp/2pk//4P/ b");
	Game g(&b);
	eq(Print::moves(g.moves(Parse::square("d4"))), "d4e4 d4c3 d4e3");
}
