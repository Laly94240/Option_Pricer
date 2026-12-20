#include "AsianPutOption.h"

AsianPutOption::AsianPutOption(std::vector<double> timeSteps, double strike)
	: AsianOption(timeSteps), _strike(strike)
{
}

double AsianPutOption::payoff(double z) const
{
	return _strike > z ? _strike - z : 0.0;
}