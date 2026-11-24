#include "Board.h"
#include <iostream>

void Board::Init()
{
	for (size_t row = 0; row < 8; row++)
	{
		for (size_t col = 0; col < 8; col++)
		{
			if ((col + row) % 2 == 1)
			{
				if (row < 3)
					board_state_[row][col] = Pieces::Black;
				else if (row >= 5)
					board_state_[row][col] = Pieces::White;
			}
			else
			{
				board_state_[row][col] = Pieces::Blank;
			}
		}
	}

	for (size_t row = 0; row < 8; row++)
	{
		for (size_t col = 0; col < 8; col++)
		{
			std::cout << board_state_[row][col] << " ";
		}
		std::cout << "\n";
	}
	std::cout << std::endl;
}

void Board::Render(sf::RenderWindow& _window)
{
	DrawBackground(_window);
}

void Board::DrawBackground(sf::RenderWindow& _window)
{
	sf::RectangleShape white({100.f, 100.f});
	white.setFillColor(sf::Color::White);
	sf::RectangleShape black({100.f, 100.f});
	white.setFillColor(sf::Color::Blue);

	for (float i = 0; i < 8; i++)
	{
		for (float j = 0; j < 8; j++)
		{
			if (fmod(i + j, 2) == 1)
			{
				white.setPosition({ i * 100, j * 100 });
				_window.draw(white);
			}
			else
			{
				black.setPosition({ i * 100, j * 100 });
				_window.draw(black);
			}
		}
	}

}
