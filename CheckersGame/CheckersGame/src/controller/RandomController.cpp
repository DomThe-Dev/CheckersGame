#include "RandomController.h"
#include "../utils/RandomGen.h"

void RandomController::MakeMove(CheckersModel& _cs)
{
	auto legal_moves = _cs.GetLegalMoves();

	if (legal_moves.empty())
		return;

	int move_number = RandomGen::GetInstance().Random(static_cast<int>(legal_moves.size()));

	_cs.MakeMove(legal_moves[move_number]);
}
