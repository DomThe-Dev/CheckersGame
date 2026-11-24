#pragma once
#include <SFML/Graphics.hpp>

class Board
{
public:
	void Init();
	void Render(sf::RenderWindow& _window);
private:
	void DrawBackground(sf::RenderWindow& _window);

	enum Pieces
	{
		Blank = 0,
		Black,
		White,
		BlackKing,
		WhiteKing
	};

	int board_state_[8][8];
};