#pragma once
#include <SFML/Graphics.hpp>
#include "../utils/Common.h"

class CheckersView
{
public:
	CheckersView();

	void Load();
	void Update();
	void Render(sf::RenderWindow& _window, const BoardState& _board);
private:
	sf::Texture TX_bg_, TX_pcs_; // Background and Pieces
	sf::Sprite background_, black_, white_, black_k_, white_k_;
};
