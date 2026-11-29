#include "Game.h"
#include <imgui.h>
#include <imgui-SFML.h>

Game::Game()
{
	window_ = sf::RenderWindow(sf::VideoMode({ 1100, 800 }), "Checkers");
    ui_.Init(window_);
    clock_.start();

    ui_.WatchFloat("Time", dt_);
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
        ui_.HandleInput(window_, *event);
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
    sf::Time dt = clock_.restart();
    
    dt_ = dt.asMicroseconds();

    ui_.Update(window_, dt);
}

void Game::Render()
{
    window_.clear();
    view_.Render(window_, model_.GetBoard());

    ui_.Render(window_);
    window_.display();
}

const sf::RenderWindow& Game::GetWindow()
{
    return window_;
}
