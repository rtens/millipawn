#pragma once

#include <cstdint>
#include <string>
#include <vector>
using namespace std;

#include "Piece.h"

namespace Chess {

const string StartingPosition =
		"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";

typedef uint8_t Square;
const Square Nowhere = 255;

struct Move {
	Square from = Nowhere;
	Square to = Nowhere;
	Type promote = Nobody;
};

class Board {
 public:
	typedef uint8_t CastleRight;
	const static CastleRight NoCastling = 0;
	const static CastleRight WhiteKing = 1;
	const static CastleRight WhiteQueen = 2;
	const static CastleRight BlackKing = 4;
	const static CastleRight BlackQueen = 8;

	struct State {
		CastleRight castle = NoCastling;
		uint8_t passant = Nowhere;
	};

	Piece pieces[64] = {};
	State state = {};
	Color turn = White;
	Move last = {};

	static Board atStartingPosition();
	static Board atPosition(string position);
	static Board fromMoves(vector<Move> moves);

	void make(Move move);
	void undo();

 private:
	struct Event {
		Move move;
		Piece moved = Empty;
		Piece capture = Empty;
		State state;
	};

	vector<Event> history;
};

}	 // namespace Chess