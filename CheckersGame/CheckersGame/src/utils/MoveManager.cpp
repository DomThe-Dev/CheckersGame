#include "MoveManager.h"
#include "RandomGen.h"

MoveManager& MoveManager::GetInstance()
{
	static MoveManager instance;
	return instance;
}

std::vector<Move> MoveManager::GetLegalMoves(const GameState& _gs) const
{
	std::vector<Move> normal_moves;
	std::vector<Move> capture_moves;

	const BoardState& bs = _gs.board_;

	// Default to black, they move down, which is +1 in array
	int dir = 1;

	// If player white, they move up, which is -1 in array
	if (_gs.player_ == Player::White)
		dir = -1;

	for (int row = 0; row < 8; row++)
	{
		for (int col = 0; col < 8; col++)
		{
			Pieces piece = bs[row][col]; // Piece in the current pos

			// If not our piece, skip
			if (!IsOwnPiece(piece, _gs.player_))
				continue;

			// First dir is for every piece, use second dir if piece is a king
			int row_dirs[2] = {dir, -dir};

			// By default, check only forward of piece
			int num_dirs = 1;

			// If the piece is a king, check both up and down for the piece
			if (IsKing(piece))
				num_dirs = 2;

			for (int i = 0; i < num_dirs; i++)
			{
				// The way to move the row pos this time
				int row_dir = row_dirs[i];

				for (int col_dir = -1; col_dir <= 1; col_dir += 2)
				{
					int adj_row = row + row_dir;
					int adj_col = col + col_dir;

					if (!IsInsideBoard(adj_row, adj_col))
						continue;

					// Is that square empty
					if (bs[adj_row][adj_col] == Pieces::Blank)
					{
						Move move;
						Square start = { row, col };
						Square destination = { adj_row, adj_col };
						move.path_.push_back(start);
						move.path_.push_back(destination);

						normal_moves.push_back(move);
					}
					else if (IsOpponentPiece(bs[adj_row][adj_col], _gs.player_)) // Check if it can take a piece
					{
						int landing_row = row + (row_dir * 2);
						int landing_col = col + (col_dir * 2);

						if (!IsInsideBoard(landing_row, landing_col))
							continue;

						// If landing space occupied
						if (bs[landing_row][landing_col] != Pieces::Blank)
							continue;

						Move move;
						Square start = { row, col };
						Square destination = { landing_row, landing_col };
						move.path_.push_back(start);
						move.path_.push_back(destination);

						// The piece that was captured
						Square sq = { adj_row, adj_col };
						move.captured_pieces_.push_back(sq);
						capture_moves.push_back(move);
					}
				}
			}
		}
	}

	if (!capture_moves.empty())
		return capture_moves;

	return normal_moves;
}

Winner MoveManager::CheckWinner(GameState _gs) const
{
	// Check if the player has moves first, as they are most likely to lose
	_gs.player_ = Player::White;
	if (GetLegalMoves(_gs).empty())
		return Winner::Black;

	// If here, white has some moves they can do, so check if black has any
	_gs.player_ = Player::Black;
	if (GetLegalMoves(_gs).empty())
		return Winner::White;

	return Winner::None;
}

Player MoveManager::GetOppController(const Player& p)
{
	if (p == Player::Black)
		return Player::White;

	return Player::Black;
}

GameState MoveManager::MakeMove(const GameState& _gs, const Move& _move)
{
	GameState new_state = _gs;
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

	new_state.player_ = GetOppController(_gs.player_);

	return new_state;
}

bool MoveManager::IsOwnPiece(Pieces _piece, Player _player) const
{
	if (_player == Player::White)
		if (_piece == Pieces::White || _piece == Pieces::WhiteKing)
			return true;

	if (_player == Player::Black)
		if (_piece == Pieces::Black || _piece == Pieces::BlackKing)
			return true;
	
	return false;
}

bool MoveManager::IsOpponentPiece(Pieces _piece, Player _player) const
{
	if (_player == Player::Black)
		if (_piece == Pieces::White || _piece == Pieces::WhiteKing)
			return true;

	if (_player == Player::White)
		if (_piece == Pieces::Black || _piece == Pieces::BlackKing)
			return true;

	return false;
}

bool MoveManager::IsKing(Pieces _piece) const
{
	if (_piece == Pieces::WhiteKing || _piece == Pieces::BlackKing)
		return true;

	return false;
}

bool MoveManager::IsInsideBoard(int _row, int _col) const
{
	if (_row >= 0 && _row < 8 && _col >= 0 && _col < 8)
		return true;

	return false;
}
