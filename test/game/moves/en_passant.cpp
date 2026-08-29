#include "../../../lib/include/Board.h"
#include "../../../lib/include/Game.h"
#include "../../../lib/include/Parse.h"
#include "../../../lib/include/Print.h"
#include "../../lib.h"
using namespace Chess;

it(lists_en_passant) {
	Board b = Board::atPosition("///2Pp w - d6");
	Game g(&b);
	eq(Print::moves(g.moves(Parse::square("c5"))), "c5d6 c5c6");
}