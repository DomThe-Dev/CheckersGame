#pragma once
#include <SFML/Graphics.hpp>
#include "../visuals/Board.h"
#include "../visuals/CheckersView.h"

class Game
{
public:
	Game(unsigned int _width, unsigned int _height);
	~Game();

	void Load();
	void Update();
	void HandleInput();
	void Render();

	const sf::RenderWindow& GetWindow();

private:
	sf::RenderWindow window_;
	sf::CircleShape shape_;

	Board board;
	CheckersView view;
};