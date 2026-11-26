#pragma once
#include <vector>
#include "Common.h"

class MoveManager
{
public:
	std::vector<Move> GetLegalMoves(const GameState& _gs)
	{
		std::vector<Move> legal_moves;
		const BoardState& bs = _gs.board_;

		// White can move Top Left (-1, -1) or Top Right (-1, +1)
		// Black can move Bottom Left (+1, -1) or Bottom Right (+1, +1)
		// For now, Left and right will be seen from the POV of the player, so even if black is technically to the left, it counts as to the right
		int dir = -1; // Default is white, which will be up, meaning -1

		if (_gs.player_ == Player::Black)
			dir = 1;
		
		for (int row = 0; row < 8; row++)
		{
			for (int col = 0; col < 8; col++)
			{
				// Left first
				int targetRow = row + dir;
				int targetCol = col + dir;

				if (IsInsideBoard(targetRow, targetCol))
				{

				}

				// Right side
				targetCol = col - dir;
				if (IsInsideBoard(targetRow, targetCol))
				{

				}
			}
		}
	}

private:
	bool IsOwnPiece(Pieces _piece, Player _player)
	{
		if (_player == Player::White)
			if (_piece == Pieces::White || _piece == Pieces::WhiteKing)
				return true;

		if (_player == Player::Black)
			if (_piece == Pieces::Black || _piece == Pieces::BlackKing)
				return true;
	};

	bool IsOpponentPiece(Pieces _piece, Player _player)
	{
		if (_player == Player::Black)
			if (_piece == Pieces::White || _piece == Pieces::WhiteKing)
				return true;

		if (_player == Player::White)
			if (_piece == Pieces::Black || _piece == Pieces::BlackKing)
				return true;
	};

	bool IsKing(Pieces _piece)
	{
		if (_piece == Pieces::WhiteKing || _piece == Pieces::BlackKing)
			return true;
	};

	bool IsInsideBoard(int _row, int _col)
	{
		if (_row < 0 || _col < 0 || _row > 7 || _col > 7)
			return false;
	}

	std::pair<Pieces, Pieces> GetOpponentPiece(Player _player);
	std::pair<Pieces, Pieces> GetOwnPiece(Player _player);
};