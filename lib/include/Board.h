#pragma once

#include <cstdint>

#include "Piece.h"

namespace Chess {

typedef uint8_t Square;
const Square Nowhere = 255;

struct Move {
	Square from = Nowhere;
	Square to = Nowhere;
	Type promote = Nobody;
};

class Board {
 public:
	enum CastleRights : uint8_t {
		NoCastling = 0,
		WhiteKing = 1,
		WhiteQueen = 2,
		BlackKing = 4,
		BlackQueen = 8,
	};

	struct State {
		CastleRights castle = NoCastling;
		uint8_t passant = Nowhere;
	};

	Piece pieces[64] = {};
	State state;
	Color turn;
	Move last;

	void make(Move move) {}
	void undo() {}
};

}	 // namespace Chess