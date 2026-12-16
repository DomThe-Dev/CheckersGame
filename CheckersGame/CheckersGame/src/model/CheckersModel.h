#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "../utils/Common.h"

class CheckersModel
{
public:
	void Init();
	bool MakeMove(const Move& _move);

	const GameState& GetState() const;
	const BoardState& GetBoard() const;
	const std::vector<Move>& GetLegalMoves() const;
	float& GetMoveCount() { return move_count; };
	float& GetAverage() { return average; };
	float& GetTotalRuns() { return total_runs; };
	int& GetBlackWins() { return wins_black; };
	int& GetWhiteWins() { return wins_white; };
	void ResetStatistics();
	Winner GetWinner();

private:
	void RefreshLegalMoves();

	GameState game_state_;
	std::vector<Move> legal_moves_;
	float move_count = 0.f;
	float total_runs = 1.f;
	float total_moves = 0.f;
	float average = 0.f;
	int wins_black = 0;
	int wins_white = 0;
};