#include "Game.h"

Game::Game(unsigned int _width, unsigned  int _height)
{
	window_ = sf::RenderWindow(sf::VideoMode({ _width, _height }), "Checkers");

    board.Init();
}

Game::~Game()
{
}

void Game::HandleInput()
{
    while (const std::optional event = window_.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
            window_.close();
    }
}

void Game::Render()
{
    window_.clear();
    board.Render(window_);
    window_.display();
}

const sf::RenderWindow& Game::GetWindow()
{
    return window_;
}
