#pragma once
#include <array>
#include <algorithm>

enum class Piece : uint8_t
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

enum class Winner : uint8_t
{
	None = 0,
	Black,
	White
};

// Borad can only ever by 8x8
using BoardState = std::array<std::array<Piece, 8>, 8>;

struct GameState
{
	BoardState board_; // The current board state on this turn
	Player player_; // The current player active on this turn
};

struct Square
{
	uint8_t row_;
	uint8_t col_;

	Square() = default;

	Square(int _row, int _col)
	{
		row_ = static_cast<uint8_t>(_row);
		col_ = static_cast<uint8_t>(_col);
	}

	bool operator==(const Square& other) const
	{
		return row_ == other.row_ && col_ == other.col_;
	}
};

struct Move
{
	std::vector<Square> path_;
	std::vector<Square> captured_Piece_;

	bool operator==(const Move& other) const
	{
		return path_ == other.path_ && captured_Piece_ == other.captured_Piece_;
	}
};