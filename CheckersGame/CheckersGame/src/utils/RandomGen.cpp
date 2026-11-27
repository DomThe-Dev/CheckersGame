#include "RandomGen.h"

RandomGen::RandomGen()
{
	std::srand(std::time(0));

	if (SEED_ != 0)
		std::srand(SEED_);
}

RandomGen& RandomGen::GetInstance()
{
	static RandomGen instance;
	return instance;
}

int RandomGen::Random(int _min, int _max)
{
	return std::rand() % (_max - _min + 1) + _min;
}

int RandomGen::Random(int _max)
{
	return std::rand() % _max;
}