#include "../include/Chess/Game.h"
using namespace Chess;

#include <algorithm>
using namespace std;

Game::Game(Board* b) { board = b; }

vector<Move> Game::moves() {
	vector<Move> moves;
	for (uint8_t i = 0; i < 64; i++) {
		if (color(board->pieces[i]) == board->turn) {
			addMoves(i, moves);
		}
	}
	filterLegals(moves);
	return moves;
}

vector<Move> Game::moves(Square s) {
	vector<Move> moves;
	addMoves(s, moves);
	filterLegals(moves);
	return moves;
}

void Game::filterLegals(vector<Move>& moves) {
	moves.erase(remove_if(moves.begin(), moves.end(),
												[this](Move m) { return !isLegal(m); }),
							moves.end());
}

Game::Result Game::result() {
	if (moves().size() == 0) {
		for (Move m : attacks(other(board->turn))) {
			if (type(board->pieces[m.to]) == King) {
				return Checkmate;
			}
		}
		return Stalemate;
	}
	return Ongoing;
}

void Game::addMoves(Square square, vector<Move>& moves, bool capturing) {
	switch (type(board->pieces[square])) {
		case Rook:
			return rookMoves(square, moves);
		case Bishop:
			return bishopMoves(square, moves);
		case Queen:
			return queenMoves(square, moves);
		case Knight:
			return knightMoves(square, moves);
		case King:
			return kingMoves(square, moves, capturing);
		case Pawn:
			return pawnMoves(square, moves, capturing);
		case Nobody:
			return;
	}
}

void Game::rookMoves(Square square, vector<Move>& moves) {
	addSlide(square, moves, -1, 0);
	addSlide(square, moves, 0, -1);
	addSlide(square, moves, 0, 1);
	addSlide(square, moves, 1, 0);
}

void Game::bishopMoves(Square square, vector<Move>& moves) {
	addSlide(square, moves, -1, -1);
	addSlide(square, moves, -1, 1);
	addSlide(square, moves, 1, -1);
	addSlide(square, moves, 1, 1);
}

void Game::queenMoves(Square square, vector<Move>& moves) {
	rookMoves(square, moves);
	bishopMoves(square, moves);
}

void Game::knightMoves(Square square, vector<Move>& moves) {
	addJump(square, moves, -2, -1);
	addJump(square, moves, -2, 1);
	addJump(square, moves, -1, -2);
	addJump(square, moves, -1, 2);
	addJump(square, moves, 1, -2);
	addJump(square, moves, 1, 2);
	addJump(square, moves, 2, -1);
	addJump(square, moves, 2, 1);
}

void Game::kingMoves(Square square, vector<Move>& moves, bool capturing) {
	addJump(square, moves, -1, -1);
	addJump(square, moves, -1, 0);
	addJump(square, moves, -1, 1);
	addJump(square, moves, 0, -1);
	addJump(square, moves, 0, 1);
	addJump(square, moves, 1, -1);
	addJump(square, moves, 1, 0);
	addJump(square, moves, 1, 1);

	if (capturing) return;

	if (square == 4) {
		castlingMove(square, moves, -1, Board::BlackQueen);
		castlingMove(square, moves, 1, Board::BlackKing);
	} else if (square == 60) {
		castlingMove(square, moves, -1, Board::WhiteQueen);
		castlingMove(square, moves, 1, Board::WhiteKing);
	}
}

void Game::castlingMove(Square square, vector<Move>& moves, int8_t side,
												Board::CastleRight right) {
	if (!(board->state.castle & right)) return;
	if (board->pieces[square + side] != Empty) return;
	if (board->pieces[square + side * 2] != Empty) return;
	if (side < 0 && board->pieces[square + side * 3] != Empty) return;

	for (Move m : attacks(other(color(board->pieces[square])))) {
		if (m.to == square) return;
		if (m.to == square + side) return;
	}
	addJump(square, moves, 0, side * 2, false);
}

void Game::pawnMoves(Square square, vector<Move>& moves, bool capturing) {
	uint8_t piece = board->pieces[square];

	int8_t step = 1;
	uint8_t startRow = 1;
	if (color(piece) == White) {
		step = -1;
		startRow = 6;
	}

	for (int8_t d : {-1, 1}) {
		uint8_t to = square + step * 8 + d;
		if (capturing || board->pieces[to] != Empty || to == board->state.passant) {
			addPawnMove(square, moves, step, d);
		}
	}

	if (capturing) return;

	addPawnMove(square, moves, step, 0, false);

	uint8_t row = square / 8;
	uint8_t one = square + step * 8;
	if (row == startRow && board->pieces[one] == Empty) {
		addPawnMove(square, moves, step * 2, 0, false);
	}
}

void Game::addPawnMove(uint8_t from, vector<Move>& moves, uint8_t r, uint8_t c,
											 bool capture) {
	uint8_t row = from / 8 + r;

	if (row == 0 || row == 7) {
		addJump(from, moves, r, c, capture, Queen);
		addJump(from, moves, r, c, capture, Rook);
		addJump(from, moves, r, c, capture, Knight);
		addJump(from, moves, r, c, capture, Bishop);

	} else {
		addJump(from, moves, r, c, capture);
	}
}

void Game::addSlide(Square from, vector<Move>& moves, int8_t r, int8_t c) {
	for (uint8_t i = 1; i < 8; i++) {
		if (!addJump(from, moves, r * i, c * i)) {
			return;
		}
	}
}

bool Game::addJump(Square from, vector<Move>& moves, int8_t r, int8_t c,
									 bool capture, Type promote) {
	uint8_t row = from / 8 + r;
	if (row < 0 || row > 7) return false;

	uint8_t col = from % 8 + c;
	if (col < 0 || col > 7) return false;

	Piece piece = board->pieces[from];
	uint8_t to = row * 8 + col;
	Piece target = board->pieces[to];
	if (color(target) == color(piece)) return false;

	if (target != Empty) {
		if (capture) {
			moves.push_back(Move{from, to, promote});
		}
		return false;
	}

	moves.push_back(Move{from, to, promote});
	return true;
}

bool Game::isLegal(Move m) {
	board->make(m);
	for (Move a : attacks(board->turn)) {
		Piece attacked = board->pieces[a.to];
		if (type(attacked) == King) {
			board->undo();
			return false;
		}
	}
	board->undo();
	return true;
}

vector<Move> Game::attacks(Color of) {
	vector<Move> attacks;

	for (uint8_t i = 0; i < 64; i++) {
		uint8_t attacker = board->pieces[i];
		if (color(attacker) != of) continue;
		addMoves(i, attacks, true);
	}

	return attacks;
}
