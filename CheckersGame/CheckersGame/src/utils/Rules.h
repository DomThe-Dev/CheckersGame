#pragma once
#include <vector>
#include "Common.h"

namespace Rules
{
	std::vector<Move> GetLegalMoves(const GameState& _gs);
	Winner CheckWinner(const GameState& _gs); // Run this at the start of the turn. If the current player has no moves, they don't play, and a winner is announced.
	GameState MakeMove(const GameState& _gs, const Move& _move);
	void CheckCaptureJumpChain(const BoardState& _bs, const Player& _player, Piece& _piece, const Square& _curr_square, const Move& _move_so_far, std::vector<Move>& _capture_moves);
};