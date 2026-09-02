#include "../../lib/include/Chess/Print.h"
#include "../lib.h"

using namespace Chess;

it(prints_squares) {
	eq(Print::square(0), "a8");
	eq(Print::square(35), "d4");
	eq(Print::square(60), "e1");
}