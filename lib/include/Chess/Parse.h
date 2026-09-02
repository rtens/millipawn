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
void fen(const string fen, Board& board);
void pgn(const string pgn, Board& board);

}	 // namespace Chess::Parse