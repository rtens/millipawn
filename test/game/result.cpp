#include "../../lib/include/Chess/Board.h"
#include "../../lib/include/Chess/Game.h"
#include "../../lib/include/Chess/Parse.h"
#include "../../lib/include/Chess/Print.h"
#include "../lib.h"
using namespace Chess;

it(knows_if_the_game_is_still_ongoing) {
	Board b;
	Game g(&b);
	Parse::fen(StartingPosition, b);
	eq(g.result(), Game::Ongoing);
}

it(recognizes_checkmate) {
	Board b;
	Game g(&b);
	Parse::fen("r4rk1/1p1b1R2/4P1p1/p2pB2R/P7/1P1P2P1/6KP/4q3 w", b);
	b.make(Parse::move("h5h8"));
	eq(g.result(), Game::Checkmate);
}

it(recognizes_stalemate) {
	Board b;
	Game g(&b);
	Parse::fen("7k/2K1Q3/ w", b);
	b.make(Parse::move("e7f7"));
	eq(g.result(), Game::Stalemate);
}