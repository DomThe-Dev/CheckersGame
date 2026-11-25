#pragma once
#include <SFML/Graphics.hpp>
#include "../model/CheckersModel.h"
#include "../visuals/CheckersView.h"

class Game
{
public:
	Game();
	~Game();

	void Load();
	void Run();

private:
	void Update();
	void HandleInput();
	void Render();

	const sf::RenderWindow& GetWindow();

private:
	sf::RenderWindow window_;

	CheckersModel model_;
	CheckersView view_;
};