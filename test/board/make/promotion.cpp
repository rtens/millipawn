#include "../../../lib/include/Chess/Board.h"
#include "../../../lib/include/Chess/Parse.h"
#include "../../../lib/include/Chess/Print.h"
#include "../../lib.h"
using namespace Chess;

it(promotes_black_pieces) {
	Board b;
	Parse::fen("/3r", b);
	b.make(Parse::move("d7e8q"));
	eq(Print::fen(b).substr(0, 2), "4q");
}

it(promotes_white_pieces) {
	Board b;
	Parse::fen("/3R", b);
	b.make(Parse::move("d7e8n"));
	eq(Print::fen(b).substr(0, 2), "4N");
}