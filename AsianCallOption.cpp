#include "AsianCallOption.h"

AsianCallOption::AsianCallOption(std::vector<double> timeSteps, double strike)
	: AsianOption(timeSteps), _strike(strike)
{
}

double AsianCallOption::payoff(double z) const
{
	return z > _strike ? z - _strike : 0.0;
}