#pragma once
#include <SFML/Graphics.hpp>

#include "../model/CheckersModel.h"
#include "../visuals/CheckersView.h"
#include "../visuals/UIView.h"
#include "../controller/PlayerController.h"
#include "../controller/AIController.h"
#include "../controller/RandomController.h"


class Game
{
public:
	Game(); // Get the window running
	~Game();

	void Load(); // Load the assets, and base board thing
	void Run(); // Game loop

private:
	void Update();
	void HandleInput();
	void Render();

	const sf::RenderWindow& GetWindow();

private:
	sf::RenderWindow window_;
	sf::Clock clock_;
	float dt_ = 1.f;

	CheckersModel model_;
	CheckersView view_;
	UIView ui_;
	PlayerController p_control_;
	AIController ai_control_;
	RandomController r_control_;
};