#include "MoveManager.h"
#include "RandomGen.h"

MoveManager& MoveManager::GetInstance()
{
	static MoveManager instance;
	return instance;
}

std::vector<Move> MoveManager::GetLegalMoves(const GameState& _gs) const
{
	// Normal moves cannot be taken if there are any capture moves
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

					if (bs[adj_row][adj_col] != Pieces::Blank)
						continue;

					Move move;
					Square sq = { row, col };
					move.path_.push_back(sq);
					Square sq1 = { adj_row, adj_col };
					move.path_.push_back(sq1);

					normal_moves.push_back(move);
				}
			}
			Move partial_move;
			Square starting_square = { row, col };

			CheckCaptureJumpChain(bs, _gs.player_, piece, starting_square, partial_move, capture_moves);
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

void MoveManager::CheckCaptureJumpChain(const BoardState& _bs, const Player& _player, Pieces& _piece, const Square& _curr_square, const Move& _move_so_far, std::vector<Move>& _capture_moves) const
{
	bool found_extra_capture = false;

	int forward_dir = 1; // 1 is downward in the array. This is black's default direction.

	// If the piece is white, then the move forward is -1, which is up in the array
	if (_player == Player::White)
		forward_dir = -1; 

	// Default pieces can only move forward, if the piece is a king, then the opposite way is possible too.
	int possible_movements[2] = { forward_dir, -forward_dir };
	int num_dirs = 1; // 1 if the piece can only move forwards, 2 if the piece is a king and can move both directions

	if (IsKing(_piece))
		num_dirs = 2;

	for (int i = 0; i < num_dirs; i++)
	{
		// The way to move the row pos this time
		int row_dir = possible_movements[i];

		// Left and right diagonals
		for (int col_dir = -1; col_dir <= 1; col_dir += 2)
		{
			int adj_row = _curr_square.row_ + row_dir;
			int adj_col = _curr_square.col_ + col_dir;

			// If that next spot is out the board, skip
			if (!IsInsideBoard(adj_row, adj_col))
				continue;

			// If there is no opponent on that spot, skip
			if (!IsOpponentPiece(_bs[adj_row][adj_col], _player))
				continue;

			int landing_row = _curr_square.row_ + (row_dir * 2);
			int landing_col = _curr_square.col_ + (col_dir * 2);

			// If that next spot is out the board, skip
			if (!IsInsideBoard(landing_row, landing_col))
				continue;

			// Landing place must be empty
			if (_bs[landing_row][landing_col] != Pieces::Blank)
				continue;

			found_extra_capture = true;

			BoardState new_board = _bs;
			// Remove player's piece from it's starting spot
			new_board[_curr_square.row_][_curr_square.col_] = Pieces::Blank;
			// Remove opponent piece
			new_board[adj_row][adj_col] = Pieces::Blank;

			// If piece is promoted to king, stop chain
			Pieces next_piece = _piece;
			bool promoted = false;

			if (_piece == Pieces::Black && landing_row == 7)
			{
				next_piece = Pieces::BlackKing;
				promoted = true;
			}
			else if (_piece == Pieces::White && landing_row == 0)
			{
				next_piece = Pieces::WhiteKing;
				promoted = true;
			}

			new_board[landing_row][landing_col] = next_piece;

			Move next_move = _move_so_far;

			// Add the starting square
			if (next_move.path_.empty())
				next_move.path_.push_back(_curr_square);

			Square landing = { landing_row, landing_col };
			Square captured = { adj_row, adj_col };

			next_move.path_.push_back(landing);
			next_move.captured_pieces_.push_back(captured);

			if (promoted)
			{
				_capture_moves.push_back(next_move);
				continue;
			}

			CheckCaptureJumpChain(new_board, _player, next_piece, landing, next_move, _capture_moves);
		}
	}

	if (!found_extra_capture && !_move_so_far.captured_pieces_.empty())
	{
		_capture_moves.push_back(_move_so_far);
	}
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
