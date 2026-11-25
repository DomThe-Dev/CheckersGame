#pragma once
#include <SFML/Graphics.hpp>
#include "../utils/Common.h"

class Board
{
public:
	void Init();

	const BoardState& GetBoard() const;
private:
	BoardState board_state_;
};