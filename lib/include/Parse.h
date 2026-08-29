#pragma once

#include <string>
#include <vector>
using namespace std;

#include "Board.h"

namespace Chess::Parse {

Square square(const string square);
Type type(const char piece);
Piece piece(const char piece);
Move move(const string move);
vector<Move> moves(const string moves);
void position(const string fen, Board& board);

}	 // namespace Chess::Parse