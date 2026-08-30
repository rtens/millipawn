#include "../../lib/include/Board.h"
#include "../../lib/include/Parse.h"
#include "../../lib/include/Print.h"
#include "../lib.h"
using namespace Chess;

it(is_nowhere_move_in_beginning) {
	Board b;
	eq(b.last.from, Nowhere);
	eq(b.last.to, Nowhere);
}

it(is_the_last_made_move) {
	Board b;
	Parse::board(StartingPosition, b);
	b.make(Parse::move("e2e4"));
	b.make(Parse::move("e7e5"));
	eq(Print::move(b.last), "e7e5");
}

it(is_previous_move_after_undo) {
	Board b;
	Parse::board(StartingPosition, b);
	b.make(Parse::move("e2e4"));
	b.make(Parse::move("e7e5"));
	b.undo();
	eq(Print::move(b.last), "e2e4");
}

it(is_nowhere_move_again) {
	Board b;
	Parse::board(StartingPosition, b);
	b.make(Parse::move("e2e4"));
	b.make(Parse::move("e7e5"));
	b.undo();
	b.undo();
	eq(Print::move(b.last), "--");
}
