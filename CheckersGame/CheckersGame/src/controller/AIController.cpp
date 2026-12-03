#include "AIController.h"
#include "../utils/RandomGen.h"

// Note, don't try to expand on a node which has no possible moves, set it to nada and go away


void AIController::MakeMove(CheckersModel& _model)
{
	root_ = {};
	root_.state_ = _model.GetState();
	root_.untried_moves_ = _model.GetLegalMoves();

	if (root_.IsFullyExpanded())
		return;

	for (size_t i = 0; i < max_runs_; i++)
	{
		AI::Node* node = Select(&root_);

		if (node == nullptr)
			break;

		if (!node->IsLeafNode() && !node->IsFullyExpanded())
			node = Expand(node);

		if (node == nullptr)
			continue;

		int result = Simulate(node->state_);

		Backpropagate(node, result);
	}

	// Bets node
	AI::Node* best_child = nullptr;

	for (const auto& child : root_.children_)
	{
		if (best_child == nullptr || (child->wins_ / child->visits_) > (best_child->wins_ / best_child->visits_))
			best_child = child.get();
	}

	if (best_child == nullptr)
	{
		// idk, just see what happens, maybe error, shouldnt happen??
		__debugbreak();
		return;
	}


	UpdateMoveStats();
	_model.MakeMove(best_child->move_);
}

AI::Node* AIController::Select(AI::Node* _starting_node)
{
	AI::Node* current_node = _starting_node;

	while (current_node != nullptr)
	{
		if (current_node->IsLeafNode())
			return current_node;

		if (!current_node->IsFullyExpanded()) // Has other moves
			return current_node;

		AI::Node* best_child = nullptr;
		float best_score = -99999999.f;

		for (auto& child : current_node->children_)
		{
			float score = CalcUCT(child.get());

			if (score > best_score)
			{
				best_score = score;
				best_child = child.get();
			}
		}

		if (best_child != nullptr)
			return best_child;

		return current_node;
	}

	return nullptr;
}

AI::Node* AIController::Expand(AI::Node* _parent)
{
	// Create the new node
	auto child = std::make_unique<AI::Node>();
	child->parent_ = _parent;

	// Generate a random number between 0 and the amount of moves in the untried moves of the parent
	int move_number = RandomGen::GetInstance().Random(static_cast<int>(_parent->untried_moves_.size()));
	child->move_ = _parent->untried_moves_[move_number];
	_parent->untried_moves_.erase(_parent->untried_moves_.begin() + move_number); // Delete that move from parent, which has been given to the child

	child->state_ = Rules::MakeMove(_parent->state_, child->move_);;
	child->untried_moves_ = Rules::GetLegalMoves(child->state_);

	AI::Node* child_ptr = child.get();

	// Pass the child to the parent children vector ========================== IDEA, HAVE THE LIST SORTED, AND HAVE THE BEST CHILD BE FIRST???
	_parent->children_.push_back(std::move(child));

	return child_ptr;
}

int AIController::Simulate(const GameState& _starting_state)
{
	GameState sim = _starting_state;

	for (size_t i = 0; i < MAX_SIM_ATTEMPTS_; i++)
	{
		auto legal_moves = Rules::GetLegalMoves(sim);

		// Nothing can be done, turn has already switched, so whoever's turn it is now, they have lost
		if (legal_moves.empty())
		{
			if (sim.player_ == Player::Black)
				return 0; // Black's turn, so black no moves, meaning black lost
			return 1; // Player's turn, so player no moves, meaning player lost
		}

		int move_number = RandomGen::GetInstance().Random(static_cast<int>(legal_moves.size()));
		sim = Rules::MakeMove(sim, legal_moves[move_number]);
	}

	return 0; // If it is like a never ending loop, just count it as a loss, cba
}

void AIController::Backpropagate(AI::Node* _node, int result)
{
	_node->wins_ += result;
	_node->visits_ += 1;

	if (_node->parent_ == nullptr)
		return;

	Backpropagate(_node->parent_, result);
}

float AIController::CalcUCT(AI::Node* _node)
{
	// If the node is not visited before, then better visit it
	if (_node->visits_ == 0)
		return 999999999.f;

	return static_cast<float>(_node->wins_ / _node->visits_ + (exploration_parameter_ * sqrt( log(_node->parent_->visits_) / _node->visits_ )));
}

void AIController::UpdateMoveStats()
{
	top_moves_.clear();

	for (const auto& child : root_.children_)
	{
		if (child->visits_ == 0)
			continue;

		AI::MoveStat stat;
		stat.move_ = child->move_;
		stat.visits_ = child->visits_;
		stat.win_rate_ = child->wins_ / static_cast<float>(child->visits_);

		if (top_moves_.size() > 5)
		{
			if (top_moves_.back() < stat)
				top_moves_.back() = stat;
		}
		else
			top_moves_.push_back(stat);

		std::sort(top_moves_.begin(), top_moves_.end());
	}
}
