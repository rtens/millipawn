#include "../../lib/include/Chess/Board.h"
#include "../../lib/include/Chess/Engine.h"
#include "../../lib/include/Chess/Parse.h"
#include "../../lib/include/Chess/Print.h"
#include "../lib.h"
using namespace Chess;

#include <cstdlib>
using namespace std;

it(gives_up_when_no_moves_available) {
	Board b;
	Engine e(&b, Engine::Random);

	e.respond();
	eq(Print::move(b.last), "--");
}

it(picks_a_radom_move) {
	Board b;
	Engine e(&b, Engine::Random);

	Parse::fen("///3RR", b);
	e.respond();
	string m1 = Print::move(b.last);

	Parse::fen("///3RR", b);
	e.respond();
	string m2 = Print::move(b.last);

	Parse::fen("//4R/3R", b);
	e.respond();
	string m3 = Print::move(b.last);

	eq(m1 == m2 && m2 == m3, false);
}

it(picks_a_seeded_move) {
	Board b;
	Engine e(&b, Engine::Random, 7);
	Parse::fen("///3R", b);
	e.respond();
	eq(Print::move(b.last), "d5a5");
}

it(picks_another_seeded_move) {
	Board b;
	Engine e(&b, Engine::Random, 42);
	Parse::fen("///3R", b);
	e.respond();
	eq(Print::move(b.last), "d5f5");
}