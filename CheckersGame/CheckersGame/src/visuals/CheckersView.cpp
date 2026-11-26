#include "CheckersView.h"
#include <iostream>

CheckersView::CheckersView() :
	background_(TX_bg_),
	black_(TX_pcs_),
	white_(TX_pcs_),
	black_k_(TX_pcs_),
	white_k_(TX_pcs_)
{
}

void CheckersView::Load()
{
	// Load background texture
	if (!TX_bg_.loadFromFile("assets/gfx/Board.png"))
	{
		std::cerr << "[ERROR] CheckersView can't load board texture." << std::endl;

		// Set a default texture, so it can run without crashing?
		sf::Image img(sf::Vector2u(800, 800), sf::Color::Magenta);
		if (!TX_bg_.loadFromImage(img))
			std::cerr << "[ERROR] CheckersView can't load backup background colour ????" << std::endl;
	}
	background_.setTexture(TX_bg_, true);

	// Load pieces texture
	if (!TX_pcs_.loadFromFile("assets/gfx/Checkers.png"))
	{
		std::cerr << "[ERROR] CheckersView can't load checkers texture." << std::endl;

		// Set a default texture, so it can run without crashing?
		sf::Image img(sf::Vector2u(200, 200), sf::Color::Cyan);
		if (!TX_bg_.loadFromImage(img))
			std::cerr << "[ERROR] CheckersView can't load backup checkers texture ????" << std::endl;
	}

	// Set all the textures of the pieces
	black_.setTexture(TX_pcs_, true);
	black_.setTextureRect(sf::IntRect({ 0, 0 }, { 100, 100 }));
	white_.setTexture(TX_pcs_, true);
	white_.setTextureRect(sf::IntRect({ 0, 100 }, { 100, 100 }));
	black_k_.setTexture(TX_pcs_, true);
	black_k_.setTextureRect(sf::IntRect({ 100, 0 }, { 100, 100 }));
	white_k_.setTexture(TX_pcs_, true);
	white_k_.setTextureRect(sf::IntRect({ 100, 100 }, { 100, 100 }));
}

void CheckersView::Update()
{

}

void CheckersView::Render(sf::RenderWindow& _window, const BoardState& _board)
{
	_window.draw(background_);

	for (float i = 0; i < 8; i++)
	{
		for (float j = 0; j < 8; j++)
		{
			// If board spot is blank, continue to next one
			if (_board[j][i] == Pieces::Blank)
				continue;

			if (_board[j][i] == Pieces::Black)
			{
				black_.setPosition({ i * 100, j * 100 });
				_window.draw(black_);
				continue;
			}
			if (_board[j][i] == Pieces::White)
			{
				white_.setPosition({ i * 100, j * 100 });
				_window.draw(white_);
				continue;
			}
			if (_board[j][i] == Pieces::BlackKing)
			{
				black_k_.setPosition({ i * 100, j * 100 });
				_window.draw(black_k_);
				continue;
			}
			if (_board[j][i] == Pieces::WhiteKing)
			{
				white_k_.setPosition({ i * 100, j * 100 });
				_window.draw(white_k_);
				continue;
			}
		}
	}
}