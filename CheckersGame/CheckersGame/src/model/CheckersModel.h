#pragma once
#include <SFML/Graphics.hpp>
#include "../utils/Common.h"

class CheckersModel
{
public:
	void Init();

	const BoardState& GetBoard() const;
private:
	BoardState board_state_;
	bool is_player_turn_ = true;
};