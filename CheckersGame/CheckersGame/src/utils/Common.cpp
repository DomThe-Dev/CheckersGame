#include "Common.h"

bool Util::IsKing(const Piece& _p)
{
	if (_p == Piece::BlackKing || _p == Piece::WhiteKing)
		return true;

	return false;
}

bool Util::IsBlack(const Piece& _p)
{
	if (_p == Piece::Black || _p == Piece::BlackKing)
		return true;

	return false;
}

bool Util::IsWhite(const Piece& _p)
{
	if (_p == Piece::White || _p == Piece::WhiteKing)
		return true;

	return false;
}

Player Util::GetOpponent(const Player& _p)
{
	if (_p == Player::Black)
		return Player::White;
	if (_p == Player::White)
		return Player::Black;
}

int Util::GetForwardDir(const Player& _p)
{
	// If black, the piece moves downward in the array, which is +1
	if (_p == Player::Black)
		return 1;

	// If white, the piece moves up the array, meaning -1
	return -1;
}

int Util::PromotionRow(const Player& _p)
{
	// Black promotes at the last row, which is index 7
	if (_p == Player::Black)
		return 7;

	// Otherwise white, which is at row 0
	return 0;
}

bool Util::IsOwnPiece(const Piece& _piece, const Player& _self)
{
	if (_self == Player::Black)
		return IsBlack(_piece);
	else
		return IsWhite(_piece);
}

bool Util::IsOppPiece(const Piece& _piece, const Player& _self)
{
	return IsOwnPiece(_piece, GetOpponent(_self));
}

Piece Util::GetPromotedVersion(const Piece& _p)
{
	if (_p == Piece::Black)
		return Piece::BlackKing;
	if (_p == Piece::White)
		return Piece::WhiteKing;

	// Only other thing it could be is blank, so just return blank?
	return _p;
}

bool Util::IsInsideBoard(const Square& _square)
{
	if (_square.row_ >= 0 && _square.row_ < 8 && _square.col_ >= 0 && _square.col_ < 8)
		return true;

	return false;
}

bool Util::CanMoveInDirection(const Piece& _piece, const Player& _player, const int& _row_dir)
{
	// Kings can move in any direction
	if (IsKing(_piece))
		return true;

	// If the proposed direction is the same as the one the player can go in, all good
	if (_row_dir == GetForwardDir(_player))
		return true;

	return false;
}

Piece Util::GetPieceAt(const BoardState& _bs, const Square& _square)
{
	return _bs.at(_square.row_).at(_square.col_);
}

void Util::SetPieceAt(BoardState& _bs, const Square& _square, const Piece& _piece)
{
	_bs.at(_square.row_).at(_square.col_) = _piece;
}

