#pragma once
#include <SFML/Graphics.hpp>
#include "../utils/Common.h"

class Board
{
public:
	void Init();
	void Render(sf::RenderWindow& _window);
	const BoardState& GetBoardState() const;
private:
	void DrawBackground(sf::RenderWindow& _window);

	BoardState board_state_;
};