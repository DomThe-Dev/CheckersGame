#pragma once
#include <vector>
#include "../utils/Common.h"

//
// 1) Get all the legal moves
// 2) Create a child node for each legal move
//	2a) Can't use the Model for this, have to make the move manually
//	2b) Simulate the opponent moves, get all their legal moves, branch off for each one
//	2c) Win condition from there
// 3) Winning is when there are 0 legal moves it seems

namespace AI
{
	struct Node
	{
		Node* parent_ = nullptr;
		std::vector<Node*> children;

		GameState state_ = {};
		Move move_; // Keep track of what move was needed to be made?
		int wins_ = 0;
		int times_visited_ = 0;
		float average_wins_ = 0;

	};
}

class AIController
{
public:
	void Select();
	void Expend();
	void Simulate();
	void Backpropagate();

private:
	AI::Node root_;
	unsigned int max_runs_ = 10; // How many moves the AI can simulate
};