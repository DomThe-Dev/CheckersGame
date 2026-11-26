#include "CheckersModel.h"
#include <iostream>

void CheckersModel::Init()
{
	// Set the board up, so all the pieces are in their starting positions
	for (size_t row = 0; row < 8; row++)
	{
		for (size_t col = 0; col < 8; col++)
		{
			if ((col + row) % 2 == 1)
			{
				if (row < 3)
					board_state_[row][col] = Pieces::Black;
				else if (row >= 5)
					board_state_[row][col] = Pieces::White;
			}
			else
			{
				board_state_[row][col] = Pieces::Blank;
			}
		}
	}
}

const BoardState& CheckersModel::GetBoard() const
{
	return board_state_;
}

std::vector<Move> CheckersModel::GetLegalMoves() const
{
	std::vector<Move> possible_moves_;

	return std::vector<Move>();
}
