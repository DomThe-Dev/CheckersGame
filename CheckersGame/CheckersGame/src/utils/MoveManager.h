#pragma once
#include <vector>
#include "Common.h"

class MoveManager
{
public:
	static MoveManager& GetInstance();

	std::vector<Move> GetLegalMoves(const GameState& _gs) const;
	Winner CheckWinner(GameState _gs) const;
	Player GetOppController(const Player& _p);
	GameState MakeMove(const GameState& _gs, const Move& _move);

private:
	MoveManager() = default;
	MoveManager(const MoveManager&) = delete;
	MoveManager& operator=(const MoveManager&) = delete;

	bool IsOwnPiece(Pieces _piece, Player _player) const;
	bool IsOpponentPiece(Pieces _piece, Player _player) const;
	bool IsKing(Pieces _piece) const;
	bool IsInsideBoard(int _row, int _col) const;
};