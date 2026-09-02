#include "../../lib/include/Chess/Parse.h"
#include "../../lib/include/Chess/Print.h"
#include "../lib.h"

using namespace Chess;

it(parses_empty_string) {
	Board b;
	Parse::fen(StartingPosition, b);
	Parse::pgn("", b);
	eq(Print::fen(b), StartingPosition);
}

it(pawn_move) {
	Board b;
	Parse::fen("//////P2P", b);
	Parse::pgn("d3", b);
	eq(Print::fen(b).substr(0, 18), "8/8/8/8/8/3P4/P7/8");
}

it(piece_move) {
	Board b;
	Parse::fen("Q///3Q", b);
	Parse::pgn("Qd6", b);
	eq(Print::fen(b).substr(0, 18), "Q7/8/3Q4/8/8/8/8/8");
}

it(several_moves) {
	Board b;
	Parse::fen("r///2P", b);
	Parse::pgn("c6 Ra6", b);
	eq(Print::fen(b).substr(0, 18), "8/8/r1P5/8/8/8/8/8");
}

it(file_disambiguation) {
	Board b;
	Parse::fen("/1R3R", b);
	Parse::pgn("Rfd7", b);
	eq(Print::fen(b).substr(0, 19), "8/1R1R4/8/8/8/8/8/8");
}

it(rank_disambiguation) {
	Board b;
	Parse::fen("/1R///1R", b);
	Parse::pgn("R4b5", b);
	eq(Print::fen(b).substr(0, 19), "8/1R6/8/1R6/8/8/8/8");
}

it(file_and_rank_disambiguation) {
	Board b;
	Parse::fen("1Q////1Q3Q", b);
	Parse::pgn("Qb4d6", b);
	eq(Print::fen(b).substr(0, 21), "1Q6/8/3Q4/8/5Q2/8/8/8");
}

it(invalid_move) {
	Board b;
	Parse::fen("r///3B", b);
	Parse::pgn("Bd6 Ra1", b);
	eq(Print::fen(b).substr(0, 18), "r7/8/8/3B4/8/8/8/8");
}

it(check) {
	Board b;
	Parse::fen("/4k//////R w", b);
	Parse::pgn("Re1+ Kd7!", b);
	eq(Print::fen(b).substr(0, 19), "8/3k4/8/8/8/8/8/4R3");
}

it(piece_capture) {
	Board b;
	Parse::fen("//2r//1R2b w", b);
	Parse::pgn("Rxe4 Rc4", b);
	eq(Print::fen(b).substr(0, 19), "8/8/8/8/2r1R3/8/8/8");
}

it(pawn_capture) {
	Board b;
	Parse::fen("/3p/2P1P", b);
	Parse::pgn("exd7", b);
	eq(Print::fen(b).substr(0, 19), "8/3P4/2P5/8/8/8/8/8");
}

it(promotion) {
	Board b;
	Parse::fen("/3P", b);
	Parse::pgn("d8=R", b);
	eq(Print::fen(b).substr(0, 17), "3R4/8/8/8/8/8/8/8");
}

it(castle_queen_side_white) {
	Board b;
	Parse::fen("///////R3K2R w KQ", b);
	Parse::pgn("O-O-O", b);
	eq(Print::fen(b).substr(0, 19), "8/8/8/8/8/8/8/2KR3R");
}

it(castle_king_side_white) {
	Board b;
	Parse::fen("///////R3K2R w KQ", b);
	Parse::pgn("O-O", b);
	eq(Print::fen(b).substr(0, 19), "8/8/8/8/8/8/8/R4RK1");
}

it(castle_queen_side_black) {
	Board b;
	Parse::fen("r3k2r b kq", b);
	Parse::pgn("O-O-O", b);
	eq(Print::fen(b).substr(0, 19), "2kr3r/8/8/8/8/8/8/8");
}

it(castle_king_side_black) {
	Board b;
	Parse::fen("r3k2r b kq", b);
	Parse::pgn("O-O", b);
	eq(Print::fen(b).substr(0, 19), "r4rk1/8/8/8/8/8/8/8");
}