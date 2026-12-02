#include "Rules.h"
#include "RandomGen.h"
#include "Common.h"

std::vector<Move> Rules::GetLegalMoves(const GameState& _gs)
{
	// Normal moves cannot be taken if there are any capture moves
	std::vector<Move> normal_moves;
	std::vector<Move> capture_moves;
	const BoardState& bs = _gs.board_;

	for (int row = 0; row < 8; row++)
	{
		for (int col = 0; col < 8; col++)
		{
			Piece piece = bs[row][col]; // Piece in the current pos
			if (!Util::IsOwnPiece(piece, _gs.player_)) // If not our piece, skip
				continue;

			// If the current spot is our piece, note its starting location
			Square start(row, col);

			// For all the possible directions any piece could move in the game
			for (const auto& dir : DiagonalMoves)
			{
				// Check if current piece can move in that direction. If not, skip
				if (!Util::CanMoveInDirection(piece, _gs.player_, dir.row_))
					continue;

				// Get a direction, be it top left, bottom right, etc.
				Square destination(row + dir.row_, col + dir.col_);

				// If that next position is not within the possible 
				if (!Util::IsInsideBoard(destination))
					continue;

				// If that adjacent piece is not blank, skip
				if (bs[destination.row_][destination.col_] != Piece::Blank)
					continue;

				Move move;
				move.path_.push_back(start);
				move.path_.push_back(destination);

				normal_moves.push_back(move);
			}

			Move partial_move;

			CheckCaptureJumpChain(bs, _gs.player_, piece, Square(row, col), partial_move, capture_moves);
		}
	}

	if (!capture_moves.empty())
		return capture_moves;

	return normal_moves;
}

Winner Rules::CheckWinner(const GameState& _gs)
{
	// If the current state has 
	if (!GetLegalMoves(_gs).empty())
		return Winner::None;

	if (_gs.player_ == Player::White)
		return Winner::Black;

	return Winner::White;
}

GameState Rules::MakeMove(const GameState& _gs, const Move& _move)
{
	GameState new_state = _gs;
	Square start = _move.path_.front(); // Starting position
	Square destination = _move.path_.back(); // End position

	Piece moving_piece = Util::GetPieceAt(new_state.board_, start); // This piece will be moving
	Util::SetPieceAt(new_state.board_, start, Piece::Blank); // The starting location of that piece is to be removed.

	// Remove the captured Piece
	for (const Square& captured : _move.captured_Piece_)
		Util::SetPieceAt(new_state.board_, captured, Piece::Blank);

	// Promote piece if needed
	if (!Util::IsKing(moving_piece) && destination.row_ == Util::PromotionRow(_gs.player_))
		moving_piece = Util::GetPromotedVersion(moving_piece);

	// Set the piece to its new location
	Util::SetPieceAt(new_state.board_, destination, moving_piece);
	new_state.player_ = Util::GetOpponent(_gs.player_);
	return new_state;
}

void Rules::CheckCaptureJumpChain(const BoardState& _bs, const Player& _player, Piece& _piece, const Square& _curr_square, const Move& _move_so_far, std::vector<Move>& _capture_moves)
{
	bool found_extra_capture = false;

	for (const Direction& dir : DiagonalMoves)
	{
		if (!Util::CanMoveInDirection(_piece, _player, dir.row_))
			continue;

		Square victim_pos(_curr_square.row_ + dir.row_, _curr_square.col_ + dir.col_); // Get the position of the victim piece, which will be taken. This is the piece which is diagonal
		Square landing(_curr_square.row_ + dir.row_ * 2, _curr_square.col_ + dir.col_ * 2); // This is where piece will jump to, so 2x the diagonal

		// Check that where we'd land is within the board, otherwise the other functions will error
		if (!Util::IsInsideBoard(landing))
			continue;

		// Check if we're trying to capture an opponent piece
		if (!Util::IsOppPiece(Util::GetPieceAt(_bs, victim_pos), _player))
			continue;

		// Check if landing zone is occupied
		if (Util::GetPieceAt(_bs, landing) != Piece::Blank)
			continue;

		// Next move is within the board, and can take an enemy, so we've found a possible capture.
		found_extra_capture = true;

		// Piece dead_piece = Util::GetPieceAt(_bs, victim_pos);
		Piece next_piece = _piece;
		bool piece_promoted = false;

		if (!Util::IsKing(_piece) && landing.row_ == Util::PromotionRow(_player))
		{
			piece_promoted = true;
			next_piece = Util::GetPromotedVersion(next_piece);
		}

		BoardState new_board = _bs;

		Util::SetPieceAt(new_board, _curr_square, Piece::Blank); // Remove player's piece from it's starting spot
		Util::SetPieceAt(new_board, victim_pos, Piece::Blank); // Remove opponent piece
		Util::SetPieceAt(new_board, landing, next_piece); // Set the landing to be the new piece

		Move next_move = _move_so_far;

		// Add the starting square
		if (next_move.path_.empty())
			next_move.path_.push_back(_curr_square);

		next_move.path_.push_back(landing);
		next_move.captured_Piece_.push_back(victim_pos);

		if (piece_promoted)
		{
			_capture_moves.push_back(next_move);
			continue;
		}

		CheckCaptureJumpChain(new_board, _player, next_piece, landing, next_move, _capture_moves);
	}

	if (!found_extra_capture && !_move_so_far.captured_Piece_.empty())
		_capture_moves.push_back(_move_so_far);
}
