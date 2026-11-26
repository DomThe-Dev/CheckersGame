#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "../utils/Common.h"

class CheckersModel
{
public:
	void Init();

	const BoardState& GetBoard() const;
	std::vector<Move> GetLegalMoves() const;

private:
	BoardState board_state_;
	bool is_player_turn_ = true;
};