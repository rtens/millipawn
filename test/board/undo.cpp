#include "../../lib/include/Board.h"
#include "../../lib/include/Parse.h"
#include "../../lib/include/Print.h"
#include "../lib.h"
using namespace Chess;

it(ignores_if_nothing_to_undo) {
	Board b;
	b.undo();
	b.make(Move{0, 0});
	b.undo();
	b.undo();
}

it(switches_back_turn) {
	Board b;
	b.make(Move{0, 0});
	eq(b.turn, Black);
	b.undo();
	eq(b.turn, White);
	b.undo();
	eq(b.turn, White);
}

it(undoes_free_move) {
	Board b = Board::atPosition("/3r");
	b.make(Parse::move("d7f5"));
	b.undo();
	eq(Print::position(b).substr(0, 6), "8/3r4/");
}

it(undoes_capture) {
	Board b = Board::atPosition("/2p/4n");
	b.make(Parse::move("e6c7"));
	b.undo();
	eq(Print::position(b).substr(0, 10), "8/2p5/4n3/");
}

it(undoes_promotion) {
	Board b = Board::atPosition("/3R");
	b.make(Parse::move("d7e8n"));
	b.undo();
	eq(Print::position(b).substr(0, 6), "8/3R4/");
}

it(restores_en_passant_capture_white) {
	Board b = Board::atPosition("///2Pp w - d6");
	b.make(Parse::move("c5d6"));
	b.undo();
	eq(Print::position(b).substr(0, 26), "8/8/8/2Pp4/8/8/8/8 w - d6 ");
}

it(restores_en_passant_capture_black) {
	Board b = Board::atPosition("////2Pp b - c3");
	b.make(Parse::move("d4c3"));
	b.undo();
	eq(Print::position(b).substr(0, 26), "8/8/8/8/2Pp4/8/8/8 b - c3 ");
}

it(ignores_if_not_en_passant_capture) {
	Board b = Board::atPosition("////2Pb b - c3");
	b.make(Parse::move("d4c3"));
	b.undo();
	eq(Print::position(b).substr(0, 26), "8/8/8/8/2Pb4/8/8/8 b - c3 ");
}

it(undoes_castling) {
	Board b = Board::atPosition("r3k2r///////R3K2R w KQkq");

	b.make(Parse::move("e8c8"));
	b.undo();
	eq(Print::position(b).substr(0, 30), "r3k2r/8/8/8/8/8/8/R3K2R w KQkq");

	b.make(Parse::move("e8g8"));
	b.undo();
	eq(Print::position(b).substr(0, 30), "r3k2r/8/8/8/8/8/8/R3K2R w KQkq");

	b.make(Parse::move("e1c1"));
	b.undo();
	eq(Print::position(b).substr(0, 30), "r3k2r/8/8/8/8/8/8/R3K2R w KQkq");

	b.make(Parse::move("e1g1"));
	b.undo();
	eq(Print::position(b).substr(0, 30), "r3k2r/8/8/8/8/8/8/R3K2R w KQkq");

	b.make(Parse::move("a8a7"));
	b.undo();
	eq(Print::position(b).substr(0, 30), "r3k2r/8/8/8/8/8/8/R3K2R w KQkq");

	b.make(Parse::move("a1a2"));
	b.undo();
	eq(Print::position(b).substr(0, 30), "r3k2r/8/8/8/8/8/8/R3K2R w KQkq");

	b.make(Parse::move("e8e7"));
	b.undo();
	eq(Print::position(b).substr(0, 30), "r3k2r/8/8/8/8/8/8/R3K2R w KQkq");
}

it(does_not_undo_castling_if_not_castled) {
	Board b = Board::atPosition("r3q2r///////R3Q2R w -");

	b.make(Parse::move("e8c8"));
	b.undo();
	eq(Print::position(b).substr(0, 28), "r3q2r/8/8/8/8/8/8/R3Q2R w - ");

	b.make(Parse::move("e1c1"));
	b.undo();
	eq(Print::position(b).substr(0, 28), "r3q2r/8/8/8/8/8/8/R3Q2R w - ");
}

it(resets_history) {
	Board b = Board::atPosition("r");
	b.make(Parse::move("a8b8"));

	b = Board::atPosition("1r");
	b.undo();
	eq(Print::position(b).substr(0, 2), "1r");
}