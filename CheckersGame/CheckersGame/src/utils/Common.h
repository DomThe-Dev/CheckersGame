#pragma once
#include <array>

using BoardState = std::array<std::array<int, 8>, 8>;

enum Pieces
{
	Blank = 0,
	Black,
	White,
	BlackKing,
	WhiteKing
};