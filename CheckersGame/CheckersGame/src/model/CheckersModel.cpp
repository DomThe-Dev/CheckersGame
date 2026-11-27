#include "CheckersModel.h"
#include "../utils/MoveManager.h"

void CheckersModel::Init()
{
	game_state_ = {};
	game_state_.player_ = Player::White;

	// Set the board up, so all the pieces are in their starting positions
	for (size_t row = 0; row < 8; row++)
	{
		for (size_t col = 0; col < 8; col++)
		{
			if ((col + row) % 2 == 1)
			{
				if (row < 3)
					game_state_.board_[row][col] = Pieces::Black;
				else if (row >= 5)
					game_state_.board_[row][col] = Pieces::White;
			}
			else
			{
				game_state_.board_[row][col] = Pieces::Blank;
			}
		}
	}
}

bool CheckersModel::MakeMove(const Move& _move)
{
	std::vector<Move> legal_moves = GetLegalMoves();

	auto it = std::find(legal_moves.begin(), legal_moves.end(), _move);

	// If move does not exist, pass
	if (it == legal_moves.end())
		return false;

	// If move doesn't have start and end, pass. Something mustv'e gone terribly wrong
	if (_move.path_.size() < 2)
		return false;

	game_state_ = MoveManager::GetInstance().MakeMove(game_state_, _move);
	return true;
}

const GameState& CheckersModel::GetState() const
{
	return game_state_;
}

const BoardState& CheckersModel::GetBoard() const
{
	return game_state_.board_;
}

std::vector<Move> CheckersModel::GetLegalMoves() const
{
	return MoveManager::GetInstance().GetLegalMoves(game_state_);
}