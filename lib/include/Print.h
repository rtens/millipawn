#pragma once

#include <string>
#include <vector>
using namespace std;

#include "Board.h"

namespace Chess::Print {

string square(Square square) { return ""; }
string piece(Piece piece) { return ""; }
string move(Move move) { return ""; }
string moves(vector<Move> moves) { return ""; }
string board(Board& board) { return ""; }

}	 // namespace Chess::Print