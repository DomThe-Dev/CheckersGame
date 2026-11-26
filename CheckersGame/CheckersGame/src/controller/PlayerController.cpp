#include "PlayerController.h"

void PlayerController::HandleInput(const sf::Window& _window)
{
	current_mouse_pos_ = sf::Mouse::getPosition(_window);


}