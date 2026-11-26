#pragma once
#include <SFML/Window.hpp>

class PlayerController
{
public:
	void HandleInput(const sf::Window& _window);

private:
	sf::Vector2i current_mouse_pos_ = { 0, 0 };
};