#pragma once

#include <string>
#include <vector>
using namespace std;

#include "Board.h"

namespace Chess::Parse {

void board(string position, Board& board) {}
Move move(string move) { return Move{}; }
vector<Move> moves(string moves) { return {}; }
Square square(string square) { return Nowhere; }
Piece piece(string piece) { return Empty; }

}	 // namespace Chess::Parse