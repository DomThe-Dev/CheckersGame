#pragma once
#include <array>
#include <algorithm>

enum class Pieces : uint8_t
{
	Blank = 0,
	Black,
	White,
	BlackKing,
	WhiteKing
};

enum class Player : uint8_t
{
	Black = 0,
	White
};

enum class End : uint8_t
{
	Normal = 0,
	AIWin,
	PlayerWin
};

using BoardState = std::array<std::array<Pieces, 8>, 8>;

struct GameState
{
	BoardState board_; // The current board state on this turn
	Player player_; // The current player active on this turn
};

struct Square
{
	uint8_t row_;
	uint8_t col_;

	bool operator==(const Square& other) const
	{
		return row_ == other.row_ && col_ == other.col_;
	}
};

struct Move
{
	std::vector<Square> path_;
	std::vector<Square> captured_pieces_;

	bool operator==(const Move& other) const
	{
		return path_ == other.path_ && captured_pieces_ == other.captured_pieces_;
	}
};