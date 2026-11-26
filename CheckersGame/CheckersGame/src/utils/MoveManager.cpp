#include "MoveManager.h"

std::pair<Pieces, Pieces> MoveManager::GetOpponentPiece(Player _player)
{
	if (_player == Player::Black)
		return { Pieces::White, Pieces::WhiteKing };

	return { Pieces::Black, Pieces::BlackKing };
}

std::pair<Pieces, Pieces> MoveManager::GetOwnPiece(Player _player)
{
	if (_player == Player::White)
		return { Pieces::White, Pieces::WhiteKing };

	return { Pieces::Black, Pieces::BlackKing };
}
