#include "AIController.h"
#include "../utils/MoveManager.h"
#include "../utils/RandomGen.h"

// Note, don't try to expand on a node which has no possible moves, set it to nada and go away


void AIController::StartTurn(CheckersModel& _model)
{
	root_ = {};
	root_.state_ = _model.GetState();
	root_.untried_moves_ = MoveManager::GetInstance().GetLegalMoves(root_.state_);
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
		float best_score = -99999999;

		for (auto& child : current_node->children_)
		{
			float score = CalcUCT(child.get());

			if (score > best_score)
			{
				best_score = score;
				best_child = child.get();
			}
		}

		if (best_child == nullptr)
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
	int move_number = RandomGen::GetInstance().Random(_parent->untried_moves_.size());
	child->move_ = _parent->untried_moves_[move_number];
	_parent->untried_moves_.erase(_parent->untried_moves_.begin() + move_number); // Delete that move from parent, which has been given to the child

	// New state = child
	// game state = parent

	child->state_ = MoveManager::GetInstance().MakeMove(_parent->state_, child->move_);;

	child->untried_moves_ = MoveManager::GetInstance().GetLegalMoves(child->state_);

	// Pass the child to the parent children vector ========================== IDEA, HAVE THE LIST SORTED, AND HAVE THE BEST CHILD BE FIRST???
	_parent->children_.push_back(std::move(child));

	return child.get();
}

float AIController::CalcUCT(AI::Node* _node)
{
	// If the node is not visited before, then better visit it
	if (_node->visits_ == 0)
		return 999999999.f;

	return _node->wins_ / _node->visits_ + (exploration_parameter_ * sqrt( log(_node->parent_->visits_) / _node->visits_ ));
}
