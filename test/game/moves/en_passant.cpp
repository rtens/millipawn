#include "../../../lib/include/Chess/Board.h"
#include "../../../lib/include/Chess/Game.h"
#include "../../../lib/include/Chess/Parse.h"
#include "../../../lib/include/Chess/Print.h"
#include "../../lib.h"
using namespace Chess;

it(lists_en_passant) {
	Board b;
	Game g(&b);
	Parse::fen("///2Pp w - d6", b);
	eq(Print::moves(g.moves(Parse::square("c5"))), "c5d6 c5c6");
}