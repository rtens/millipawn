#include "../include/Chess/Parse.h"

#include <sstream>

#include "../include/Chess/Board.h"
#include "../include/Chess/Game.h"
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

void Parse::fen(const string fen, Board& board) {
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

void Parse::pgn(const string pgn, Board& board) {
	Game game(&board);

	stringstream token;
	for (int i = 0; i < pgn.length(); i++) {
		char c = pgn[i];

		if (c == 'x') continue;
		if (c == '=') token << c;
		if (c == '-') token << c;
		if (c >= 'a' && c <= 'z') token << c;
		if (c >= 'A' && c <= 'Z') token << c;
		if (c >= '0' && c <= '9') token << c;

		if (i == pgn.length() - 1 || pgn[i + 1] == ' ') {
			string move = token.str();
			token.str("");
			token.clear();

			if (move.length() < 2) return;

			if (move == "O-O-O") {
				if (board.turn == White) {
					board.make(Move{60, 58});
				} else {
					board.make(Move{4, 2});
				}

			} else if (move == "O-O") {
				if (board.turn == White) {
					board.make(Move{60, 62});
				} else {
					board.make(Move{4, 6});
				}

			} else {
				Type promote = Nobody;
				if (move.length() >= 4 && move[move.length() - 2] == '=') {
					promote = Parse::type(move[move.length() - 1]);
					move = move.substr(0, move.length() - 2);
				}

				Square to = Parse::square(move.substr(move.length() - 2));
				move = move.substr(0, move.length() - 2);

				Type type = Pawn;
				if (move[0] > 'A' && move[0] < 'Z') {
					type = Parse::type(move[0]);
					move = move.substr(1);
				}

				Square row = Nowhere;
				Square col = Nowhere;
				if (move.length() == 1) {
					if (move[0] >= 'a' && move[0] <= 'h') {
						col = Parse::square(move + "1") % 8;
					} else if (move[0] >= '1' && move[0] <= '8') {
						row = Parse::square("a" + move) / 8;
					}
				} else if (move.length() == 2) {
					Square s = Parse::square(move);
					row = s / 8;
					col = s % 8;
				}

				Piece piece = Chess::piece(board.turn, type);
				bool found = false;
				for (int i = 0; i < 64 && !found; i++) {
					if (col != Nowhere && i % 8 != col) continue;
					if (row != Nowhere && i / 8 != row) continue;
					if (board.pieces[i] != piece) continue;

					for (Move m : game.moves(i)) {
						if (promote && m.promote != promote) continue;
						if (m.to != to) continue;

						board.make(m);
						found = true;
						break;
					}
				}

				if (!found) {
					return;
				}
			}
		}
	}
}