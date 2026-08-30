#include "../include/Parse.h"

#include <sstream>

#include "../include/Board.h"
using namespace Chess;

Square Chess::Parse::square(const string s) {
	if (s.length() < 2) return Nowhere;
	const uint8_t file = s[0] - 'a';
	if (file > 7) return Nowhere;
	const uint8_t rank = s[1] - '0';
	if (rank > 8) return Nowhere;
	return file + (8 - rank) * 8;
}

Type Parse::type(const char p) {
	if (p == 'P' || p == 'p') return Pawn;
	if (p == 'R' || p == 'r') return Rook;
	if (p == 'N' || p == 'n') return Knight;
	if (p == 'B' || p == 'b') return Bishop;
	if (p == 'Q' || p == 'q') return Queen;
	if (p == 'K' || p == 'k') return King;
	return Nobody;
}

Piece Parse::piece(const char p) {
	Type t = type(p);
	if (p >= 'a') {
		return ::Chess::piece(Black, t);
	}
	return ::Chess::piece(White, t);
}

Move Parse::move(const string move) {
	if (move.length() == 5) {
		return Move{square(move), square(move.substr(2)), type(move[4])};
	}
	if (move.length() < 4) return Move{};
	return Move{square(move), square(move.substr(2))};
}

vector<Move> Parse::moves(const string ms) {
	vector<Move> moves;

	stringstream ss(ms);

	string m;
	while (ss >> m) {
		moves.push_back(move(m));
	}
	return moves;
}

void Parse::board(const string fen, Board& board) {
	board.reset();

	uint8_t spaces = 0;
	uint8_t row = 0;
	uint8_t col = 0;

	for (uint8_t i = 0; i < fen.length(); i++) {
		char c = fen[i];

		if (c == ' ') {
			spaces++;
			continue;
		}

		switch (spaces) {
			case 0:
				if (c == '/') {
					row++;
					col = 0;

				} else if (c >= '1' && c <= '8') {
					for (uint8_t i = 0; i < c - '0'; i++) {
						board.pieces[row * 8 + col] = Empty;
						col++;
					}

				} else {
					board.pieces[row * 8 + col] = piece(c);
					col++;
				}
				break;

			case 1:
				board.turn = White;
				if (c == 'b') board.turn = Black;
				break;

			case 2:
				if (c == 'K') board.state.castle |= Board::WhiteKing;
				if (c == 'Q') board.state.castle |= Board::WhiteQueen;
				if (c == 'k') board.state.castle |= Board::BlackKing;
				if (c == 'q') board.state.castle |= Board::BlackQueen;
				break;

			case 3:
				if (c == '-') break;
				board.state.passant = square(string{c, fen[++i]});
				break;
		}
	}
}
