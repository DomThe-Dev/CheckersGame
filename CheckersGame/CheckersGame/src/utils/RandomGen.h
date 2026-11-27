#pragma once
#include <random>

class RandomGen
{
public:
	RandomGen();
	static RandomGen& GetInstance();

	// Includes miniomum and maximum
	int Random(int _min, int _max);

	// Goes from 0 to max - 1
	int Random(int _max);

private:
	const int SEED_ = 0; // 0 for a proper game, with random results. Any other value for debugging purposes.
};