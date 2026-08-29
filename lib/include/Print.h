#pragma once

#include <string>
#include <vector>
using namespace std;

#include "Board.h"

namespace Chess::Print {

string square(Square square);
char piece(Piece piece);
string move(Move move);
string moves(vector<Move> moves);
string position(Board& board);

}	 // namespace Chess::Print