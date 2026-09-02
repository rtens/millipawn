#include "../../../lib/include/Chess/Board.h"
#include "../../../lib/include/Chess/Game.h"
#include "../../../lib/include/Chess/Parse.h"
#include "../../../lib/include/Chess/Print.h"
#include "../../lib.h"
using namespace Chess;

it(lists_all_moves) {
	Board b;
	Game g(&b);
	Parse::fen("8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - -", b);
	eq(Print::moves(g.moves()),
		 "a5a6 a5a4 b4a4 b4c4 b4d4 b4e4 b4f4 "
		 "b4b3 b4b2 b4b1 e2e3 e2e4 g2g3 g2g4");
	b.turn = Black;
	eq(Print::moves(g.moves()),
		 "c7c6 c7c5 d6d5 h5h6 h5h7 h5h8 h5g5 "
		 "h5f5 h5e5 h5d5 h5c5 h5b5 h4g5 h4g4 h4g3");
}