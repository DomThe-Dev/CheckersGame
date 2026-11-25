#pragma once
#include <SFML/Graphics.hpp>

class CheckersView
{
public:
	bool Load();
	bool Update();
	bool Render();
	bool Unload();
private:
	sf::Texture board_;
};
