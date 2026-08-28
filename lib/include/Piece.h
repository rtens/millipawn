#pragma once

#include <cstdint>

namespace Chess {

typedef uint8_t Piece;
const Piece Empty = 0;

enum Type : uint8_t {
	Nobody = 0,
	King = 1,
	Queen = 2,
	Bishop = 3,
	Knight = 4,
	Rook = 5,
	Pawn = 6,
};

enum Color : uint8_t {
	White = 8,
	Black = 16,
};

inline Piece piece(Type t, Color c) { return ((uint8_t)t) | ((uint8_t)c); }
inline Color color(Piece p) { return (Color)(p & 24); }
inline Color other(Color c) { return (Color)(c ^ 24); }
inline Type type(Piece p) { return (Type)(p & 7); }

}	 // namespace Chess