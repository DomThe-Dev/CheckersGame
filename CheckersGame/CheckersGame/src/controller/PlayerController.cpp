#include "PlayerController.h"

void PlayerController::HandleEvent(const sf::Event& _event, const sf::RenderWindow& _window, CheckersModel& _model)
{
	const auto* mouse_event = _event.getIf<sf::Event::MouseButtonPressed>();

	if (!mouse_event)
		return;

	// If not left click, return
	if (mouse_event->button != sf::Mouse::Button::Left)
		return;

	sf::Vector2i mouse_pos = sf::Mouse::getPosition(_window);

	// Make sure only the clicks inside the board area are registered
	if (mouse_pos.x < 0 || mouse_pos.x >= 800 ||
		mouse_pos.y < 0 || mouse_pos.y >= 800)
	{
		selected_square_.reset();
		return;
	}

	int col = mouse_pos.x / 100;
	int row = mouse_pos.y / 100;

	Square clicked_square = { row, col };
	HandleSquareClicked(clicked_square, _model);
}

const std::optional<Square>& PlayerController::GetSelectedSquare() const
{
	return selected_square_;
}

void PlayerController::HandleSquareClicked(const Square& _clicked, CheckersModel& _model)
{
	std::vector<Move> legal_moves = _model.GetLegalMoves();

	if (!selected_square_)
	{
		if (IsOneOfLegalMoves(_clicked, legal_moves))
		{
			selected_square_ = _clicked;
		}
		return;
	}

	// If piece is already selected, check if the click is to complete the move
	for (const Move& move : legal_moves)
	{
		if (move.path_.empty())
			continue;

		if (move.path_.front() == *selected_square_ && move.path_.back() == _clicked)
		{
			_model.MakeMove(move);
			selected_square_.reset();
			return;
		}
	}

	// If no move
	if (IsOneOfLegalMoves(_clicked, legal_moves))
	{
		selected_square_ = _clicked;
	}
	else
	{
		selected_square_.reset();
	}
}


bool PlayerController::IsOneOfLegalMoves(const Square& _square, const std::vector<Move>& _moves) const
{
	for (const Move& move : _moves)
	{
		if (move.path_.empty())
			continue;
		if (move.path_.front() == _square)
			return true;
	}

	return false;
}
