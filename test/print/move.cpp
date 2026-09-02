#include "../../lib/include/Chess/Print.h"
#include "../lib.h"

using namespace Chess;

it(prints_none_move) {
	eq(Print::move(Move{}), "--");
	eq(Print::move(Move{0}), "--");
}

it(prints_actual_move) {
	eq(Print::move(Move{0, 63}), "a8h1");
	eq(Print::move(Move{17, 37}), "b6f4");
}

it(includes_promotion) {
	eq(Print::move(Move{0, 63, Queen}), "a8h1q");
	eq(Print::move(Move{17, 37, Rook}), "b6f4r");
}