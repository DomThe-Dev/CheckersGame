#pragma once

namespace Config
{
	enum class Mode : uint8_t
	{
		Manual = 0, // you play manually, against black
		Displayed_Play, // White is random moves, and black plays against that
		Mass_Simulation // Simulate the game using the threads, and export the results to a csv
	};

	constexpr int SEED = 0; // 0 for a truly random seed, any other value for testing purposes.
	constexpr Mode GAME_MODE = Mode::Manual; // How is the game played out

	// Simulation Values
	constexpr int MAX_RUNS = 400; // How many different moves to try
	constexpr int RUNS_INCREMENTS = 20; // In the runs loop, how much to increment runs
	constexpr int MAX_SIMS = 160; // How long to simulate that move
	constexpr int SIMS_INCREMENTS = 20; // In the for loop, how much to increment sims
	constexpr int THREAD_COUNT = 32; // How many threads to utilize
	constexpr int GAMES_PER_SIM = 100; // How many times to rerun the sim
}