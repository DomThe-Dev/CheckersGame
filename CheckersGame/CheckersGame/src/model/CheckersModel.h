#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "../utils/Common.h"

class CheckersModel
{
public:
	void Init();

	const GameState& GetState() const;
	const BoardState& GetBoard() const;

	std::vector<Move> GetLegalMoves() const;

	bool MakeMove(const Move& _move);

private:
	GameState game_state_;
};