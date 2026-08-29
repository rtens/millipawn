#include "../../../lib/include/Board.h"
#include "../../../lib/include/Parse.h"
#include "../../../lib/include/Print.h"
#include "../../lib.h"
using namespace Chess;

it(promotes_black_pieces) {
	Board b = Board::atPosition("/3r");
	b.make(Parse::move("d7e8q"));
	eq(Print::position(b).substr(0, 2), "4q");
}

it(promotes_white_pieces) {
	Board b = Board::atPosition("/3R");
	b.make(Parse::move("d7e8n"));
	eq(Print::position(b).substr(0, 2), "4N");
}

it(promotes_to_rook) {
	Board b = Board::atPosition("/3P");
	b.make(Parse::move("d7e8r"));
	eq(Print::position(b).substr(0, 2), "4R");
}

it(promotes_to_bishop) {
	Board b = Board::atPosition("/3P");
	b.make(Parse::move("d7e8b"));
	eq(Print::position(b).substr(0, 2), "4B");
}