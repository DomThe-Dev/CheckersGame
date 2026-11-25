#pragma once
#include <SFML/Graphics.hpp>
#include "Board.h"

class CheckersView
{
public:
	CheckersView(Board& _board);

	void Load();
	void Update();
	void Render(sf::RenderWindow& _window);
	bool Unload();
private:
	sf::Texture TX_bg_, TX_pcs_;
	sf::Sprite background_, black_, white_, black_k_, white_k_;

	Board& board_;
};
