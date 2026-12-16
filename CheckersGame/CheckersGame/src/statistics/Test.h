#pragma once

#include <vector>

#include "../utils/Common.h"
#include "../model/CheckersModel.h"
#include "../controller/AIController.h"
#include "../controller/RandomController.h"

struct SimResult
{
	int max_runs = 0;
	int max_sims = 0;

	int black_wins = 0;
	int white_wins = 0;
	int draws = 0;
	int games_played = 0;

	int total_moves = 0;

	float GetAverageMoves()
	{
		if (games_played == 0)
			return 0.f;

		return total_moves / games_played;
	}
};

struct SimConfig
{
	int max_runs = 0;
	int max_sims = 0;
};

namespace Test
{
	Winner PlayGame(CheckersModel& _model, AIController& _ai, RandomController& _ran, int& _moves);
	SimResult RunSim(int _max_runs, int _max_sims, int _games);
	std::vector<SimConfig> GenConfigs();

	void Run(int _games_per_sim, int _threads);

	void SaveResultsToFile(std::vector<SimResult>& _results);
};