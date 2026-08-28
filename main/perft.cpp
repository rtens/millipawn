#include <chrono>
#include <iostream>
#include <map>
using namespace std;

#include "../lib/include/Board.h"
#include "../lib/include/Game.h"
#include "../lib/include/Parse.h"
#include "../lib/include/Print.h"
using namespace Chess;

// From https://chessprogramming.org/Perft_Results

/*
	Debugging
	~~~~~~~~~

	Run stockfish in CLI

	> position fen <fen>     -- enter FEN
	> d                      -- print the board
	> go perft <depth>       -- run perft at depth

	In main() add

	Board b;
	Game g(&b);
	Parse::board("<fen>", b);
	enumerate(b, g, <depth>);

	Use https://lichess.org/editor/<fen> to visualize

	Find difference, make move, repeate.
*/

map<vector<string>, vector<int>> tests = {
		{{"Initial position", StartingPosition},
		 {20, 400, 8902, 197281, 4865609, 119060324}},
		{{"Position 2",
			"r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - "},
		 {48, 2039, 97862, 4085603, 193690690}},
		{{"Position 3", "8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1"},
		 {14, 191, 2812, 43238, 674624}},
		{{"Position 4",
			"r3k2r/Pppp1ppp/1b3nbN/nP6/BBP1P3/q4N2/Pp1P2PP/R2Q1RK1 w kq - 0 1"},
		 {6, 264, 9467, 422333, 15833292}},
		{{"Position 5",
			"rnbq1k1r/pp1Pbppp/2p5/8/2B5/8/PPP1NnPP/RNBQK2R w KQ - 1 8"},
		 {44, 1486, 62379, 2103487, 89941194}},
};

int countPositions(Board& b, Game& g, int depth) {
	if (!depth) {
		return g.moves().size();
	}

	int sum = 0;
	for (Move m : g.moves()) {
		b.make(m);
		sum += countPositions(b, g, depth - 1);
		b.undo();
	}

	return sum;
}

void perft(string name, string fen, vector<int> expecteds) {
	cout << endl << name << endl;
	Board b;
	Game g(&b);
	Parse::board(fen, b);

	int maxDepth = 4;
	if (getenv("MAX_DEPTH")) {
		maxDepth = stoi(getenv("MAX_DEPTH"));
	}

	for (int i = 0; i < expecteds.size() && i < maxDepth; i++) {
		auto expected = expecteds[i];

		std::chrono::steady_clock::time_point begin =
				std::chrono::steady_clock::now();
		int positions = countPositions(b, g, i);
		std::chrono::steady_clock::time_point end =
				std::chrono::steady_clock::now();
		auto time =
				std::chrono::duration_cast<std::chrono::microseconds>(end - begin)
						.count();

		int rate = ((float)positions / (float)time) * 1000;

		if (expected == positions) {
			cout << "  " << (i + 1) << ": " << positions << " (" << rate << " n/ms) "
					 << endl;

		} else {
			cout << "X " << (i + 1) << ": " << positions << " != " << expected
					 << endl;
			break;
		}
	}
}

void enumerate(Board& b, Game& g, int depth) {
	int sum = 0;
	for (Move m : g.moves()) {
		b.make(m);
		int positions = 1;
		if (depth) {
			positions = countPositions(b, g, depth - 1);
		}
		sum += positions;
		cout << Print::move(m) << ": " << positions << endl;
		b.undo();
	}

	cout << endl << "Total: " << sum << endl;
}

int main() {
	for (auto test : tests) {
		perft(test.first[0], test.first[1], test.second);
	}

	// Board b;
	// Game g(&b);
	// Parse::board(
	// 		"r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - ", b);
	// b.make(Parse::move("a1b1"));
	// b.undo();
	// cout << endl << Print::board(b) << endl;
	// enumerate(b, g, 1);	 // This depth is 0-based
}
