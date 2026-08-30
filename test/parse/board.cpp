#include "../../lib/include/Parse.h"
#include "../lib.h"

using namespace Chess;

it(parses_empty_board) {
	Board b;
	Parse::board("", b);
	for (int i = 0; i < 64; i++) eq(b.pieces[i], Empty);
	eq(b.turn, White);
	eq(b.state.castle, Board::NoCastling);
	eq(b.state.passant, Nowhere);
}

it(parses_starting_position) {
	Board b;
	Parse::board(StartingPosition, b);
	eq(b.pieces[0], piece(Rook, Black));
	eq(b.pieces[1], piece(Knight, Black));
	eq(b.pieces[2], piece(Bishop, Black));
	eq(b.pieces[3], piece(Queen, Black));
	eq(b.pieces[4], piece(King, Black));
	eq(b.pieces[5], piece(Bishop, Black));
	eq(b.pieces[6], piece(Knight, Black));
	eq(b.pieces[7], piece(Rook, Black));
	for (int i = 8; i < 16; i++) eq(b.pieces[i], piece(Pawn, Black));
	for (int i = 16; i < 48; i++) eq(b.pieces[i], Empty);
	for (int i = 48; i < 56; i++) eq(b.pieces[i], piece(Pawn, White));
	eq(b.pieces[56], piece(Rook, White));
	eq(b.pieces[57], piece(Knight, White));
	eq(b.pieces[58], piece(Bishop, White));
	eq(b.pieces[59], piece(Queen, White));
	eq(b.pieces[60], piece(King, White));
	eq(b.pieces[61], piece(Bishop, White));
	eq(b.pieces[62], piece(Knight, White));
	eq(b.pieces[63], piece(Rook, White));
}

it(includes_empty_squares) {
	Board b;
	Parse::board("R3p2Q/3k", b);
	eq(b.pieces[0], piece(Rook, White));
	eq(b.pieces[1], Empty);
	eq(b.pieces[2], Empty);
	eq(b.pieces[3], Empty);
	eq(b.pieces[4], piece(Pawn, Black));
	eq(b.pieces[5], Empty);
	eq(b.pieces[6], Empty);
	eq(b.pieces[7], piece(Queen, White));
	eq(b.pieces[8], Empty);
	eq(b.pieces[9], Empty);
	eq(b.pieces[10], Empty);
	eq(b.pieces[11], piece(King, Black));
}

it(resets_the_board) {
	Board b;
	Parse::board("R3p/P/", b);
	Parse::board("3p//", b);
	eq(b.pieces[0], Empty);
	eq(b.pieces[3], piece(Pawn, Black));
	eq(b.pieces[4], Empty);
	eq(b.pieces[8], Empty);
}

it(parses_current_turn) {
	Board b;
	eq(b.turn, White);
	Parse::board("/ b", b);
	eq(b.turn, Black);
}

it(parses_castling_righs) {
	Board b;
	eq(b.state.castle, Board::NoCastling);
	Parse::board("/ w KQkq", b);
	eq(b.state.castle, Board::WhiteKing | Board::WhiteQueen | Board::BlackKing |
												 Board::BlackQueen);
	Parse::board("/ w Kq", b);
	eq(b.state.castle, Board::WhiteKing | Board::BlackQueen);
	Parse::board("/ w Q", b);
	eq(b.state.castle, Board::WhiteQueen);
	Parse::board("/ w -", b);
	eq(b.state.castle, Board::NoCastling);
}

it(parses_en_passant_square) {
	Board b;
	eq(b.state.passant, Nowhere);
	Parse::board("/ w - e3", b);
	eq(b.state.passant, 44);
	Parse::board("/ w - -", b);
	eq(b.state.passant, Nowhere);
}