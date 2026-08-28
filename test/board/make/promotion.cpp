#include "../../../lib/include/Board.h"
#include "../../../lib/include/Parse.h"
#include "../../../lib/include/Print.h"
#include "../../lib.h"
using namespace Chess;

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