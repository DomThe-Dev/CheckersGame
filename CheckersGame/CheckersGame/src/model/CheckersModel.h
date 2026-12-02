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
	Winner GetWinner() const;


private:
	GameState game_state_;
};