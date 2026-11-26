#pragma once
#include <array>

enum class Pieces : uint8_t
{
	Blank = 0,
	Black,
	White,
	BlackKing,
	WhiteKing
};

using BoardState = std::array<std::array<Pieces, 8>, 8>;