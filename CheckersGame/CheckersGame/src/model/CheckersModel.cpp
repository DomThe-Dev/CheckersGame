#include "CheckersModel.h"
#include <iostream>

void CheckersModel::Init()
{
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

	for (size_t row = 0; row < 8; row++)
	{
		for (size_t col = 0; col < 8; col++)
		{
			std::cout << board_state_[row][col] << " ";
		}
		std::cout << "\n";
	}
	std::cout << std::endl;
}

const BoardState& CheckersModel::GetBoard() const
{
	return board_state_;
}