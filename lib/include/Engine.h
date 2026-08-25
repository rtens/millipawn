#pragma once

#include "Board.h"

namespace Chess {

class Engine {
 public:
	Move best() { return Move{}; }
	Move random() { return Move{}; }
	int8_t evaluate() { return 0; }
};

}	 // namespace Chess