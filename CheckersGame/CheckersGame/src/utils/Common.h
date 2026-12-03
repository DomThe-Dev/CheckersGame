#pragma once
#include <array>
#include <vector>
#include <algorithm>
#include <cstdint>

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
	White,
	Draw
};

using BoardState = std::array<std::array<Piece, 8>, 8>; // Board can only be 8x8

struct GameState
{
	BoardState board_ = {}; // The current board state on this turn
	Player player_ = Player::White; // The current player active on this turn
};

struct Square
{
	uint8_t row_ = 0;
	uint8_t col_ = 0;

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

struct Direction
{
	std::int8_t row_ = 0;
	std::int8_t col_ = 0;

	Direction(int _row, int _col)
	{
		row_ = static_cast<std::int8_t>(_row);
		col_ = static_cast<std::int8_t>(_col);
	}
};

// All the possible directions a piece could take. First 2 are top left and top right, last 2 are bottom left and bottom right
const std::array<Direction, 4> DiagonalMoves = { Direction(-1, -1), Direction(1, -1), Direction(-1, 1), Direction(1, 1) };

namespace Util
{
	bool IsKing(const Piece& _p);
	bool IsBlack(const Piece& _p);
	bool IsWhite(const Piece& _p);
	int GetForwardDir(const Player& _p); // Can't have it be piece. Piece could be blank, and if king, there's multiple directions.

	Player GetOpponent(const Player& _p);
	int PromotionRow(const Player& _p);

	bool IsOwnPiece(const Piece& _piece, const Player& _self);
	bool IsOppPiece(const Piece& _piece, const Player& _self);

	Piece GetPromotedVersion(const Piece& _p);
	bool IsInsideBoard(const Square& _square);

	bool CanMoveInDirection(const Piece& _piece, const Player& _player, const int& _row_dir); // Check if this piece, with this player, can move in this direction
	Piece GetPieceAt(const BoardState& _bs, const Square& _square);
	void SetPieceAt(BoardState& _bs, const Square& _square, const Piece& _piece);
}