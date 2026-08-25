#include "../../lib/include/Print.h"
#include "../lib.h"

using namespace Chess;

it(prints_several_moves) {
	eq(Print::moves({
				 Move{0, 63},
				 Move{41, 7},
				 Move{10, 2, Knight},
		 }),
		 "a8h1 b3h8 c7c8n");
}