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

	GameState new_state = game_state_;
	Square start = _move.path_.front();
	Square destination = _move.path_.back();

	// What piece to move
	Pieces moving_piece = new_state.board_[start.row_][start.col_];

	// Clear the old location
	new_state.board_[start.row_][start.col_] = Pieces::Blank;

	// Remove the captured pieces
	for (const Square& captured : _move.captured_pieces_)
	{
		new_state.board_[captured.row_][captured.col_] = Pieces::Blank;
	}

	// Promote piece if needed
	if (moving_piece == Pieces::Black && destination.row_ == 7)
	{
		moving_piece = Pieces::BlackKing;
	}
	else if (moving_piece == Pieces::White && destination.row_ == 0)
	{
		moving_piece = Pieces::WhiteKing;
	}

	// Set the piece to its new location
	new_state.board_[destination.row_][destination.col_] = moving_piece;

	if (game_state_.player_ == Player::White)
		new_state.player_ = Player::Black;
	if (game_state_.player_ == Player::Black)
		new_state.player_ = Player::White;

	game_state_ = new_state;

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