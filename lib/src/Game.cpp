#include "../include/Game.h"
using namespace Chess;

Game::Game(Board* b) { board = b; }

vector<Move> Game::moves() { return {}; }

vector<Move> Game::moves(Square s) {
	vector<Move> moves;
	addMoves(s, moves);

	return moves;
}

Game::Result Game::result() { return Ongoing; }

Color Game::winner() { return White; }

void Game::addMoves(Square square, vector<Move>& moves) {
	switch (type(board->pieces[square])) {
		case Rook:
			return rookMoves(square, moves);
		case Bishop:
			return bishopMoves(square, moves);
		case Queen:
			return queenMoves(square, moves);
		case King:
			return kingMoves(square, moves);
		case Knight:
			return knightMoves(square, moves);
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

void Game::kingMoves(Square square, vector<Move>& moves) {
	addJump(square, moves, -1, -1);
	addJump(square, moves, -1, 0);
	addJump(square, moves, -1, 1);
	addJump(square, moves, 0, -1);
	addJump(square, moves, 0, 1);
	addJump(square, moves, 1, -1);
	addJump(square, moves, 1, 0);
	addJump(square, moves, 1, 1);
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

	uint8_t to = row * 8 + col;
	if (color(board->pieces[to]) == color(board->pieces[from])) return false;

	if (board->pieces[to] != Empty) {
		if (capture) {
			moves.push_back(Move{from, to, promote});
		}
		return false;
	}

	moves.push_back(Move{from, to, promote});
	return true;
}
