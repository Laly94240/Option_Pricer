#pragma once
#include <random>

class MT
{
public:
	static double rand_unif();
	static double rand_norm();

private:
	MT();
	static MT& getInstance();
	std::mt19937 _generator;
};
