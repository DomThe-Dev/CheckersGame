#include "Test.h"
#include <fstream>
#include <iostream>
#include <thread>
#include <atomic>
#include "../core/Config.h"

Winner Test::PlayGame(CheckersModel& _model, AIController& _ai, RandomController& _ran, int& _moves)
{
	_model.Init();
	_model.ResetStatistics();

	_moves = 0;

	while (true)
	{
		Winner winner = _model.GetWinner();

		if (winner != Winner::None)
			return winner;

		// If the ai is so stupid, that 500 moves have happened, and there are no winners, just give up
		if (_moves >= 500)
			return Winner::Draw;

		if (_model.GetState().player_ == Player::Black)
			_ai.MakeMove(_model);
		else
			_ran.MakeMove(_model);

		_moves++;
	}
}

SimResult Test::RunSim(int _max_runs, int _max_sims, int _games)
{
	SimResult result;

	result.max_runs = _max_runs;
	result.max_sims = _max_sims;

	CheckersModel model;
	AIController ai;
	RandomController random;

	ai.GetMaxRuns() = _max_runs;
	ai.GetMaxSimAttempts() = _max_sims;


	for (int i = 0; i < _games; i++)
	{
		int moves = 0;
		Winner winner = PlayGame(model, ai, random, moves);
		result.total_moves += moves; // Add the moves from the simulated game
		result.games_played++;

		if (winner == Winner::Black)
			result.black_wins++;
		if (winner == Winner::White)
			result.white_wins++;
		if (winner == Winner::Draw)
			result.draws++;
	}

	return result;
}

std::vector<SimConfig> Test::GenConfigs()
{
	std::vector<SimConfig> configs;

	for (int runs = 0; runs <= Config::MAX_RUNS; runs += Config::RUNS_INCREMENTS)
	{
		for (int sims = 0; sims <= Config::MAX_SIMS; sims += Config::SIMS_INCREMENTS)
		{
			int acRuns = 1;
			int acSims = 1;
			if (sims != 0)
				acSims = sims;
			if (runs != 0)
				acRuns = runs;

			configs.push_back({ acRuns, acSims });
		}
	}

	return configs;
}

void Test::Run()
{
	auto configs = GenConfigs();
	std::vector<SimResult> results;
	SimResult padding = {};
	// Make a space for all the possible results, so the threads can write directly to their index
	for (int i = 0; i < configs.size(); i++)
	{
		results.push_back(padding);
	}

	std::atomic<int> next_sim_index = 0; // This is what the threads will pick from, to pick the right config and spit out the right result to the right index
	std::atomic<int> completed_sims = 0;

	std::vector<std::thread> threads;

	std::cout << "Num of configs: " << configs.size() << "\n";
	std::cout << "Threads being used: " << Config::THREAD_COUNT << "\n";

	for (int i = 0; i < Config::THREAD_COUNT; i++)
	{
		threads.emplace_back([&]()
			{
				while (true)
				{
					int job_index = next_sim_index.fetch_add(1);
					if (job_index >= configs.size())
						break;

					const SimConfig& config = configs[job_index];
					SimResult result = RunSim(config.max_runs, config.max_sims, Config::GAMES_PER_SIM);

					results[job_index] = result;
					int completed = completed_sims.fetch_add(1);

					std::cout << "Completed " << completed << " / " << configs.size() << "\n";
				}
			});
	}

	for (auto& thread : threads)
	{
		thread.join();
	}

	std::cout << "Sims complete" << std::endl;
	SaveResultsToFile(results);
}

void Test::SaveResultsToFile(std::vector<SimResult>& _results)
{
	std::ofstream file("GameResults.csv");

	if (!file.is_open())
	{
		std::cerr << "Cant open file" << std::endl;
		__debugbreak();
		return;
	}

	file << "Max Runs,"
		<< "Max Sims,"
		<< "Games Played,"
		<< "Black Wins,"
		<< "White Wins,"
		<< "Draws,"
		<< "Average Move Count,"
		<< "Black Win Rate,"
		<< "White Win Rate\n";

	for (auto& result : _results)
	{
		float black_win_rate = (static_cast<float>(result.black_wins) / static_cast<float>(result.games_played)) * 100.f;
		float white_win_rate = (static_cast<float>(result.white_wins) / static_cast<float>(result.games_played)) * 100.f;

		file << std::fixed << std::setprecision(2);

		file << result.max_runs << ", "
			<< result.max_sims << ", "
			<< result.games_played << ", "
			<< result.black_wins << ", "
			<< result.white_wins << ", "
			<< result.draws << ", "
			<< result.GetAverageMoves() << ", "
			<< black_win_rate << ", "
			<< white_win_rate << "\n";
	}

	file.close();
	std::cout << "Results saved" << std::endl;
}
