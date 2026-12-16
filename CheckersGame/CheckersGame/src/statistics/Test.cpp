#include "Test.h"
#include <fstream>
#include <iostream>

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

SimResult Test::RunSim(CheckersModel& _model, AIController& _ai, RandomController& _ran, int _max_runs, int _max_sims, int _games)
{
	SimResult result;

	result.max_runs = _max_runs;
	result.max_sims = _max_sims;

	_ai.GetMaxRuns() = _max_runs;
	_ai.GetMaxSimAttempts() = _max_sims;

	for (int i = 0; i < _games; i++)
	{
		int moves = 0;
		Winner winner = PlayGame(_model, _ai, _ran, moves);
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

void Test::SaveResultsToFile(std::vector<SimResult>& _results)
{
	std::ofstream file("example.csv");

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
