#include "Game.h"
#include <imgui.h>
#include <imgui-SFML.h>
#include "../statistics/Test.h"

Game::Game()
{
	window_ = sf::RenderWindow(sf::VideoMode({ 1100, 800 }), "Checkers");
    ui_.Init(window_);
    clock_.start();

    ui_.WatchFloat("Time", dt_);
    ui_.AddButton("Reset Board", [&]() {model_.Init(); model_.GetTotalRuns()++; });
    ui_.AddButton("Reset Sim", [&]() {model_.Init(); model_.ResetStatistics(); });
    ui_.AddIntSlider("Max Runs", ai_control_.GetMaxRuns(), 1, 1000);
    ui_.AddIntSlider("Max Sims", ai_control_.GetMaxSimAttempts(), 1, 1000);
    ui_.AddFloatSlider("Exloration Parameter", ai_control_.GetExplorationParameter(), 0.f, 2.f);
    ui_.WatchFloat("Move Count", model_.GetMoveCount());
    ui_.WatchFloat("Average Moves Needed", model_.GetAverage());
    ui_.WatchInt("Black Wins", model_.GetBlackWins());
    ui_.WatchInt("White Wins", model_.GetWhiteWins());

    ui_.AddWidget([&]() {
        for (const auto& stat : ai_control_.GetNodeStats())
        {
            ImGui::Text("Visits: %d, Winrate: %.2f", stat.visits_, stat.win_rate_ * 100);
        }
        });
}

Game::~Game()
{
}

void Game::Load()
{
    model_.Init();
    view_.Load();

    std::vector<SimResult> all_results;

    for (int runs = 0; runs <= 500; runs += 10)
    {
        for (int sims = 0; sims <= 200; sims += 10)
        {
            int acRuns = 1;
            int acSims = 1;
            if (sims != 0)
                acSims = sims;
            if (runs != 0)
                acRuns = runs;

            all_results.push_back(Test::RunSim(model_, ai_control_, r_control_, acRuns, acSims, 150));
        }
    }
    Test::SaveResultsToFile(all_results);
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
        //if (model_.GetState().player_ == Player::White)
            //p_control_.HandleEvent(*event, window_, model_);
            //r_control_.MakeMove(model_);

        
    }
}

void Game::Update()
{
    sf::Time dt = clock_.restart();
    
    dt_ = static_cast<float>(dt.asMicroseconds());

    ui_.Update(window_, dt);

    //if (model_.GetWinner() != Winner::None)
    //{
    //    model_.Init(); 
    //    model_.GetTotalRuns()++;
    //}

    //// Only play when it is the player's turn
    //if (model_.GetState().player_ == Player::White)
    //    r_control_.MakeMove(model_);
    ////p_control_.HandleEvent(*event, window_, model_);

    //if (model_.GetState().player_ == Player::Black)
    //    ai_control_.MakeMove(model_);
    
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
