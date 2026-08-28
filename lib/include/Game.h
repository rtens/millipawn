#pragma once

#include <vector>
using namespace std;

#include "Board.h"

namespace Chess {

class Game {
 public:
	enum Result : uint8_t {
		Ongoing = 0,
		Stalemate = 1,
		Checkmate = 2,
	};

	Game(Board* b);

	vector<Move> moves();
	vector<Move> moves(Square square);
	Result result();
	Color winner();

 private:
	Board* board;

	void addMoves(Square s, vector<Move>& moves, bool capturing = false);

	void rookMoves(Square square, vector<Move>& moves);
	void bishopMoves(Square square, vector<Move>& moves);
	void queenMoves(Square square, vector<Move>& moves);
	void knightMoves(Square square, vector<Move>& moves);
	void kingMoves(Square square, vector<Move>& moves, bool capturing = false);
	void castlingMove(Square square, vector<Move>& moves, int8_t side,
										Board::CastleRight right);
	void pawnMoves(Square square, vector<Move>& moves, bool capturing = false);
	void addPawnMove(Square square, vector<Move>& moves, uint8_t r, uint8_t c,
									 bool capture = true);

	void addSlide(Square from, vector<Move>& moves, int8_t r, int8_t c);
	bool addJump(Square from, vector<Move>& moves, int8_t r, int8_t c,
							 bool capture = true, Type promote = Nobody);

	void filterLegals(vector<Move>& moves);
	bool isLegal(Move move);
	vector<Move> attacks(Color of);
};

}	 // namespace Chess
