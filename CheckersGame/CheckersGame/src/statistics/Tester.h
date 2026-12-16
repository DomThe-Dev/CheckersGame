#pragma once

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

class Tester
{
};