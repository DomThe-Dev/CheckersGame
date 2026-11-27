#include "Game.h"

Game::Game()
{
	window_ = sf::RenderWindow(sf::VideoMode({ 800, 800 }), "Checkers");
}

Game::~Game()
{
}

void Game::Load()
{
    model_.Init();
    view_.Load();
}

void Game::Run()
{
    while (window_.isOpen())
    {
        HandleInput();
        Update();
        Render();
    }
}

void Game::HandleInput()
{
    while (const std::optional event = window_.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
            window_.close();

        // Only play when it is the player's turn
        if (model_.GetState().player_ == Player::White)
            p_control_.HandleEvent(*event, window_, model_);

        if (model_.GetState().player_ == Player::Black)
            ai_control_.MakeMove(model_);
    }
}

void Game::Update()
{
}

void Game::Render()
{
    window_.clear();
    view_.Render(window_, model_.GetBoard());
    window_.display();
}

const sf::RenderWindow& Game::GetWindow()
{
    return window_;
}
