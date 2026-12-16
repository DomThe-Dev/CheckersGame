#include "CheckersModel.h"
#include "../utils/Rules.h"

void CheckersModel::Init()
{
	game_state_ = {};
	game_state_.player_ = Player::White;
	move_count = 0;

	// Set the board up, so all the Piece are in their starting positions
	for (size_t row = 0; row < 8; row++)
	{
		for (size_t col = 0; col < 8; col++)
		{
			if ((col + row) % 2 == 1)
			{
				if (row < 3)
					game_state_.board_[row][col] = Piece::Black;
				else if (row >= 5)
					game_state_.board_[row][col] = Piece::White;
			}
			else
			{
				game_state_.board_[row][col] = Piece::Blank;
			}
		}
	}

	RefreshLegalMoves();
}

bool CheckersModel::MakeMove(const Move& _move)
{
	// If invalid move, leave
	if (_move.path_.size() < 2)
		return false;

	// If proposed move is not a legal one, leave
	if (std::find(legal_moves_.begin(), legal_moves_.end(), _move) == legal_moves_.end())
		return false;

	// If move doesn't have start and end, pass. Something mustv'e gone terribly wrong
	if (_move.path_.size() < 2)
		return false;

	game_state_ = Rules::MakeMove(game_state_, _move);
	move_count++;
	total_moves++;

	average = total_moves / total_runs;
	RefreshLegalMoves();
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

const std::vector<Move>& CheckersModel::GetLegalMoves() const
{
	return legal_moves_;
}

void CheckersModel::ResetStatistics()
{
	move_count = 0.f;
	total_runs = 1.f;
	total_moves = 0.f;
	average = 0.f;
	wins_black = 0;
	wins_white = 0;
}

Winner CheckersModel::GetWinner()
{
	if (!legal_moves_.empty())
		return Winner::None;

	if (game_state_.player_ == Player::Black)
	{
		wins_white++;
		return Winner::White;
	}

	wins_black++;
	return Winner::Black;
}

void CheckersModel::RefreshLegalMoves()
{
	legal_moves_ = Rules::GetLegalMoves(game_state_);
}
