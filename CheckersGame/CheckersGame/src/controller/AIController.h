#pragma once
#include <vector>
#include <memory>
#include "../utils/Rules.h"
#include "../model/CheckersModel.h"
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
		std::vector<std::unique_ptr<Node>> children_ = {};
		Move move_ = {}; // Keep track of what move was needed to be made?

		GameState state_ = {}; // State of the game in the current node
		int visits_ = 0;
		float wins_ = 0.f;
		std::vector<Move> untried_moves_;

		bool IsLeafNode() const { return Rules::CheckWinner(state_) != Winner::None; }
		bool IsFullyExpanded() const { return untried_moves_.empty(); }
	};

	struct MoveStat
	{
		Move move_ = {};
		int visits_ = 0;
		float win_rate_ = 0.f;

		auto operator<=>(const MoveStat& other) const
		{
			return other.win_rate_<=> win_rate_;
		}
	};
}

class AIController
{
public:
	void MakeMove(CheckersModel& _model);
	int& GetMaxRuns() { return max_runs_; };
	int& GetMaxSimAttempts() { return MAX_SIM_ATTEMPTS_; };
	float& GetExplorationParameter() { return exploration_parameter_; };

	const std::vector<AI::MoveStat>& GetNodeStats() const { return top_moves_; };

private:
	AI::Node* Select(AI::Node* _starting_node);
	AI::Node* Expand(AI::Node* _parent);
	int Simulate(const GameState& _starting_state);
	void Backpropagate(AI::Node* _node, int result);
	float CalcUCT(AI::Node* _node);

	void UpdateMoveStats();

	AI::Node root_ = {};
	int max_runs_ = 200; // How many moves the AI can simulate
	int MAX_SIM_ATTEMPTS_ = 50; // How many attempts at simulating one node the AI can make
	float exploration_parameter_ = 0.5f; // How adventurous should the AI be

	std::vector<AI::MoveStat> top_moves_;
};