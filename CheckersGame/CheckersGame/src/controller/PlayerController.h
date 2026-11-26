#pragma once
#include <SFML/Graphics.hpp>
#include <optional>

#include "../utils/Common.h"
#include "../model/CheckersModel.h"

class PlayerController
{
public:
	void HandleEvent(const sf::Event& _event, const sf::RenderWindow& _window, CheckersModel& _model);
	const std::optional<Square>& GetSelectedSquare() const;

private:
	void HandleSquareClicked(const Square& _clicked, CheckersModel& model);
	// Check through the current moves that are legal, and see if one of them is the square you clicked on
	bool IsOneOfLegalMoves(const Square& _square, const std::vector<Move>& _moves) const;

	std::optional<Square> selected_square_;
};