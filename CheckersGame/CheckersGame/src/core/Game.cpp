#include "Game.h"
#include <imgui.h>
#include <imgui-SFML.h>

Game::Game()
{
	window_ = sf::RenderWindow(sf::VideoMode({ 800, 800 }), "Checkers");
    ImGui::SFML::Init(window_);
    clock_.start();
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
        ImGui::SFML::ProcessEvent(window_, *event);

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
    
    ImGui::SFML::Update(window_, dt);
}

void Game::Render()
{
    ImGui::ShowDemoWindow();

    ImGui::Begin("Hello, world!");
    ImGui::Button("Look at this pretty button");
    ImGui::End();

    window_.clear();
    view_.Render(window_, model_.GetBoard());

    ImGui::SFML::Render(window_);
    window_.display();
}

const sf::RenderWindow& Game::GetWindow()
{
    return window_;
}
